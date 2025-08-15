
#include <stdio.h>
#include <stdarg.h>
#include "lfs_port.h"
#include "ctccEx_dm.h"
#include "osasys.h"
#include "ostask.h"
#include "debug_log.h"
#include "netmgr.h"
#include "autoreg_common.h"
#include "ps_lib_api.h"
#include "at_coap_task.h"
#if defined CHIP_EC616 || defined CHIP_EC616_Z0
#include "slpman_ec616.h"
#elif defined CHIP_EC616S
#include "slpman_ec616s.h"
#endif
#include "at_http_task.h"
#include "cJSON.h"
#include "ps_event_callback.h"

#include "mw_config.h"
#include "queue.h"
#include "base64.h"
#include "Driver_USART.h"
#include "hal_uart_atcmd.h"

#define DM_MSG_NETWORK_READY   1 
#define DM_MSG_SIM_READY       2 
#define DM_MSG_MAX_NUMB        6 
#define DM_MSG_TIMEOUT         1000
#define DM_MSG_RECV_TIMEOUT    4000

#define DM_CTCCEX_SUCESS		100
#define DM_CTCCEX_FAIL			1

#define DM_CTCCEX_FAIL_COUNTS 	10

httpAtCmd *httpContext = NULL;
BOOL autoReghttpRecvTaskRunning = FALSE;
osThreadId_t AutoReghttprecv_task_handle = NULL;
char ctccExRecvBuff[100] = {0};
int ctccExRecvBuffFlag = 0;

int autoRegResult = 0;
int ctccExTimeRegFlag = 0;

QueueHandle_t dmExMsgHandle = NULL;
osThreadId_t ctccExTimeRegisterTaskHandle = NULL;
uint8_t ctccExtSlpHandler       = 0xff;


typedef struct
{
    INT32 cmdType;
    UINT8 imsi[IMSI_LEN+1];
}dmInterMsg;





INT32 dmExNetWorkStatusCallback(urcID_t eventID, void *param, UINT32 paramLen)
{
    NmAtiNetifInfo *netif = NULL;
    dmInterMsg dmMsg;
    CmiSimImsiStr *imsi = NULL;

    memset(&dmMsg, 0, sizeof(dmInterMsg));
    switch(eventID)
    {
        case NB_URC_ID_PS_NETINFO:
        {
            netif = (NmAtiNetifInfo *)param;
            if (netif->netStatus == NM_NETIF_ACTIVATED)
            {
                dmMsg.cmdType = DM_MSG_NETWORK_READY;
                if(dmExMsgHandle != NULL)
                {
                    xQueueSend(dmExMsgHandle, &dmMsg, DM_MSG_TIMEOUT);
                    ECOMM_TRACE(UNILOG_DM, dmNetWorkStatusCallback_1, P_INFO, 0, "dm network is ready");
                }
                else
                {
                    ECOMM_TRACE(UNILOG_DM, dmNetWorkStatusCallback_2, P_ERROR, 0, "dm network dmMsgHandle is NULL");
                }
            }
            break;
        }
        
        case NB_URC_ID_SIM_READY:
        {
            imsi = (CmiSimImsiStr *)param;
            memcpy(dmMsg.imsi, imsi->contents, imsi->length);
            
            dmMsg.cmdType = DM_MSG_SIM_READY;
            if(dmExMsgHandle != NULL)
            {
                xQueueSend(dmExMsgHandle, &dmMsg, DM_MSG_TIMEOUT);
                ECOMM_TRACE(UNILOG_DM, dmNetWorkStatusCallback_3, P_INFO, 0, "dm sim is ready");
            }
            else
            {
                ECOMM_TRACE(UNILOG_DM, dmNetWorkStatusCallback_4, P_ERROR, 0, "dm sim dmMsgHandle is NULL");
            }
            break;
        }
        
        default:
            break;
    }
    return 0;
}



void ctccExAutoRegRecvTask(void* arg)
{
	int httpStatus =-1;
    fd_set readFs,errorFs;	
    httpAtCmd* httpCmd = NULL;
    struct timeval tv;
    tv.tv_sec = 5;
    tv.tv_usec = 0;
	int maxFs;

	int ret = 0;
	httpCmd = httpContext;
	HTTPResult result;
	for(int i =0 ;i<60*3;i++)
	{
		if(httpCmd != NULL)
		{
			httpStatus = httpContext->status;
			switch(httpStatus)
			{
				case HTTPSTAT_CONNECTED:
				{
					FD_ZERO(&readFs);
					FD_ZERO(&errorFs);
		         	if(httpCmd->isUsed && httpCmd->clientContext && httpCmd->clientContext->socket >= 0)
                    {
                        FD_SET(httpCmd->clientContext->socket, &readFs);
                        FD_SET(httpCmd->clientContext->socket, &errorFs);
                    }
					maxFs = httpCmd->clientContext->socket;
                    ret = select(maxFs + 1, &readFs, NULL, &errorFs, &tv);						
					if(ret>0)
					{
						if(httpCmd->isUsed && httpCmd->clientContext && httpCmd->clientContext->socket >= 0 && FD_ISSET(httpCmd->clientContext->socket, &readFs))
						{
							ECOMM_TRACE(UNILOG_ATCMD_HTTP, ctccExAutoRegRecvTask_0, P_SIG, 1, "ctccExAutoReg read socket:%d", httpCmd->clientContext->socket);
							memset(httpCmd->clientData->headerBuf, 0, httpCmd->clientData->headerBufLen);
                   			memset(httpCmd->clientData->respBuf, 0, httpCmd->clientData->respBufLen);
                           	result = httpRecvResponse(httpCmd->clientContext, httpCmd->clientData);
            
                            if(result == HTTP_OK)  
                            {
								ECOMM_TRACE(UNILOG_ATCMD_HTTP, ctccExAutoRegRecvTask_1, P_SIG, 0, "ctccExAutoReg recv SUCESS");

								//ECOMM_STRING(UNILOG_PLA_APP, ctccExAutoRegRecvTask_2, P_SIG , "autoReg CTCCEX recv %s",(UINT8 *)httpCmd->clientData->respBuf);
								//atCmdDirectSendStr(httpCmd->clientData->respBuf, strlen(httpCmd->clientData->respBuf));

								memset(ctccExRecvBuff,0,sizeof(ctccExRecvBuff));
								memcpy(ctccExRecvBuff,httpCmd->clientData->respBuf,strlen(httpCmd->clientData->respBuf));
								ctccExRecvBuffFlag = 1;								
								osThreadExit();
								
                            }
						}
					}
				} 
			
				case HTTPSTAT_CREATED:
				default:
				{
					osDelay(1000);
				}
			}
			
		}
		else
		{
			osDelay(1000);
		}
	}	
	osThreadExit();
}

BOOL ctccExAutohttpRecvTaskInit()
{
    osThreadAttr_t task_attr;
    memset(&task_attr, 0, sizeof(task_attr));

    task_attr.name = "httpRecv";
    //task_attr.stack_mem = NULL;
    task_attr.stack_size = 5120;
    task_attr.priority = osPriorityBelowNormal6;

    //task_attr.cb_mem = NULL;//task control block
    //task_attr.cb_size = sizeof(StaticTask_t);//size of task control block
    //memset(httprecvTaskStack, 0xA5,HTTPRECV_TASK_STACK_SIZE);
    if(AutoReghttprecv_task_handle == NULL)
    {
        AutoReghttprecv_task_handle = osThreadNew(ctccExAutoRegRecvTask, NULL,&task_attr);
        if(AutoReghttprecv_task_handle == NULL)
        {
            EC_ASSERT(FALSE,0,0,0);
        }
    }
    ECOMM_TRACE(UNILOG_ATCMD_HTTP, ctccExAutohttpRecvTaskInit_1, P_SIG, 0, "ctccExAutoReghttpRecvTaskInit success");
    return TRUE;
}

extern BOOL httpAtConnect(httpAtCmd* httpCmd);
uint32_t EX_startAutoRegHttp(uint8_t *IMEI, uint8_t *ICCID, uint8_t *IMSI)
{
	char buff[60] = {0};
	UINT8 ret;
    URLError validUrl = URL_NETWORK;
    char srcPayload[300] = {0};
	char *httpPayload = NULL;
	int srcLen =0;
    int outLen = 0;
    //int httpPayloadLen = 0;	
    //httpAtCmd* httpCmd = NULL;
	HTTPResult result;

	//httpCmd = httpContext;
	httpPayload = malloc(400);
	memset(httpPayload,0,400);

	memset(buff,0,sizeof(buff));
	sprintf((char*)buff,"IMEI:%s",IMEI);
    ECOMM_STRING(UNILOG_PLA_APP, startAutoRegHttp0_0, P_ERROR, "autoReg CTCCEX %s",(UINT8 *)buff);
	osDelay(100);
	memset(buff,0,sizeof(buff));
	sprintf((char*)buff,"ICCID:%s",ICCID);
    ECOMM_STRING(UNILOG_PLA_APP, startAutoRegHttp0_1, P_ERROR , "autoReg CTCCEX %s",(UINT8 *)buff);
	osDelay(100);

	memset(buff,0,sizeof(buff));
	sprintf((char*)buff,"IMSI:%s",IMSI);
    ECOMM_STRING(UNILOG_PLA_APP, startAutoRegHttp0_2, P_ERROR, "autoReg CTCCEX %s",(UINT8 *)buff);
	osDelay(100);

    CHAR *model = NULL;
    CHAR *swver = NULL;
	int  uetypr = 0;
	INT32 cellId =0;
	BasicCellListInfo bcListInfo ;

	ret  = appGetECBCInfoSync(GET_NEIGHBER_CELL_MEAS,1,100,&bcListInfo);
	cellId = bcListInfo.sCellInfo.cellId;


	model = (CHAR *)mwGetEcAutoRegModel();
	swver = (CHAR *)mwGetEcAutoRegSwver();
	uetypr = mwGetCtccExAutoRegUetype();

	//sprintf((char*)srcPayload, "{\"REGVER\":\"8.0\",\"MODEL\":\"123123\",\"SWVER\":\"%s\",\"SIM1CDMAIMSI\":\"\",\"SIM1ICCID\":\"%s\",\"SIM1LTEIMSI\":\"%s\",\"SIM1CELLID\":\"%d\",\"MACID\":\"\",\"UETYPE\":\"%d\",\"OSVER\":\"\"}",swver,ICCID,IMSI,cellId,uetypr);

	sprintf((char*)srcPayload, "{\"REGVER\":\"8.0\",\"IMEI1\":\"%s\",\"MODEL\":\"%s\",\"SWVER\":\"%s\",\"SIM1CDMAIMSI\":\"\",\"SIM1ICCID\":\"%s\",\"SIM1LTEIMSI\":\"%s\",\"SIM1CELLID\":\"%d\",\"MACID\":\"\",\"UETYPE\":\"%d\",\"OSVER\":\"\"}",IMEI,model,swver,ICCID,IMSI,cellId,uetypr);

	sprintf(buff,"MODEL:(%s),SWVER:(%s),UETYPE:(%d)",model,swver,uetypr);
    ECOMM_STRING(UNILOG_PLA_APP, startAutoRegHttp0_3, P_SIG, "autoReg %s",(UINT8 *)buff);
	osDelay(500);
	
    ECOMM_STRING(UNILOG_PLA_APP, startAutoRegHttp0_4_1, P_ERROR, "srcPayload %s",(UINT8 *)srcPayload);
	osDelay(500);

	srcLen = strlen(srcPayload);
	//atCmdDirectSendStr(srcPayload, strlen(srcPayload));

	mbedtls_base64_encode((unsigned char *)httpPayload, (size_t)400, (size_t*)&outLen, (unsigned char *)srcPayload,(size_t)srcLen);
    ECOMM_TRACE(UNILOG_PLA_APP, startAutoRegHttp0_4_0, P_ERROR, 2, "autoReg srcPayloadLen:(%d) httpPlyloadLen:(%d)",srcLen,outLen);

	if(httpContext == NULL)
	{
		httpContext = malloc(sizeof(httpAtCmd));
	}
	
    /*create client*/

	char url[50] = "http://zzhc.vnet.cn:9998/";

	char url1[53] = "http://zzhc.vnet.cn:9998//http://zzhc.vnet.cn:9998/";
    validUrl = httpAtIsUrlValid((char*)url);//judge url
    if(validUrl == URL_OK){
		httpContext->host =url;
		
    	ECOMM_STRING(UNILOG_PLA_APP, startAutoRegHttp0_4, P_ERROR, "autoReg CtccEx  host:%s",(UINT8 *)url);
	}
    httpContext->clientContext = malloc(sizeof(HttpClientContext));
    memset(httpContext->clientContext, 0, sizeof(HttpClientContext));
    
    httpContext->clientContext->timeout_s = 2;  //default send timeout 2 second,no need to wait for a long time for TCP
    httpContext->clientContext->timeout_r = 20;  //default recv timeout 20 second
    httpContext->clientContext->socket = -1;	
	httpCreateClientData(httpContext);  	
	httpContext->status = HTTPSTAT_CREATED;
    ECOMM_TRACE(UNILOG_PLA_APP, startAutoRegHttp1_0, P_ERROR, 0, "autoReg http Create SUCESS!");

	osDelay(500);
	ret= httpAtConnect(httpContext);
	if(ret == TRUE)
	{
		httpContext->status = HTTPSTAT_CONNECTED;
		osDelay(100);
    	ECOMM_TRACE(UNILOG_PLA_APP, startAutoRegHttp1_1, P_ERROR, 0, "autoReg http Connect SUCESS!");
		if(autoReghttpRecvTaskRunning == false)
		{
			autoReghttpRecvTaskRunning = TRUE;
			ctccExAutohttpRecvTaskInit();
		}
	}
	else
	{
		ECOMM_TRACE(UNILOG_PLA_APP, startAutoRegHttp1_1_0, P_ERROR, 0, "autoReg http Connect ERROR!");
		UINT8 count = 0;
		count = mwGetCtccExAutoRegFailCount();
		count++;
		mwSetCtccExAutoRegFailCount(count);
		if(count < 10)
		{
			INT32 RegTime = mwGetCtccExAutoRegTime();
			if(RegTime == 0)
			{
				slpManDeepSlpTimerStart(CTCCEx_AUTO_REG_RETRY_TIMEOUT_ID, 60*60*1000); /*wait for 1 hour, and then resend reg packet */
			}
			else
			{
				slpManDeepSlpTimerStart(CTCCEx_AUTO_REG_RETRY_TIMEOUT_ID, RegTime*60*1000); /*wait for 1 hour, and then resend reg packet */	
			}

			ECOMM_TRACE(UNILOG_PLA_APP, startAutoRegHttp1_6, P_ERROR, 0, "autoReg fail,wait for 1 hour, and then resend reg packet");		
		}	
		free(httpContext->clientContext);
		free(httpContext);
		free(httpPayload);		
		httpContext = NULL;
		return 1;
	}
	
	/*send data*/
	//http contentType
	char contentType[40] = "Content-Type=application/encrypted-json";
	int  contentTypeLen = strlen(contentType);

	//http POST
	httpContext->method = 1;

	//http contentType
    httpContext->clientData->postContentType = malloc(40);
    memset(httpContext->clientData->postContentType, 0, (contentTypeLen+1));
    memcpy(httpContext->clientData->postContentType, (CHAR*)contentType, contentTypeLen);

	//http data
	httpContext->clientData->postBuf = (CHAR*)httpPayload;
	httpContext->clientData->postBufLen = strlen((CHAR*)httpPayload);

	
	httpContext->clientData->isChunked = FALSE;
	httpContext->clientData->isMoreContent = FALSE;
	httpContext->clientData->needObtainLen = 0;
	httpContext->clientData->recvContentLength = 0;

	httpContext->url = url1;
	result = httpSendRequest(httpContext->clientContext, httpContext->url,(HTTP_METH)httpContext->method, httpContext->clientData);
	if(result == HTTP_OK)
	{
		osDelay(100);
		ECOMM_TRACE(UNILOG_PLA_APP, startAutoRegHttp1_2, P_SIG, 0, "autoReg http SEND SUCESS!");		
	}
	else 
	{
		osDelay(100);
		ECOMM_TRACE(UNILOG_PLA_APP, startAutoRegHttp1_3, P_SIG, 0, "autoReg http SEND ERROR!");		
	}
    /*check result*/
	//int num = 1;
	osDelay(100);
	ECOMM_TRACE(UNILOG_PLA_APP, startAutoRegHttp1_4_0, P_SIG, 0, "start check result");
	for(int i = 0;i<60 ; i++)	
	{
		if(ctccExRecvBuffFlag == 1)
		{
			ECOMM_STRING(UNILOG_PLA_APP, startAutoRegHttp1_4, P_SIG, "autoReg http recv %s",(UINT8 *)ctccExRecvBuff);			
			osDelay(100);
			//atCmdDirectSendStr(ctccExRecvBuff, strlen(ctccExRecvBuff));
			cJSON *root=cJSON_Parse(ctccExRecvBuff);
			if(!root)
			{
				ECOMM_TRACE(UNILOG_PLA_APP, startAutoRegHttp1_5, P_SIG, 0, "autoReg http result error!");
				autoRegResult = DM_CTCCEX_FAIL;
				break;
			}
			cJSON *item=cJSON_GetObjectItem(root,"resultDesc");
			if(item!=NULL)
			{
				if(strcmp((CHAR *)item->valuestring,(CHAR *)"Success") == 0)
				{
					autoRegResult = DM_CTCCEX_SUCESS;
				}
				else
				{
					autoRegResult = DM_CTCCEX_FAIL;
				}				
			}

			break;
		}
		else
		{
			osDelay(2000);
		}
	}

	if(autoRegResult != DM_CTCCEX_SUCESS)
	{
		UINT8 count = 0;
		count = mwGetCtccExAutoRegFailCount();
		count++;
		mwSetCtccExAutoRegFailCount(count);		
		if(count < DM_CTCCEX_FAIL_COUNTS)
		{
			INT32 RegTime = mwGetCtccExAutoRegTime();
			if(RegTime == 0)
			{
				slpManDeepSlpTimerStart(CTCCEx_AUTO_REG_RETRY_TIMEOUT_ID, 60*60*1000); /*wait for 1 hour, and then resend reg packet */
			}
			else
			{
				slpManDeepSlpTimerStart(CTCCEx_AUTO_REG_RETRY_TIMEOUT_ID, RegTime*60*1000); /*wait for 1 hour, and then resend reg packet */	
			}
			ECOMM_TRACE(UNILOG_PLA_APP, startAutoRegHttp1_6, P_SIG, 0, "autoReg fail,wait for 1 hour, and then resend reg packet");		
		}
		else 
		{
			ECOMM_TRACE(UNILOG_PLA_APP, startAutoRegHttp1_6_1, P_SIG, 0, "autoReg Failed for more than 10 times");				
		}
	}
	else
	{
		INT32 RegTime = mwGetCtccExAutoRegTime();
		if(RegTime == 0)
		{
			slpManDeepSlpTimerStart(CTCC_AUTO_REG_RETRY_TIMEOUT_ID2, 12*60*60*1000); /*wait for 1 hour, and then resend reg packet */
		}
		else 
		{
			slpManDeepSlpTimerStart(CTCC_AUTO_REG_RETRY_TIMEOUT_ID2, RegTime*60*1000); /*wait for 1 hour, and then resend reg packet */
		}
		ECOMM_TRACE(UNILOG_PLA_APP, startAutoRegHttp1_7, P_SIG, 0, "autoReg SUCESS, start Periodic timer to autoReg");	
	}
	
    /*delete client*/
	httpContext->status = HTTPSTAT_CLOSED;
    httpClose(httpContext->clientContext);


	free(httpContext->clientContext);
	free(httpContext->clientData->postContentType);
	free(httpContext);
	free(httpPayload);
	httpContext = NULL;
    return autoRegResult;

}


extern UINT32 mwGetSimCcidValue(UINT8 *ccid, UINT8 len);
extern UINT32 mwSetSimCcidValue(UINT8 *ccid, UINT8 len);
// 开机第一次执行函数
void ecAutoRegisterCtccExTask(void *argument)
{
	INT8 imei[IMEI_LEN+1] = {0};
	UINT8 imsi[IMSI_LEN+1] = {0};
	UINT8 flashCCID[CCID_LEN+1] = {0};
	UINT8 simCCID[CCID_LEN+1] = {0};
    //UINT8 imsiReadyFlag = 0;
    UINT8 networkReadyFlag = 0;
	UINT8 networkState = 0;
    UINT8 cfun = 0xff;
    INT32 msgWaitCount = 1;
    dmInterMsg dmMsg;
	int ret ;
	CHAR *regAck = NULL;
	UINT8	status;
	slpManSlpState_t slpState = slpManGetLastSlpState();

	if(SLP_HIB_STATE == slpState)
	{
		osThreadExit(); 	 
	}
	else if(SLP_ACTIVE_STATE ==slpState)  //上电复位，失败次数初始化为0
	{
		mwSetCtccExAutoRegFailCount(0);
	}
	char recvBuf[50]= {0};
	
    memset(&dmMsg, 0, sizeof(dmInterMsg));
    dmExMsgHandle = xQueueCreate(DM_MSG_MAX_NUMB, sizeof(dmInterMsg));
    registerPSEventCallback(NB_GROUP_ALL_MASK, dmExNetWorkStatusCallback);
    while(msgWaitCount)
    {
        xQueueReceive(dmExMsgHandle, &dmMsg, DM_MSG_RECV_TIMEOUT);

		ECOMM_TRACE(UNILOG_DM, ecAutoRegisterCtccExTask_4, P_ERROR, 1, "dmMsg.cmdType: %d", dmMsg.cmdType);

        switch(dmMsg.cmdType)
        {
            case DM_MSG_NETWORK_READY:
                networkReadyFlag = 1;
                appGetCFUN(&cfun);
                ECOMM_TRACE(UNILOG_DM, ecAutoRegisterCtccExTask_0, P_SIG, 2, "dm network is ready %d %d", networkReadyFlag, cfun);

				msgWaitCount--;
				break;
        }

		ECOMM_TRACE(UNILOG_DM, ecAutoRegisterCtccExTask_6, P_ERROR, 0, "appGetCeregStateSync 1");

		ret = appGetCeregStateSync(&networkState);

		ECOMM_TRACE(UNILOG_DM, ecAutoRegisterCtccExTask_7, P_ERROR, 0, "appGetCeregStateSync 2");
		if(ret == NBStatusSuccess)
		{
			if(status == CMI_PS_REG_HOME)
			{
				
				ECOMM_TRACE(UNILOG_DM, ecAutoRegisterCtccExTask_1, P_SIG, 1, "dm network StateSync %d", networkState);
			}
		}
		else
		{
			ECOMM_TRACE(UNILOG_DM, ecAutoRegisterCtccExTask_5, P_ERROR, 0, "osDelay(3000)");
			osDelay(3000);
		}
    }
	
	if(networkReadyFlag == 1 && networkState==1)
	{

		ECOMM_TRACE(UNILOG_PLA_APP, ecAutoRegisterCtccExTask_2, P_ERROR, 0, "autoReg network is ready");

		osaGetImeiNumSync((CHAR *)imei);
		ECOMM_STRING(UNILOG_PLA_APP, ecAutoRegisterCtccExTask_3, P_ERROR, "autoReg get imei ok, imei is %s", (UINT8 *)imei);

		appGetImsiNumSync((CHAR *)imsi);
		ECOMM_STRING(UNILOG_PLA_APP, ecAutoRegisterCtccExTask_4, P_ERROR, "autoReg get imsi is %s", (UINT8 *)imsi);

		appGetIccidNumSync((CHAR *)simCCID);
		ECOMM_STRING(UNILOG_PLA_APP, ecAutoRegisterCtccExTask_5, P_ERROR, "autoReg get current iccid is %s", (UINT8 *)simCCID);

		mwGetSimCcidValue(flashCCID, CCID_LEN);
        ECOMM_STRING(UNILOG_PLA_APP, ecAutoRegisterCtccExTask_6, P_ERROR, "autoReg get previous iccid is %s", (UINT8 *)flashCCID);	

		if(strcmp((CHAR *)flashCCID, (CHAR *)simCCID) != 0)
		{
			//功能性触发自注册，初始化周期性重发 初始值，0.5天
			mwSetCtccExAutoRegCount(1);
			
			ECOMM_TRACE(UNILOG_PLA_APP, ecAutoRegisterCtccExTask_7, P_ERROR, 0, "autoReg find new sim iccid, start auto register");
			ret = EX_startAutoRegHttp((uint8_t *)imei, simCCID, imsi);
			if(ret == DM_CTCCEX_SUCESS)
			{
				regAck = (CHAR *)mwGetEcAutoRegAckPrint();
				sprintf(recvBuf,"\r\n%s\r\n",regAck);
				atCmdDirectSendStr((uint8_t*)recvBuf, strlen(recvBuf));
				mwSetSimCcidValue((uint8_t*)simCCID, CCID_LEN);
                mwSetCtccExAutoRegFlag(ALREADY_REGISTER);
                ECOMM_TRACE(UNILOG_PLA_APP, ecAutoRegisterCtccExTask_7_1, P_ERROR, 0, "autoReg done sucess,record current iccid to NV");
			}
			else
			{

				if(mwGetCtccExAutoRegErrFlag() == 1)
				{
					UINT8 count = mwGetCtccExAutoRegFailCount();
					char buf[25] = {0};
					sprintf(buf,"\r\n+AUTOREG ERROR Count:%d\r\n",count);
					atCmdDirectSendStr((uint8_t*)buf, strlen(buf));
				}
				osDelay(100);
				ECOMM_TRACE(UNILOG_PLA_APP, ecAutoRegisterCtccExTask_7_3, P_ERROR, 0, "autoReg error");
			}
		}
		else if(strcmp((CHAR *)flashCCID, (CHAR *)simCCID) == 0)
		{
			// 开机走这里
			ECOMM_TRACE(UNILOG_PLA_APP, ecAutoRegisterCtccExTask_8, P_ERROR, 0, "autoReg find same sim iccid");
			UINT8 ctccEx_autoreg_flag = 0xff;
			ctccEx_autoreg_flag = mwGetCtccExAutoRegFlag();
			if(ctccEx_autoreg_flag != 2) //判断自注册标志，是否已完成自注册
			{
				ECOMM_TRACE(UNILOG_PLA_APP, ecAutoRegisterCtccExTask_9, P_ERROR, 0, "autoReg not register before, start register");
				ret = EX_startAutoRegHttp((uint8_t *)imei, simCCID, imsi);
				if(ret == DM_CTCCEX_SUCESS)
				{
					regAck = (CHAR *)mwGetEcAutoRegAckPrint();
					sprintf(recvBuf,"\r\n%s\r\n",regAck);
					atCmdDirectSendStr((uint8_t *)recvBuf, strlen(recvBuf));
	          		mwSetCtccExAutoRegFlag(ALREADY_REGISTER);
	           		ECOMM_TRACE(UNILOG_PLA_APP, ecAutoRegisterCtccExTask_7_1, P_ERROR, 0, "autoReg done sucess,record current iccid to NV");
				}	
				else
				{
					if(mwGetCtccExAutoRegErrFlag() == 1)
					{
						UINT8 count = mwGetCtccExAutoRegFailCount();
						char buf[25] = {0};
						sprintf(buf,"\r\n+AUTOREG ERROR Count:%d\r\n",count);
						atCmdDirectSendStr((uint8_t *)buf, strlen(buf));
					}
	           		ECOMM_TRACE(UNILOG_PLA_APP, ecAutoRegisterCtccExTask_7_3, P_ERROR, 0, "autoReg error");
				}			
				
			}
			else
			{
				//已完成自注册，打开周期定时器
				ECOMM_TRACE(UNILOG_PLA_APP, ecAutoRegisterCtccExTask_7_4, P_ERROR, 0, "start Periodic timer to autoReg");
				INT32 RegTime = mwGetCtccExAutoRegTime();
				if(RegTime == 0)
				{
					slpManDeepSlpTimerStart(CTCC_AUTO_REG_RETRY_TIMEOUT_ID2, 12*60*60*1000); /*wait for 1 hour, and then resend reg packet */
				}
				else 
				{
					slpManDeepSlpTimerStart(CTCC_AUTO_REG_RETRY_TIMEOUT_ID2, RegTime*60*1000); /*wait for 1 hour, and then resend reg packet */
				}
			}
		}
		
		osDelay(1000*3);
		ECOMM_TRACE(UNILOG_PLA_APP, ecAutoRegisterCtccExTask_7_2, P_SIG, 0, "ecAutoRegisterCtccExTask exit!");
		osThreadExit();		 
	}
	osThreadExit();	    
}

// 保活执行函数
void ctccExDeepSleepTimeReg(void *argument)
{
	INT8 imei[IMEI_LEN+1] = {0};
	UINT8 imsi[IMSI_LEN+1] = {0};
	UINT8 flashCCID[CCID_LEN+1] = {0};
	UINT8 simCCID[CCID_LEN+1] = {0};
    //UINT8 imsiReadyFlag = 0;
    //UINT8 networkReadyFlag = 0;
	UINT8 networkState = 0;
    //UINT8 cfun = 0xff;
    //INT32 msgWaitCount = 1;
    //dmInterMsg dmMsg;
	int ret ;
	CHAR *regAck = NULL;
	//UINT8	status;

	char recvBuf[50]= {0};
	
	for(;;)
	{
		for(int i =0 ;i< 60 ;i++)
		{
			if(ctccExTimeRegFlag == 1)
			{
				ctccExTimeRegFlag = 0;
				networkState=1;
				break;
			}
			else
			{
				osDelay(1000);
			}
		}

		if(networkState==1)
		{

			ECOMM_TRACE(UNILOG_PLA_APP, ecAutoRegisterCtccExTask_2, P_ERROR, 0, "autoReg network is ready");

			osaGetImeiNumSync((CHAR *)imei);
			ECOMM_STRING(UNILOG_PLA_APP, ecAutoRegisterCtccExTask_3, P_ERROR, "autoReg get imei ok, imei is %s", (UINT8 *)imei);

			appGetImsiNumSync((CHAR *)imsi);
			ECOMM_STRING(UNILOG_PLA_APP, ecAutoRegisterCtccExTask_4, P_ERROR, "autoReg get imsi is %s", (UINT8 *)imsi);

			appGetIccidNumSync((CHAR *)simCCID);
			ECOMM_STRING(UNILOG_PLA_APP, ecAutoRegisterCtccExTask_5, P_ERROR, "autoReg get current iccid is %s", (UINT8 *)simCCID);

			mwGetSimCcidValue(flashCCID, CCID_LEN);

			ret = EX_startAutoRegHttp((uint8_t *)imei, simCCID, imsi);
			if(ret == DM_CTCCEX_SUCESS)
			{
				regAck = (CHAR *)mwGetEcAutoRegAckPrint();
				sprintf(recvBuf,"\r\n%s\r\n",regAck);
				atCmdDirectSendStr((uint8_t *)recvBuf, strlen(recvBuf));
				mwSetSimCcidValue(simCCID, CCID_LEN);
	            mwSetCtccExAutoRegFlag(ALREADY_REGISTER);
	            ECOMM_TRACE(UNILOG_PLA_APP, ecAutoRegisterCtccExTask_7_1, P_ERROR, 0, "autoReg done sucess,record current iccid to NV");
			}
			else
			{
				if(mwGetCtccExAutoRegErrFlag() == 1)
				{
					UINT8 count = mwGetCtccExAutoRegFailCount();
					char buf[25] = {0};
					sprintf(buf,"\r\n+AUTOREG ERROR Count:%d\r\n",count);
					atCmdDirectSendStr((uint8_t *)buf, strlen(buf));
				}
				osDelay(100);
				ECOMM_TRACE(UNILOG_PLA_APP, ecAutoRegisterCtccExTask_7_3, P_SIG, 0, "autoReg error");
			}
			
			ctccExReg_funcv1_sleep_vote(SYSTEM_STATUS_FREE);
			osDelay(1000*3);
			osThreadExit();				
			ctccExTimeRegisterTaskHandle= NULL;
		}

	}
}

void ctccExReg_funcv1_sleep_vote(system_ctcc_status_e status)
{
    uint8_t counter = 0;
    slpManSlpState_t pstate;

    if(status==SYSTEM_STATUS_FREE)
    {
        if(RET_TRUE == slpManCheckVoteState(ctccExtSlpHandler, &pstate, &counter))
        {
            for(;counter > 0; counter -- )
            {
				slpManPlatVoteEnableSleep(ctccExtSlpHandler, SLP_SLP1_STATE);
            }
        }
    }
    else
    {
        if(RET_TRUE == slpManCheckVoteState(ctccExtSlpHandler, &pstate, &counter))
        {
			slpManPlatVoteDisableSleep(ctccExtSlpHandler, SLP_SLP1_STATE);
        }
    }
}

void ctccExDeepSlpTimerExpFunc(uint8_t id)
{
    ECOMM_TRACE(UNILOG_PLA_APP, ctccExDeepSlpTimerExpFunc_1, P_ERROR, 1, "ctccExDeepSlpTimerExpFunc Timer Expired: TimerID = %u",id);
    if(id == CTCC_AUTO_REG_RETRY_TIMEOUT_ID2 )   //周期自注册定时器
    {
		INT32 RegTime = mwGetCtccExAutoRegTime();
		ECOMM_TRACE(UNILOG_PLA_APP, ctccExDeepSlpTimerExpFunc_3, P_ERROR, 1, "RegTime:%d",RegTime);
		if(RegTime == 0)
		{
			UINT32 count = 0;
			count =  mwGetCtccExAutoRegCount();
			mwSetCtccExAutoRegCount(count+1);
			count++;
			ECOMM_TRACE(UNILOG_PLA_APP, ctccExDeepSlpTimerExpFunc_2, P_ERROR, 1, "autoReg Periodic timer Counts:%d",count);
			if(((count / 60) >0 ) && ((count % 60) == 0))
			{
				ctccExTimeRegFlag =1;
				ctccExTimeRegInit();					
				ctccExReg_funcv1_sleep_vote(SYSTEM_STATUS_BUSY);		
			}
			else 
			{
				slpManDeepSlpTimerStart(CTCC_AUTO_REG_RETRY_TIMEOUT_ID2, 12*60*60*1000); /*wait for 1 hour, and then resend reg packet */
			}
		}
		else
		{
	    	ctccExTimeRegFlag =1;			
			ctccExTimeRegInit();		
			ctccExReg_funcv1_sleep_vote(SYSTEM_STATUS_BUSY);		
		}
    }
	else if(id == CTCCEx_AUTO_REG_RETRY_TIMEOUT_ID)   //自注册失败定时器
	{
	    ctccExTimeRegFlag =1;		
		ctccExTimeRegInit();	
		ctccExReg_funcv1_sleep_vote(SYSTEM_STATUS_BUSY);		
	}
}

void ctccExTimeRegInit(void)
{
 	osThreadAttr_t task_attr;
    slpManApplyPlatVoteHandle("CTCCEX_DM",&ctccExtSlpHandler);
    memset(&task_attr, 0, sizeof(task_attr));
    task_attr.name = "ctccAutoTimeReg";
    task_attr.stack_size = 2300;
    task_attr.priority = osPriorityBelowNormal5;

	
    ctccExTimeRegisterTaskHandle= osThreadNew(ctccExDeepSleepTimeReg, NULL,&task_attr);
    if(ctccExTimeRegisterTaskHandle == NULL)
    {

    }	
}

