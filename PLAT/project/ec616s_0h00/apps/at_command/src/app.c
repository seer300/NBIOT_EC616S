/****************************************************************************
 *
 * Copy right:   2017-, Copyrigths of EigenComm Ltd.
 * File name:    app.c
 * Description:  EC616S at command demo entry source file
 * History:      Rev1.0   2018-07-12
 *
 ****************************************************************************/
#include "string.h"
#include "bsp.h"
#include "bsp_custom.h"
#include "ostask.h"
#include "debug_log.h"
#include "plat_config.h"
#include "app.h"
#include "FreeRTOS.h"
#include "at_def.h"
#include "at_api.h"
#include "mw_config.h"
#include "slpman_ec616s.h"
#include "hal_uart_atcmd.h"
/*****MG 0726 add******/
/***************SIM card Identify code**********************/
#include "ps_event_callback.h"
#include "netmgr.h"
#include "queue.h"
 
/********MG 0823 add -SBT************/
#include "FreeRTOSConfig.h"  // add by Jack 2022.08.19
#include "heap_4.h"
#include "ps_ps_if.h"
#include "ps_lib_api.h"
/********MG 0823 end -SBT************/

/*********MG 0809 add - hejiaqin***************/
#define INIT_TASK_STACK_SIZE    (512)
/*********MG 0809 end - hejiaqin***************/

static StaticTask_t             initSIMTask;
static UINT8                    SIMTaskStack[INIT_TASK_STACK_SIZE];
QueueHandle_t SIMMsgHandle = NULL;
osThreadId_t  SIMTaskHandle = NULL;
osMutexId_t   SIMCFUNMutex = NULL;
uint8_t SIMSlpHandler = 0xff;


typedef struct
{
    INT32 cmdType;
    UINT8 imsi[17];
}SIMInterMsg;

#define SIM_MSG_NETWORK_READY   1 
#define SIM_MSG_SIM_READY       2 
#define SIM_MSG_SIM_REMOVED     3

#define SIM_MSG_MAX_NUMB        6 
#define SIM_MSG_TIMEOUT         1000
#define SIM_MSG_RECV_TIMEOUT    4000
#define SIM_LOOP_NUM			20

/**************************************************/
/*****MG 0726 end******/



#if defined(FEATURE_CTCC_DM_ENABLE) || defined(FEATURE_CUCC_DM_ENABLE) || defined(FEATURE_CMCC_DM_ENABLE)
#include "autoreg_common.h"
#endif

extern void ecAutoRegisterInit(void);


/*****MG 0726 add******/
/*
static void appBeforeSlp1(void *pdata, slpManLpState state)
{
	//atUartPrint("appBeforeSlp1\r\n");
    GPIO_PinWrite(7, 1 << 7, 0);
    
}

static void appAfterSlp1(void *pdata, slpManLpState state)
{
	//atUartPrint("appAfterSlp1\r\n");
    GPIO_PinWrite(7, 1 << 7, 1);
}
*/
/***************SIM card Identify code**********************/
#if 1
static INT32 SIMPSUrcCallback(urcID_t eventID, void *param, UINT32 paramLen)
{
	NmAtiNetifInfo *netif = NULL;
	SIMInterMsg dmMsg;
	CmiSimImsiStr *imsi = NULL;
	memset(&dmMsg, 0, sizeof(SIMInterMsg));
	
    switch(eventID)
    {
        case NB_URC_ID_PS_NETINFO:
        {
            netif = (NmAtiNetifInfo *)param;
            if (netif->netStatus == NM_NETIF_ACTIVATED)
            {
                dmMsg.cmdType = SIM_MSG_NETWORK_READY;
                if(SIMMsgHandle != NULL)
                {
                    xQueueSend(SIMMsgHandle, &dmMsg, SIM_MSG_TIMEOUT);
                    ECOMM_TRACE(UNILOG_DM, SIMPSUrcCallback_1, P_INFO, 0, "network is ready");
                }
                else
                {
                    ECOMM_TRACE(UNILOG_DM, SIMPSUrcCallback_2, P_ERROR, 0, "network dmMsgHandle is NULL");
                }
            }
            break;
        }
		case NB_URC_ID_SIM_READY:
		{
		    imsi = (CmiSimImsiStr *)param;
            memcpy(dmMsg.imsi, imsi->contents, imsi->length);
			dmMsg.cmdType = SIM_MSG_SIM_READY;
			
			if(SIMMsgHandle != NULL)
			{
				xQueueSend(SIMMsgHandle, &dmMsg, SIM_MSG_TIMEOUT);
				ECOMM_TRACE(UNILOG_DM, SIMPSUrcCallback_3, P_INFO, 0, "sim is ready");
			}
			else
			{
				ECOMM_TRACE(UNILOG_DM, SIMPSUrcCallback_4, P_ERROR, 0, "sim dmMsgHandle is NULL");
			}
			break;
		}
		case NB_URC_ID_SIM_REMOVED:
		{
			dmMsg.cmdType = SIM_MSG_SIM_REMOVED;
			if(SIMMsgHandle != NULL)
			{
				xQueueSend(SIMMsgHandle, &dmMsg, SIM_MSG_TIMEOUT);
				ECOMM_TRACE(UNILOG_DM, SIMPSUrcCallback_5, P_INFO, 0, "sim is removed");
			}
			else
			{
				ECOMM_TRACE(UNILOG_DM, SIMPSUrcCallback_6, P_ERROR, 0, "sim dmMsgHandle is NULL");
			}
			break;
		}
		default:
			break;

	}
	return 0;
}


static void SIMTaskAPP(void *arg)
{
	//UINT8 imsi[17] = {0};
	UINT8 imsiReadyFlag = 0;
    UINT8 networkReadyFlag = 0;
	INT32 msgWaitCount = SIM_LOOP_NUM;
	SIMInterMsg dmMsg;

	bool simExistedFlag = false;
	memset(&dmMsg, 0, sizeof(SIMInterMsg));
	SIMMsgHandle = xQueueCreate(SIM_MSG_MAX_NUMB, sizeof(SIMInterMsg));	

	if(slpManGetLastSlpState() == SLP_HIB_STATE)
	{
		ECOMM_TRACE(UNILOG_DM, Sleep_HIB_0 , P_INFO, 0, "wake up from HIB!");
		goto EXIT;
	}

	while(msgWaitCount)
	{
		xQueueReceive(SIMMsgHandle, &dmMsg, SIM_MSG_RECV_TIMEOUT);

        switch(dmMsg.cmdType)
        {
            case SIM_MSG_NETWORK_READY:
            {
				networkReadyFlag = 1;
				ECOMM_TRACE(UNILOG_DM, NETWORK_READY_0, P_INFO, 1, "network is ready %d", networkReadyFlag);
				//atUartPrint("network is ready\r\n");
				break;

			}
            case SIM_MSG_SIM_READY:
			{
				ECOMM_TRACE(UNILOG_DM, SIM_READY_0, P_INFO, 1, "SIM is ready");	
				imsiReadyFlag =1;
				simExistedFlag = true;
				//atUartPrint("SIM is ready\r\n");
				
				break;
			}
			case SIM_MSG_SIM_REMOVED:
			{
				ECOMM_TRACE(UNILOG_DM, SIM_REMOVED_0, P_INFO, 1, "SIM is removed");
				
				//atUartPrint("SIM is removed,set CFUN\r\n");
#if 0				
				//psSetGPRSAttached(atHandle, TRUE); //���������ɾ����
				psSetAttachState(atHandle, TRUE);
#endif		

				osMutexAcquire(SIMCFUNMutex, osWaitForever);
				appSetCFUN(0);
				appSetCFUN(1);
				//���總��
				ECOMM_TRACE(UNILOG_DM, SIM_REMOVED_1 , P_INFO, 0, "remove->CFUN1");
				UINT32 atHandle = AT_SET_SRC_HANDLER(0, 0, 0);
				psSetAttachState(atHandle, TRUE);
				osMutexRelease(SIMCFUNMutex);				
				break;
			}
			default:
				break;
        }
		
		//if((networkReadyFlag == 1)&&(imsiReadyFlag == 1))
		if(imsiReadyFlag == 1)
		{
			break;
		}
		osDelay(10);
		msgWaitCount--;
		
	}

	
	{
		if(!simExistedFlag)
		{
			osMutexAcquire(SIMCFUNMutex, osWaitForever);
			ECOMM_TRACE(UNILOG_DM, ReadyFlag_0_0 , P_INFO, 0, "CFUN0");
			slpManPlatVoteDisableSleep(SIMSlpHandler, SLP_SLP2_STATE);
			appSetCFUN(0);
			appSetCFUN(1);
			//���總��
			ECOMM_TRACE(UNILOG_DM, ReadyFlag_0_1 , P_INFO, 0, "CFUN1");
			UINT32 atHandle1 = AT_SET_SRC_HANDLER(0, 0, 0);
			psSetAttachState(atHandle1, TRUE);
			ECOMM_TRACE(UNILOG_DM, ReadyFlag_0 , P_INFO, 0, "SIM and network is ready");
			slpManPlatVoteEnableSleep(SIMSlpHandler, SLP_SLP2_STATE);
			osMutexRelease(SIMCFUNMutex);
		}
		else
		{
			ECOMM_TRACE(UNILOG_DM, ReadyFlag_1 , P_INFO, 0, "SIM is Existed ready!");
		}
		if(SIMMsgHandle != NULL)
		{
			deregisterPSEventCallback(SIMPSUrcCallback);
			vQueueDelete(SIMMsgHandle);
			SIMMsgHandle = NULL;
		}
		osThreadExit();
		return;
	}

EXIT:
	
	if(SIMMsgHandle != NULL)
	{
		deregisterPSEventCallback(SIMPSUrcCallback);
		vQueueDelete(SIMMsgHandle);
		SIMMsgHandle = NULL;
	}
	osThreadExit();

}

#endif

/**************************************************/
/*****MG 0726 end******/


/**
  \fn          static void appInit(void *arg)
  \brief
  \return
*/
static void appInit(void *arg)
{
    uint8_t ec_autoreg_enable_flag = 0xff;
#ifdef THIRDPARTY_ABUP_FOTA_ENABLE
    uint32_t ec_abup_enable_flag = 0xff;
#endif
/*****MG 0726 add******/
/***************SIM card Identify code**********************/
#if 1
	LastResetState_e App_ResetReason = appGetLastResetReason();
	if(App_ResetReason == LAST_RESET_POR  || App_ResetReason == LAST_RESET_SWRESET)
	{	
		slpManApplyPlatVoteHandle("SIMHIB",&SIMSlpHandler);
		ECOMM_TRACE(UNILOG_PLA_APP, create_SIMTask_0, P_SIG, 0, "create SIM task");
		osThreadAttr_t task_attr;
		registerPSEventCallback(NB_GROUP_ALL_MASK, SIMPSUrcCallback);
		memset(&task_attr,0,sizeof(task_attr));
		memset(SIMTaskStack, 0xA5, INIT_TASK_STACK_SIZE);
		task_attr.name = "SIMTask";
		task_attr.stack_mem = SIMTaskStack;
		task_attr.stack_size = INIT_TASK_STACK_SIZE;
		task_attr.priority = osPriorityNormal;
		task_attr.cb_mem = &initSIMTask;//task control block
		task_attr.cb_size = sizeof(StaticTask_t);//size of task control block

		SIMTaskHandle = osThreadNew(SIMTaskAPP, NULL, &task_attr);
	}
#endif
/*****MG 0726 end******/

/**************************************************/
	
    atCmdRegisterAtChannel();

    ec_autoreg_enable_flag = mwGetEcAutoRegEnableFlag();
    if(ec_autoreg_enable_flag == 2)
    {
        ECOMM_TRACE(UNILOG_PLA_APP, ec_autoReg100, P_SIG, 0, "autoReg is enable");
        #if defined(FEATURE_CTCC_DM_ENABLE) || defined(FEATURE_CUCC_DM_ENABLE) || defined(FEATURE_CMCC_DM_ENABLE)
        ecAutoRegisterInit();
        #else
        ECOMM_TRACE(UNILOG_PLA_APP, ec_autoReg101, P_SIG, 0, "autoReg all the reg code is not compiled");
        #endif
    }
    else
    {
        ECOMM_TRACE(UNILOG_PLA_APP, ec_autoReg102, P_SIG, 0, "autoReg is disable");
    }
    //Below are app low power entrys
    // 1. CTIOT
#ifdef FEATURE_CTWINGV1_5_ENABLE
    slpManRestoreUsrNVMem();
    extern void  ctiotEngineInit();
    ctiotEngineInit();
#endif
    // 2. ONENET
#ifdef FEATURE_CISONENET_ENABLE
    extern void onenetEngineInit();
    onenetEngineInit();
#endif
#ifdef FEATURE_LIBCOAP_ENABLE
    extern void coapEngineInit(uint32_t autoreg_flag);
    coapEngineInit(0);
#endif

#ifdef FEATURE_WAKAAMA_ENABLE

	ECOMM_TRACE(UNILOG_PLA_APP, mwGetLwm2mPlatform_1, P_SIG, 0, "other lwm2m platform,nos need restore client form wakeup");
	extern void lwm2mEngineInit(uint8_t autoLoginFlag);
	lwm2mEngineInit(0);

#endif

#ifdef THIRDPARTY_ABUP_FOTA_ENABLE
    extern void abupfotaInit(void);
    ec_abup_enable_flag = mwGetAbupFotaEnableFlag();    
    if(ec_abup_enable_flag == 1)
    {
        abupfotaInit();
    }

#endif

/*****MG 0726 add******/

//#ifdef CUSTOMER_DAHUA
#if 0
    {   
    unsigned char rd[2];
    int len = 2;
    if(0==file_read(rd, len,1))
    {
    
        if(rd[0] == 0x55)
        {
            slpManIOLevelSel(1);
            slpManNormalIOVoltSet(IOVOLT_2_80V);
        }
        else if(rd[0] == 0xAA)
       {
            slpManIOLevelSel(0);
            slpManNormalIOVoltSet(IOVOLT_1_80V);
        }
        else
       {
             slpManIOLevelSel(1);
             slpManNormalIOVoltSet(IOVOLT_2_80V);
             rd[0]=0x55;
             file_write(rd, 1, 1); 
        }        
    }
    else
    {
        slpManIOLevelSel(0);
        slpManNormalIOVoltSet(IOVOLT_2_80V);  
        atCmdUartChangeConfig(0,0,0,1);
    }
  
    if(rd[1]!=0xaa)
    {
        ECOMM_TRACE(UNILOG_PLA_APP, ec_autoReg103, P_SIG, 0, "write baud match!");
        atCmdUartChangeConfig(0,0,0,1);
        rd[1]=0xaa;
        file_write(rd+1, 1, 2);       
    }
  }

    gpio_singleOut_init(7);    
	slpManRegisterUsrdefinedBackupCb(appBeforeSlp1,NULL,SLPMAN_SLEEP1_STATE);
    slpManRegisterUsrdefinedRestoreCb(appAfterSlp1,NULL,SLPMAN_SLEEP1_STATE);

#endif
/*****MG 0726 end******/
//#ifdef FEATURE_BC260Y_AT_ENABLE
	//slpManIOLevelSel(1);
	//slpManNormalIOVoltSet(IOVOLT_1_80V);
	//slpManNormalIOVoltSet(IOVOLT_3_30V);
/*
	slpManIOLevelSel(0);
	slpManNormalIOVoltSet(IOVOLT_3_30V);
*/
//#endif
}

/**
  \fn          int main_entry(void)
  \brief       main entry function.
  \return
*/
void main_entry(void)
{
    BSP_CommonInit();
    osKernelInitialize();
    registerAppEntry(appInit, NULL);
    if (osKernelGetState() == osKernelReady)
    {
        osKernelStart();
    }
    while(1);

}
/********MG 0823 add -SBT************/
#if configUSE_IDLE_HOOK 
void vApplicationIdleHook( void ){

	size_t mem_free = xPortGetFreeHeapSize();
	uint32_t  mem_per  = (uint32_t)(((float)(gTotalHeapSize - mem_free) * 100.0f) / (float)gTotalHeapSize);
	ECOMM_TRACE(UNILOG_PLA_APP, vApplicationIdleHook_0, P_ERROR, 1, "mem_per:%d",mem_per);

}
#endif

#if configUSE_MALLOC_FAILED_HOOK == 1
//*****************************************************************************
//
// FreeRTOS debugging functions.
//
//*****************************************************************************
void vApplicationMallocFailedHook(void) {
    //
    // Called if a call to pvPortMalloc() fails because there is insufficient
    // free memory available in the FreeRTOS heap.  pvPortMalloc() is called
    // internally by FreeRTOS API functions that create tasks, queues, software
    // timers, and semaphores.  The size of the FreeRTOS heap is set by the
    // configTOTAL_HEAP_SIZE configuration constant in FreeRTOSConfig.h.
    //
    
	ECOMM_TRACE(UNILOG_PLA_APP, MallocFailedHook_0, P_ERROR,3, "File:%s, Func:%s, Line:%d", __FILE__, __func__,__LINE__);

}
#endif
/********MG 0823 end -SBT************/

