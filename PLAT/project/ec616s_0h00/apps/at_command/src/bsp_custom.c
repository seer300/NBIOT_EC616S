/****************************************************************************
 *
 * Copy right:   2018 Copyrigths of EigenComm Ltd.
 * File name:    bsp_custom.c
 * Description:
 * History:
 *
 ****************************************************************************/
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include "clock_ec616s.h"
#include "bsp_custom.h"
#include "slpman_ec616s.h"
#include "plat_config.h"
#include "debug_log.h"
#include "os_exception.h"
#include "hal_uart_atcmd.h"
#include "timer_ec616s.h"
#include "rte_device.h"
#ifdef FEATURE_CISONENET_ENABLE
#include "at_onenet_task.h"
#endif

#ifdef FEATURE_CTWINGV1_5_ENABLE
#include "at_ctlwm2m_autoupdate.h"
#endif

#if (WDT_FEATURE_ENABLE==1)
#include "wdt_ec616s.h"
#define WDT_TIMEOUT_VALUE     (20)            // in unit of second, shall be less than 256s
#endif


extern ARM_DRIVER_USART Driver_LPUSART1;

/*
 *  set printf and at command uart port
 */
void SetAtUart()
{
    uint32_t baudRate = BSP_GetPlatConfigItemValue(PLAT_CONFIG_ITEM_AT_PORT_BAUDRATE);
    uint32_t frameFormat = BSP_GetPlatConfigItemValue(PLAT_CONFIG_ITEM_AT_PORT_FRAME_FORMAT);


    // check if auto baud rate flag is set
    if(baudRate & 0x80000000UL)
    {
        // re-enable auto baud detection on POR, otherwise keep setting if wakeup from other low power modes
        if(slpManGetLastSlpState() == SLP_ACTIVE_STATE)
        {
            // Shall overwrite previous detection value for corner case:
            // previous detection e.g 9600 is recorded, when power on again, the baud rate is going to change to 115200, however device enter
            // lower poer mode before auto detection is done, after wakeup, it'll mess up, so we need to keep this state sync by saving setting
            if(baudRate & 0x7FFFFFFFUL)
            {
                BSP_SetPlatConfigItemValue(PLAT_CONFIG_ITEM_AT_PORT_BAUDRATE, 0x80000000UL);
                BSP_SavePlatConfigToFs();
            }

            baudRate = 0; // auto baud rate

        }
        else
        {
            baudRate &= 0x7FFFFFFFUL;
        }
    }
    else
    {
        baudRate &= 0x7FFFFFFFUL;
    }

    UsartAtCmdHandle = &CREATE_SYMBOL(Driver_LPUSART, 1);

    atCmdInitUartHandler(UsartAtCmdHandle, baudRate, frameFormat);

}

void GPR_SetUartClk(void)
{
    GPR_ClockDisable(GPR_UART0FuncClk);
    GPR_ClockDisable(GPR_UART1FuncClk);

    GPR_SetClockSrc(GPR_UART0FuncClk, GPR_UART0ClkSel_26M);
    GPR_SetClockSrc(GPR_UART1FuncClk, GPR_UART1ClkSel_26M);

    GPR_ClockEnable(GPR_UART0FuncClk);
    GPR_ClockEnable(GPR_UART1FuncClk);

    GPR_SWReset(GPR_ResetUART0Func);
    GPR_SWReset(GPR_ResetUART1Func);
}


static void PMU_WakeupPadInit(void)
{
    
    const padWakeupSettings_t cfg =
    {
        false, true             // group0 posedge, negedge
    };
	//if SLM160CA3D, cfg true,false

    slpManSetWakeupPad(cfg);
}

#if (WDT_FEATURE_ENABLE == 1)

/*
 *  WDT Initialize, wdt timeout value is 20s
 *  Parameter:   none
 */
void BSP_WdtInit(void)
{
    // Config WDT clock, source from 32.768KHz and divide by WDT_TIMEOUT_VALUE
    GPR_SetClockSrc(GPR_WDGFuncClk, GPR_WDGClkSel_32K);
    GPR_SetClockDiv(GPR_WDGFuncClk, WDT_TIMEOUT_VALUE);

    wdt_config_t wdtConfig;
    wdtConfig.mode = WDT_InterruptResetMode;
    wdtConfig.timeoutValue = 32768U;
    WDT_Init(&wdtConfig);
}

#endif

void NMI_Handler()
{
    ECOMM_TRACE(UNILOG_PLA_APP, enter_NMI_handler, P_ERROR, 0, "WDT timeout!!! Enter NMI Handler!!!");
    // If we have been in exception handler excecution, we shall resume it.
    if(is_in_excep_handler())
    {
        WDT_Stop();
    }
    else
    {
        if(BSP_GetPlatConfigItemValue(PLAT_CONFIG_ITEM_FAULT_ACTION) == EXCEP_OPTION_SILENT_RESET)
        {
            ResetReasonWrite(RESET_REASON_WDT);
            EC_SystemReset();
            while(1);
        }
        else
        {
            EC_ASSERT(0, 0, 0, 0);
        }
    }
}


void NetLightInit(void)
{
//******kt change bug for bc260y 2023-3-22********start****/
#if(defined(FEATURE_BC260Y_AT_ENABLE) || defined(FEATURE_SLM130F_BC28F_ENABLE))
	//默认关闭网络灯，AT+ECLEDMODE=1立即生效，复位保存
	MG_NetLightCtrl(); 

#else
    pad_config_t padConfig;
    PAD_GetDefaultConfig(&padConfig);

    padConfig.mux = NETLIGHT_PAD_ALT_FUNC;
    #ifdef FEATURE_SLM190_ENABLE
    PAD_SetPinConfig(10+11, &padConfig);
	#else	
    PAD_SetPinConfig(NETLIGHT_PAD_INDEX, &padConfig);
    #endif
    // Config PWM clock, source from 26MHz and divide by 1
    CLOCK_SetClockSrc(GPR_TIMER4FuncClk, GPR_TIMER4ClkSel_26M);
    CLOCK_SetClockDiv(GPR_TIMER4FuncClk, 1);

    TIMER_DriverInit();

    TIMER_Netlight_Enable(NETLIGHT_PWM_INSTANCE);
#endif
//******kt change bug for bc260y 2023-3-22********end****/

}
#ifdef FEATURE_SLM190_ENABLE
void gpiocfginit(void)
{
    pad_config_t padConfig;
    PAD_GetDefaultConfig(&padConfig);
    padConfig.mux = PAD_MuxAlt0; 
	padConfig.pullSelect = PAD_PullInternal; 
	padConfig.pullDownEnable = PAD_PullDownEnable;
	PAD_SetPinConfig(5+11, &padConfig);		
	PAD_SetPinConfig(7+11, &padConfig);		
	PAD_SetPinConfig(12+11, &padConfig);	

}
#endif

//MG 20230221 wakeup pin for reset
#define WAKEUP_RESET_TIMER DEEPSLP_TIMER_ID3

extern void atCmdUartResetChip();
int wakeup_reset_flag = 0;
int wakeup_pad0 = 0;
uint8_t reset_handle = 0xff;

osThreadId_t wakeup_reset_handle = NULL;
UINT32 current_ms = 0;
UINT32 first_time = 0;
UINT32 second_time = 0;
bool timer_flag = false;
bool reset_flag = false;
void reset_task_v1(void)
{
	while(1)
	{
		if(slpManGetWakeupPinValue() == 1)
		{
			atCmdUartResetChip(0);
		}
		osDelay(200);
	}
}
void wakeup_reset_ExpCallback(void)
{
    //atUartPrint("\r\n deepsleep timer test\r\n");

    if(slpManGetWakeupPinValue() == 0)
	{
		reset_flag = true;
	    //atUartPrint("\r\nslpManGetWakeupPinValue=0, reset\r\n");
	    //atCmdUartResetChip(0);
	   	osThreadAttr_t wakeup_reset_task_v1;
    	memset(&wakeup_reset_task_v1, 0, sizeof(wakeup_reset_task_v1));
    	wakeup_reset_task_v1.name = "wakeup_reset_task";
    	wakeup_reset_task_v1.stack_size = 1024;
    	wakeup_reset_task_v1.priority = osPriorityNormal;
		osThreadNew(reset_task_v1, NULL,&wakeup_reset_task_v1);
	}
	
	//atUartPrint("\r\n6s slpManGetWakeupPinValue=%d\r\n", slpManGetWakeupPinValue());

	//timer_flag = false;
	if(!reset_flag)
	{
		slpManDeepSlpTimerDel(WAKEUP_RESET_TIMER);
		slpManPlatVoteEnableSleep(reset_handle, SLP_SLP2_STATE);
		wakeup_pad0 = 0;
	}
}

void wakeup_reset_TimerStart(uint32_t timeout_ms)
{
    //atUartPrint("\r\ntimer start\r\n");
	wakeup_pad0++;
	timer_flag = false;
	if(wakeup_pad0 == 1)
	{
		slpManApplyPlatVoteHandle("wakeup_reset_TimerStart", &reset_handle);
		slpManPlatVoteDisableSleep(reset_handle, SLP_SLP2_STATE);
	}
	slpManDeepSlpTimerStart(WAKEUP_RESET_TIMER, timeout_ms);
}

//add by hefuyou 20220929 for update register status in sleep mode
extern void lwm2mclient_lifeTimeExpCallback(void);
static void ecDeepSlpTimerExpFunc(uint8_t id)
{
    ECOMM_TRACE(UNILOG_PLA_APP, ecDeepSlpTimerExpFunc_1, P_SIG, 1, "EC DeepSleep Timer Expired: TimerID = %u",id);

#if ONENET_AUTO_UPDATE_ENABLE
	// timer id 6 (defined in at_onenet_task.h) is used for auto update when onenet lifetime is expired
	// do not use this timer id if onenet auto update is enabled(the macro is defined in at_onenet_task.h). 
	if(id == CIS_LIFETIMEOUT_ID)
	{
		cis_lifeTimeExpCallback();
		
	}
#endif


#if CTLWM2M_AUTO_UPDATE_ENABLE
	// timer id 5 (defined in at_ctlwm2m_task.h) is used for auto update when ct lifetime is expired
	// do not use this timer id if ct auto update is enabled(the macro is defined in at_ctlwm2m_task.h). 
	if(id == CTLWM2M_LIFETIMEOUT_ID)
	{
		ctlwm2m_lifeTimeExpCallback();
	}
#endif

//add by hefuyou 20220929 for update register status in sleep mode
#ifdef  FEATURE_REF_AT_ENABLE
	if(id == DEEPSLP_TIMER_ID5)
	{
		lwm2mclient_lifeTimeExpCallback();
	}
#endif
//add end


//MG 20230222 add for wakeup reset
	if(MODLE_NAME == SLM160 && SLM160CA3C == 1)
	{
	    if(id == WAKEUP_RESET_TIMER)
	    {
		    wakeup_reset_ExpCallback();
	    }
	}
//add end

}

void reset_task()
{
    while(1)
	{	
		if(timer_flag)
			wakeup_reset_TimerStart(mwGetRstctlTime()*1000);

		osDelay(200);
	}
}
//MG add end

/*
 *  custom board related init
 *  Parameter:   none
 *  note: this function shall be called in OS task context for dependency of reading configure file
 *        which is implemented based on file system
 *  This function called by EC SDK automatically, no need to call by user
 */
void BSP_CustomInit(void)
{
	static bool CustomInitIsCalled = false;

	if(CustomInitIsCalled) return;

    extern void mpu_init(void);
    mpu_init();

    GPR_SetUartClk();

    SetAtUart();

    plat_config_raw_flash_t* rawFlashPlatConfig;
    plat_config_fs_t* fsPlatConfig;
	
    BSP_LoadPlatConfigFromRawFlash();

    rawFlashPlatConfig = BSP_GetRawFlashPlatConfig();
    fsPlatConfig = BSP_GetFsPlatConfig();

	//kt add
	MGModeFileInit();
	if(GetEnableMODE() == true)
	{
		BSP_SetPlatConfigItemValue(PLAT_CONFIG_ITEM_SLEEP_MODE, LP_STATE_ACTIVE);
		BSP_SetPlatConfigItemValue(PLAT_CONFIG_ITEM_ENABLE_PM, PMU_ENABLE_MAGIC);
		pmuSetDeepestSleepMode(LP_STATE_ACTIVE);
		BSP_SavePlatConfigToFs();
	}

    SetUnilogUart(PORT_USART_0, rawFlashPlatConfig->uartBaudRate, true);
    if(rawFlashPlatConfig && (rawFlashPlatConfig->logControl != 0 ))
    {
        //SetUnilogUart(PORT_USART_0, rawFlashPlatConfig->uartBaudRate, true);
        uniLogInitStart(UART_0_FOR_UNILOG);
        ECOMM_STRING(UNILOG_PLA_STRING, build_info, P_SIG, "%s", getBuildInfo());

        if(UsartAtCmdHandle)
        {
            ECOMM_TRACE(UNILOG_PLA_DRIVER, at_port_config, P_SIG, 4, "AT port config: baudRate:%u, dataBits: %u, parity:%u(0->NONE, 1->ODD, 2->EVEN), stopBits:%u",
                                                                        UsartAtCmdHandle->GetBaudRate(),
                                                                        (fsPlatConfig->atPortFrameFormat.config.dataBits == 0) ? 8: 7,
                                                                        fsPlatConfig->atPortFrameFormat.config.parity,
                                                                        (fsPlatConfig->atPortFrameFormat.config.stopBits == 2) ? 2 : 1);
        }

        extern uint32_t PmuSlowCntRead(void);
        ECOMM_TRACE(UNILOG_PLA_DRIVER, Enter_Active_2, P_VALUE, 1, "EC616 Active FullImg @ SC = %u",PmuSlowCntRead());           // for EPAT to Show EC616 Wakeup
    }

    ResetReasonInit();  // check and print reset reason

    /*------- Perform User APP Hardware Initialization Below -----*/
    /* Note: DO NOT put time-consuming operation here (better in appInit function)
       so that we can trigger LPUART recv as soon as possible     */

    ////////// wakeup pad 0 for button wakeup ///////////////
    PMU_WakeupPadInit();
	
//******kt change bug for bc260y 2022-10-8********start****/				
#ifdef FEATURE_BC260Y_AT_ENABLE 	
	slpManAPPSetAONFlag1(TRUE);
#endif
//******kt change bug for bc260y 2022-10-8********end****/

    NVIC_EnableIRQ(PadWakeup0_IRQn);

   
//******kt change bug for bc260y 2022-10-8********start****/				
#ifdef FEATURE_BC260Y_AT_ENABLE
		if((slpManGetWakeupSrc() == WAKEUP_FROM_PAD) || (slpManGetLatchPad() != 0) || (slpManGetWakeupSrc() == WAKEUP_FROM_UART) 
			|| (slpManGetWakeupSrc() == WAKEUP_FROM_POR))
#else
	if((slpManGetWakeupSrc() == WAKEUP_FROM_PAD) || (slpManGetLatchPad() != 0) || (slpManGetWakeupSrc() == WAKEUP_FROM_UART))
#endif
//******kt change bug for bc260y 2022-10-8********end****/
	
    {
        slpManStartWaitATTimer();           // start a timer to avoid sleep until slpWaitTime arrived
    }

#if (WDT_FEATURE_ENABLE == 1)
    if(BSP_GetPlatConfigItemValue(PLAT_CONFIG_ITEM_START_WDT))
    {
        BSP_WdtInit();
        WDT_Start();
    }
#endif
#ifdef FEATURE_SLM190_ENABLE
    gpiocfginit();
#endif
    NetLightInit();
/**********MG add 20221119**for default HIB******/
#ifdef FEATURE_SLM130F_BC28F_ENABLE	
	slpManSetPmuSleepMode(true,SLP_HIB_STATE,false);
#endif
/**********MG add 20221119********/


	slpManDeepSlpTimerRegisterExpCb(ecDeepSlpTimerExpFunc);
	
	CustomInitIsCalled = true;

    if(MODLE_NAME == SLM160 && SLM160CA3C == 1)
    {
   		if(wakeup_reset_handle == NULL)
	   	{
	   		//MG 20230221 add: wakeup pin for reset
	   		osThreadAttr_t wakeup_reset_task;
	   	    memset(&wakeup_reset_task, 0, sizeof(wakeup_reset_task));
	   	    wakeup_reset_task.name = "wakeup_reset_task";
	   	    wakeup_reset_task.stack_size = 1024;
	   	    wakeup_reset_task.priority = osPriorityNormal;
	   		wakeup_reset_handle = osThreadNew(reset_task, NULL,&wakeup_reset_task);
		}
    }
		
}


/**
  \fn        void NVIC_WakeupIntHandler(void)
  \brief      NVIC wakeup interrupt handler
  \param     void
 */


void Pad0_WakeupIntHandler(void)
{
    if(slpManExtIntPreProcess(PadWakeup0_IRQn)==false)
        return;

	 timer_flag = true;
	 
}

