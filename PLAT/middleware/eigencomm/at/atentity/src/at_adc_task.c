#include <stdlib.h>
#include <string.h>
#include "cmsis_os2.h"
#include "at_util.h"
#include "ctype.h"
#include "cmicomm.h"
#include "task.h"
#include "queue.h"
#include "commontypedef.h"
#include "at_adc_task.h"
#include "hal_adc.h"

#ifdef CHIP_EC616S
#include "adc_ec616s.h"
#elif defined CHIP_EC616
#include "adc_ec616.h"
#endif
#include "atc_reply.h"
#include "ec_adc_api.h"

static StaticTask_t  atAdcTask;
static UINT8         atAdcTaskStack[AT_ADC_TASK_STACK_SIZE];
static osThreadId_t  atAdcTaskHandle = NULL;
static osEventFlagsId_t atAdcEvtHandle = NULL;

QueueHandle_t atAdcMsgHandle = NULL;

volatile static uint32_t vbatChannelResult = 0;
volatile static uint32_t thermalChannelResult = 0;
volatile static uint32_t vInChannelResult = 0;
static volatile uint32_t conversionDone = 0;

#define _DEFINE_AT_REQ_FUNCTION_LIST_

int32_t adcSendMsg(uint32_t atHandle, QueueHandle_t msgHandle, uint32_t req)
{
    int32_t ret;
    adcReqMsg ecMsg;

    ecMsg.reqhandle = atHandle;
    ecMsg.request = req;

    ret = osMessageQueuePut(msgHandle, &ecMsg, 0, AT_ADC_MSG_TIMEOUT);

    if(ret != osOK)
    {
        return AT_PARA_ERR;
    }
    else
    {
        return AT_PARA_OK;
    }
}

static void ADC_VbatChannelCallback(uint32_t result)
{
    vbatChannelResult = result;
    osEventFlagsSet(atAdcEvtHandle, AT_ADC_REQ_BITMAP_VBAT);
}

static void ADC_ThermalChannelCallback(uint32_t result)
{
    thermalChannelResult = result;
    osEventFlagsSet(atAdcEvtHandle, AT_ADC_REQ_BITMAP_TEMP);
}

#ifdef FEATURE_BC260Y_AT_ENABLE
static void ADC_VINChannelCallback(uint32_t result)
{
    vInChannelResult = result;
    osEventFlagsSet(atAdcEvtHandle, AT_ADC_REQ_BITMAP_VIN);
}
#endif

static int32_t adcConvertProcess(uint32_t request)
{
    int32_t ret;

    adc_config_t adcConfig;

    ADC_GetDefaultConfig(&adcConfig);

    osEventFlagsClear(atAdcEvtHandle, request);

    if(request & AT_ADC_REQ_BITMAP_VBAT)
    {
        adcConfig.channelConfig.vbatResDiv = ADC_VbatResDivRatio3Over16;
        ADC_ChannelInit(ADC_ChannelVbat, ADC_UserPLAT, &adcConfig, ADC_VbatChannelCallback);
        ADC_StartConversion(ADC_ChannelVbat, ADC_UserPLAT);
    }
#ifdef FEATURE_BC260Y_AT_ENABLE
    if(request & AT_ADC_REQ_BITMAP_VIN)
    {
        adcConfig.channelConfig.aioResDiv = ADC_AioResDivRatio1;
        ADC_ChannelInit(ADC_ChannelAio2, ADC_UserPLAT, &adcConfig, ADC_VINChannelCallback);
        ADC_StartConversion(ADC_ChannelAio2, ADC_UserPLAT);
    }
#endif


    if(request & AT_ADC_REQ_BITMAP_TEMP)
    {
        adcConfig.channelConfig.thermalInput = ADC_ThermalInputVbat;
        ADC_ChannelInit(ADC_ChannelThermal, ADC_UserPLAT, &adcConfig, ADC_ThermalChannelCallback);
        ADC_StartConversion(ADC_ChannelThermal, ADC_UserPLAT);
    }

    ret = osEventFlagsWait(atAdcEvtHandle, request, osFlagsWaitAll, AT_ADC_GET_RESULT_TIMOUT);

    if(request & AT_ADC_REQ_BITMAP_VBAT)
    {
        ADC_ChannelDeInit(ADC_ChannelVbat, ADC_UserPLAT);

    }

    if(request & AT_ADC_REQ_BITMAP_TEMP)
    {
        ADC_ChannelDeInit(ADC_ChannelThermal, ADC_UserPLAT);
    }
#ifdef FEATURE_BC260Y_AT_ENABLE
    if(request & AT_ADC_REQ_BITMAP_VIN)
    {
        ADC_ChannelDeInit(ADC_ChannelAio2, ADC_UserPLAT);

    }
#endif
    if(ret == request)
    {
        return 0;
    }
    else
    {   // timeout
        return -1;
    }
}

static void atAdcTaskProcess(void *argument)
{
    adcReqMsg regMsg;
    int32_t ret;
    int32_t primSize = 0;
    adcCnfMsg cnfMsg = {0};
    osStatus_t status;

    while(1)
    {
        /* recv msg (block mode) */
        status = osMessageQueueGet(atAdcMsgHandle, &regMsg, 0, osWaitForever);
        if(status == osOK)
        {
            ret = adcConvertProcess(regMsg.request);
            /*send confirm msg to at task*/
            primSize = sizeof(cnfMsg);

            if(ret == -1)
            {
                // timeout
                #ifdef FEATURE_AT_ENABLE
                applSendCmsCnf(regMsg.reqhandle, APPL_RET_FAIL, APPL_ADC, APPL_ADC_CNF, primSize, &cnfMsg);
                #endif
            }
            else
            {
                cnfMsg.ack = regMsg.request;
                cnfMsg.data[0] = HAL_ADC_ConvertThermalRawCodeToTemperature(thermalChannelResult);
                cnfMsg.data[1] = HAL_ADC_CalibrateRawCode(vbatChannelResult) * 16 / 3;
#ifdef FEATURE_BC260Y_AT_ENABLE
                cnfMsg.data[2] = HAL_ADC_CalibrateRawCode(vInChannelResult);
#endif
#ifdef FEATURE_AT_ENABLE
                applSendCmsCnf(regMsg.reqhandle, APPL_RET_SUCC, APPL_ADC, APPL_ADC_CNF, primSize, &cnfMsg);
#endif
            }
        }
    }
}

int32_t atAdcTaskInit(void)
{
    if(atAdcMsgHandle == NULL)
    {
        atAdcMsgHandle = osMessageQueueNew(AT_ADC_MSG_MAX_NUM, sizeof(adcReqMsg), NULL);

        if(atAdcMsgHandle == NULL)
        {
            return 1;
        }
    }

    if(atAdcEvtHandle == NULL)
    {
        atAdcEvtHandle = osEventFlagsNew(NULL);

        if(atAdcEvtHandle == NULL)
        {
            return 1;
        }
    }

    if(atAdcTaskHandle == NULL)
    {
        osThreadAttr_t task_attr;
        memset(&task_attr, 0, sizeof(task_attr));
        task_attr.name = "atAdc";
        task_attr.stack_mem = atAdcTaskStack;
        task_attr.stack_size = AT_ADC_TASK_STACK_SIZE;
        task_attr.priority = osPriorityNormal;

        task_attr.cb_mem = &atAdcTask;//task control block
        task_attr.cb_size = sizeof(StaticTask_t);//size of task control block
        memset(atAdcTaskStack, 0xA5,AT_ADC_TASK_STACK_SIZE);

        atAdcTaskHandle = osThreadNew(atAdcTaskProcess, NULL, &task_attr);
        if(atAdcTaskHandle == NULL)
        {
            return 1;
        }
    }

    return 0;
}
#ifdef FEATURE_SLM130F_BC28F_ENABLE
uint32_t ADC_ExampleEntry0(void)
{   
    
	uint32_t adc1;
    adc_config_t adcConfig;
    printf("ADC Example Start\r\n");
    ADC_GetDefaultConfig(&adcConfig);
    adcConfig.channelConfig.vbatResDiv = ADC_VbatResDivRatio3Over16;
    ADC_ChannelInit(ADC_ChannelVbat, ADC_UserAPP, &adcConfig, ADC_VbatChannelCallback);
    conversionDone = 0;
    ADC_StartConversion(ADC_ChannelVbat, ADC_UserAPP);    
    printf("Conversion result:\r\n");
	adc1=((uint32_t)HAL_ADC_CalibrateRawCode(vbatChannelResult) * 16 / 3);			
	return adc1;	
}
static void ADC_ThermalChannel(uint32_t result)
{
    conversionDone |= ADC_ChannelThermal;
    thermalChannelResult = result;
}

/*	//MG 20220922 modified by LGF : change uint32_t to double
uint32_t ADC_thermal(void)
{
	uint32_t temp;
    adc_config_t adcConfig;
    ADC_GetDefaultConfig(&adcConfig);
	adcConfig.channelConfig.thermalInput = ADC_ThermalInputVbat;
	ADC_ChannelInit(ADC_ChannelThermal, ADC_UserAPP, &adcConfig, ADC_ThermalChannel);	
    conversionDone = 0;
	ADC_StartConversion(ADC_ChannelThermal, ADC_UserAPP);
	temp=((uint32_t)HAL_ADC_ConvertThermalRawCodeToTemperature(thermalChannelResult));	
	return temp;
}*/
double ADC_thermal(void)
{
	
	double temp;
    adc_config_t adcConfig;
    ADC_GetDefaultConfig(&adcConfig);
	adcConfig.channelConfig.thermalInput = ADC_ThermalInputVbat;
	ADC_ChannelInit(ADC_ChannelThermal, ADC_UserAPP, &adcConfig, ADC_ThermalChannel);	
    conversionDone = 0;
	ADC_StartConversion(ADC_ChannelThermal, ADC_UserAPP);
	temp=((double)HAL_ADC_ConvertThermalRawCodeToTemperature(thermalChannelResult)/10);
	return temp;
}
//MG 20220922 modified by LGF : end


bool chipinfoflag = 0 ;		//MG 20220921 add by LGF : to control whether run twice
CmsRetId chipinfo(const AtCmdInputContext *pAtCmdReq)
{

    CmsRetId rc = CMS_FAIL;
    INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    CHAR outValueStr[64] = {0};
    UINT16 length = 0;    
    CHAR rspBuf[64] = {0};
    switch (operaType)
    {
        case AT_TEST_REQ:         
        {
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+QCHIPINFO:(ALL,TEMP,VBAT)\r\n");
            break;
        }

        case AT_SET_REQ:             
        {	
			//MG 20220919 add by LGF : gei rid of return meanningless output at the first at_cmd_request after boot
			if( chipinfoflag == 0)
			{
			chipinfoflag = 1;
			ADC_thermal();ADC_ExampleEntry0();
			}	
			//MG 20220919 add by LGF : end
            if((ret = atGetStrValue(pAtCmdReq->pParamList, 0, (UINT8 *)outValueStr, 32, &length , (CHAR *)NULL)) != AT_PARA_ERR)
            {
                //atUartPrint("%s\r\n", (const CHAR*)outValueStr);     //MG 20220919 hide by LGF : this output is not described in BC28-F pdf
                if(strncasecmp((const CHAR*)outValueStr, "ALL",strlen("ALL")) == 0)
                {
				snprintf(rspBuf,64, "+QCHIPINFO:TEMP,%.1f\r\n+QCHIPINFO:VBAT,%d\r\n", ADC_thermal(),(uint32_t)ADC_ExampleEntry0());		//MG 20220919 modified by LGF :  needless (uint32_t) before ADC_thermal()		
				rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)rspBuf);

				}
                else if(strncasecmp((const CHAR*)outValueStr, "TEMP",strlen("TEMP")) == 0)
                {
				snprintf(rspBuf,64, "+QCHIPINFO:TEMP,%.1f\r\n", ADC_thermal()); 				//MG 20220919 modified by LGF : needless (uint32_t) before ADC_thermal()
				rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)rspBuf);

                }
				else if(strncasecmp((const CHAR*)outValueStr, "VBAT", strlen("VBAT")) == 0)
                {
			    snprintf(rspBuf,64, "+QCHIPINFO:VBAT,%d\r\n", (uint32_t)ADC_ExampleEntry0()); 				
				rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)rspBuf);

                }
                else
                {
                    ret = AT_PARA_ERR;
                }
            }

            if(ret == AT_PARA_OK)
            {
                rc = CMS_RET_SUCC;
            }
            else
            {
                rc = atcReply(reqHandle, AT_RC_ADC_ERROR, ADC_PARAM_ERROR, NULL);
            }
            break;
        }

        default:
        {
            rc = atcReply(reqHandle, AT_RC_ADC_ERROR, ADC_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
    }

    return rc;



}

#endif
