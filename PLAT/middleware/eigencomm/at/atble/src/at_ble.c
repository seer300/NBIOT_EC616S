#ifdef BLE_TLINK_ENABLE

#include <stdlib.h>
#include <string.h>
#include "cmsis_os2.h"
#include "at_util.h"
#include "atc_decoder.h"
#include "at_ble.h"
#include "at_ble_mgbsp.h"
#include "at_ble_mgapp.h"
#include "at_ble_fota.h"
#include "mw_config.h"
#include "at_api.h"

extern void ble_wakeup_ctl();
extern MidWareNvmConfig    mwNvmConfig;
extern UINT8 BD_ENABLE;
extern int mBleStandby;
extern UINT8 g_ble_enable;

UINT8 blereset_flag = 0;
UINT8 blerecvmode = 0;

CmsRetId  bleAtCmd(const AtCmdInputContext* pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32 operaType = (UINT32)pAtCmdReq->operaType;

    CHAR sg_cmd[MAX_MSG_LEN] = {0};
    CHAR sg_type[MAX_MSG_LEN] = { 0 };
    //CHAR sg_arg1[BLE_MAC_LEN] = { 0 };
    //CHAR sg_arg2[BLE_MAC_LEN] = { 0 };
    UINT16 cmdlength;

    CHAR rspBuf[MAX_MSG_LEN] = { 0 };

    switch (operaType)
    {
    case AT_TEST_REQ:/* AT+BLE =? */
    {
        break;
    }
    case AT_SET_REQ:      /* AT+ble= */
    {
        if (atGetStrValue(pAtCmdReq->pParamList, 0, (UINT8 *)sg_cmd, MAX_MSG_LEN + 1, &cmdlength, (CHAR*)NULL) == AT_PARA_ERR)
        {
            rc = atcReply(reqHandle, AT_RC_ERROR, 100, NULL);
            break;
        }
        if (atGetStrValue(pAtCmdReq->pParamList, 1, (UINT8*)sg_type, MAX_MSG_LEN + 1, &cmdlength, (CHAR*)NULL) == AT_PARA_ERR)
        {
            rc = atcReply(reqHandle, AT_RC_ERROR, 100, NULL);
            break;
        }
        if (strcasecmp(sg_cmd, "get") == 0) {
			 if ((strcasecmp(sg_type, "sleepmode") != 0) && (strcasecmp(sg_type, "wakeupmode") != 0) && (strcasecmp(sg_type, "status") != 0)&& strcasecmp(sg_type, "ENABLE") != 0)
			{
			
//            if (get_ble_standyby() == 1 || bsp_enable == 0 && (strcasecmp(sg_type, "ENABLE") != 0)) { //无论啥状态都可以查
//                rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
//                break;
//            }
            

			if(mwGetBle_Enable() == 0 || mwGetBleSleep_Enable() == 0 ){ //cjh add 0709
                rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
                break;				
				}
        	}
            if (get_cmd(sg_type, rspBuf) == 0) {
                rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
                break;
            }
            else {
                rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)rspBuf);
                break;

            }
            //sprintf(rspBuf, "+VER: %s", SOFTWARE_INFO);
        }
        else if (strcasecmp(sg_cmd, "set") == 0) {
             if (strcasecmp(sg_type, "sleepmode") == 0) {
			 	
			 	if (get_ble_standyby() == 1)
				{
                    rc = atcReply(reqHandle, AT_RC_ERROR, 100, NULL);
                    break;
                }					
                memset(sg_cmd, 0, sizeof(sg_cmd));
                if (atGetStrValue(pAtCmdReq->pParamList, 2, (UINT8*)sg_cmd, MAX_MSG_LEN + 1, &cmdlength, (CHAR*)NULL) == AT_PARA_ERR)
                {
                    rc = atcReply(reqHandle, AT_RC_ERROR, 100, NULL);
                    break;
                }

                if (set_sleepmode(sg_cmd, rspBuf) == 0) {
                    rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
                    break;
                }
                else {
                    rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)rspBuf);
                    break;

                }
            }
			
            else if (strcasecmp(sg_type, "wakeupmode") == 0) {			

			if (get_ble_standyby() == 1)
			{
				rc = atcReply(reqHandle, AT_RC_ERROR, 100, NULL);
				break;
			}		

                memset(sg_cmd, 0, sizeof(sg_cmd));
                if (atGetStrValue(pAtCmdReq->pParamList, 2, (UINT8*)sg_cmd, MAX_MSG_LEN + 1, &cmdlength, (CHAR*)NULL) == AT_PARA_ERR)
                {
                    rc = atcReply(reqHandle, AT_RC_ERROR, 100, NULL);
                    break;
                }

                if (set_wakeupmode(sg_cmd, rspBuf) == 0) {
                    rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
                    break;
                }
                else {
                    rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)rspBuf);
                    break;

                }
            }			
            /*
                没有使能BLE，不执行其他命令
            */
            if ((strcasecmp(sg_type, "ENABLE") != 0) && (get_ble_standyby() == 1)) {
                rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
                break;
            }

            if (strcasecmp(sg_type, "ENABLE") == 0) {
				ble_enable();
				atcURC(AT_CHAN_DEFAULT, (char*)"Init BLE OK\r\n");
                rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)NULL);

                break;
            }
//			/*深休眠情况下，不执行*/
//			if(deepslep_enable == 0)
//				{
//                rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
//                break;				
//			}

			
            else if (strcasecmp(sg_type, "mac") == 0) {
				
			/*如果BLE未打开，不执行*/
			if ( mwGetBle_Enable() == 0) {
               		rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
                break;
            }
			/*如果BLE打开，但是处于休眠不执行*/			
			if(mwGetBleSleep_Enable() == 0)
			{
				 rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
				 break;
			}			
                memset(sg_cmd, 0, sizeof(sg_cmd));
                if (atGetStrValue(pAtCmdReq->pParamList, 2, (UINT8*)sg_cmd, MAX_MSG_LEN + 1, &cmdlength, (CHAR*)NULL) == AT_PARA_ERR)
                {
                    rc = atcReply(reqHandle, AT_RC_ERROR, 100, NULL);
                    break;
                }
                if (set_mac(sg_cmd, rspBuf) == 0) {
                    rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
                    break;
                }
                else {
                    rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)rspBuf);
                    break;

                }
            }
            else if (strcasecmp(sg_type, "txpwr") == 0) {
				
			/*如果BLE未打开，不执行*/
			if ( mwGetBle_Enable() == 0) {
               		rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
                break;
            }
			/*如果BLE打开，但是处于休眠不执行*/			
			if(mwGetBleSleep_Enable() == 0)
			{
				 rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
				 break;
			}

			
                memset(sg_cmd, 0, sizeof(sg_cmd));
                if (atGetStrValue(pAtCmdReq->pParamList, 2, (UINT8*)sg_cmd, MAX_MSG_LEN + 1, &cmdlength, (CHAR*)NULL) == AT_PARA_ERR)
                {
                    rc = atcReply(reqHandle, AT_RC_ERROR, 100, NULL);
                    break;
                }

                if (set_txpwr(sg_cmd, rspBuf) == 0) {
                    rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
                    break;
                }
                else {
                    rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)rspBuf);
                    break;

                }
            }
            else if (strcasecmp(sg_type, "name") == 0) {

			/*如果BLE未打开，不执行*/
			if ( mwGetBle_Enable() == 0) {
               		rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
                break;
            }
			/*如果BLE打开，但是处于休眠不执行*/			
			if(mwGetBleSleep_Enable() == 0)
			{
				 rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
				 break;
			}			

                memset(sg_cmd, 0, sizeof(sg_cmd));
                if (atGetStrValue(pAtCmdReq->pParamList, 2, (UINT8*)sg_cmd, MAX_MSG_LEN + 1, &cmdlength, (CHAR*)NULL) == AT_PARA_ERR)
                {
                    rc = atcReply(reqHandle, AT_RC_ERROR, 100, NULL);
                    break;
                }

                if (set_name(sg_cmd, rspBuf) == 0) {
                    rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
                    break;
                }
                else {
                    rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)rspBuf);
                    break;
                }
            }
            else if (strcasecmp(sg_type, "advd") == 0) {

			/*如果BLE未打开，不执行*/
			if ( mwGetBle_Enable() == 0) {
               		rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
                break;
            }
			/*如果BLE打开，但是处于休眠不执行*/			
			if(mwGetBleSleep_Enable() == 0)
			{
				 rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
				 break;
			}			

                memset(sg_cmd, 0, sizeof(sg_cmd));
                if (atGetStrValue(pAtCmdReq->pParamList, 2, (UINT8*)sg_cmd, MAX_MSG_LEN + 1, &cmdlength, (CHAR*)NULL) == AT_PARA_ERR)
                {
                    rc = atcReply(reqHandle, AT_RC_ERROR, 100, NULL);
                    break;
                }

                if (set_advd(sg_cmd, rspBuf) == 0) {
                    rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
                    break;
                }
                else {
                    rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)rspBuf);
                    break;

                }
            }
            else if (strcasecmp(sg_type, "Broadcast") == 0) {

			/*如果BLE未打开，不执行*/
			if ( mwGetBle_Enable() == 0) {
               		rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
                break;
            }
			/*如果BLE打开，但是处于休眠不执行*/			
			if(mwGetBleSleep_Enable() == 0)
			{
				 rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
				 break;
			}			

                memset(sg_cmd, 0, sizeof(sg_cmd));
                if (atGetStrValue(pAtCmdReq->pParamList, 2, (UINT8*)sg_cmd, MAX_MSG_LEN + 1, &cmdlength, (CHAR*)NULL) == AT_PARA_ERR)
                {
                    rc = atcReply(reqHandle, AT_RC_ERROR, 100, NULL);
                    break;
                }
                set_broadcast(sg_cmd);
				mwSetBroadcast_Enable(BD_ENABLE);
                rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)rspBuf);
                break; 
            }
            else if (strcasecmp(sg_type, "ADVT") == 0) {

			/*如果BLE未打开，不执行*/
			if ( mwGetBle_Enable() == 0) {
               		rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
                break;
            }
			/*如果BLE打开，但是处于休眠不执行*/			
			if(mwGetBleSleep_Enable() == 0)
			{
				 rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
				 break;
			}			

                memset(sg_cmd, 0, sizeof(sg_cmd));
                if (atGetStrValue(pAtCmdReq->pParamList, 2, (UINT8*)sg_cmd, MAX_MSG_LEN + 1, &cmdlength, (CHAR*)NULL) == AT_PARA_ERR)
                {
                    rc = atcReply(reqHandle, AT_RC_ERROR, 100, NULL);
                    break;
                }

                if (set_advt(sg_cmd, rspBuf) == 0) {
                    rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
                }
                else {
                    rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)rspBuf);
                }
                break; 
            }
            else if (strcasecmp(sg_type, "ADVPARA") == 0) {

			/*如果BLE未打开，不执行*/
			if ( mwGetBle_Enable() == 0) {
               		rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
                break;
            }
			/*如果BLE打开，但是处于休眠不执行*/			
			if(mwGetBleSleep_Enable() == 0)
			{
				 rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
				 break;
			}			

				memset(sg_cmd, 0, sizeof(sg_cmd));
				if (atGetStrValue(pAtCmdReq->pParamList, 2, (UINT8*)sg_cmd, MAX_MSG_LEN + 1, &cmdlength, (CHAR*)NULL) == AT_PARA_ERR)
				{
					rc = atcReply(reqHandle, AT_RC_ERROR, 100, NULL);
					break;
				}

				if (set_advpara(sg_cmd, rspBuf) == 0) {
					rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
					break;
				}
				else {
					rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)rspBuf);
					break;

					}
            }			
            else if (strcasecmp(sg_type, "FOTA") == 0) {
			/*如果BLE未打开，不执行*/	
			if ( mwGetBle_Enable() == 0) {
               		rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
                break;
            }
			/*如果BLE打开，但是处于休眠不执行*/			
			if(mwGetBleSleep_Enable() == 0)
			{
				 rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
				 break;
			}

                memset(sg_cmd, 0, sizeof(sg_cmd));
                if (atGetStrValue(pAtCmdReq->pParamList, 2, (UINT8*)sg_cmd, MAX_MSG_LEN + 1, &cmdlength, (CHAR*)NULL) == AT_PARA_ERR)
                {
                    rc = atcReply(reqHandle, AT_RC_ERROR, 100, NULL);
                    break;
                }
                if (atoi(sg_cmd) == 1) {
                    bfota_start();
                }
                else {
                    bfota_stop();
                }
                
                rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)NULL);

                break;
            }

        }
        else if (strcasecmp(sg_cmd, "send") == 0) {

			/*如果BLE未打开，不执行*/
			if ( mwGetBle_Enable() == 0) {
               		rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
                break;
            }
					
			/*如果BLE打开，但是处于休眠不执行*/			
			if(mwGetBleSleep_Enable() == 0)
			{
				 rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
				 break;
			}

            if (ble_send_msg(sg_type, rspBuf) == 0) {
                rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
                break;
            }
            else {
                rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)rspBuf);
                break;
            }
        }
        else if (strcasecmp(sg_cmd, "disconn") == 0) {
			/*如果BLE未打开，不执行*/
			if ( mwGetBle_Enable() == 0) {
               		rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
                break;
            }
			/*如果BLE打开，但是处于休眠不执行*/			
			if(mwGetBleSleep_Enable() == 0)
			{
				 rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
				 break;
			}

            set_disconn();
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)NULL);
            break;
        }
        else if (strcasecmp(sg_cmd, "bleStandby") == 0 ) {
			/*如果BLE未打开，不执行*/
			if ( mwGetBle_Enable() == 0) {
               		rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
                break;
            }
						
			if(mwNvmConfig.broadcast_enable == 0)//广播未开启，该指令无效
				{
                rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
					 break;
				}
			
//			if(mwGetBleSleep_Enable() == 0)//已经是休眠了，再执行休眠，回复OK
//				{
//					rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)"Already sleep");
//					 break;
//				}

            set_disconn(); //休眠时，先断开BLE连接
//            SetConnectedStatus(0);
            ble_standby();
//			wakeup_urc = true;
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)NULL);
			atcURC(AT_CHAN_DEFAULT, (char*)"\r\nBLE SLEEP\r\n");
			mwSetBleSleep_Enable(0);//Ble已休眠，保存NV //cjh add 0714
			mwSetBroadcast_Enable(1);//BLE休眠，广播是保持开启的		
			g_ble_enable = 0;
            break;
        }
        else if (strcasecmp(sg_cmd, "bleResume") == 0) {
			
			/*如果BLE未打开，不执行*/
			if ( mwGetBle_Enable() == 0) {
					rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
						 break;
            }
			
//			if(mwGetBleSleep_Enable() == 1)
//				{
//					rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)NULL);
//					 break;
//				}				
            ble_resume();
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)NULL);

            break;
        }
        else if (strcasecmp(sg_cmd, "Reset") == 0) {
            ble_reset_ctl(1);
			ble_wakeup_ctl(0);
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)NULL);
            break;
        }		
        else if (strcasecmp(sg_cmd, "bleReset") == 0) {
			/*如果BLE未打开，不执行*/
			if ( mwGetBle_Enable() == 0) {
               		rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
                break;
            }
									
			/*如果BLE打开，但是处于休眠不执行*/			
			if(mwGetBleSleep_Enable() == 0)
				{
                rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
                break;
				}
			
			Broadcast_Enable(0);//RESET前把广播关闭
			blereset_flag = 1;
			blerecvmode = 0;
            set_reset();
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)NULL);
            break;
        }
		else if (strcasecmp(sg_cmd, "bleclose") == 0 ) {
			/*如果BLE未打开，不执行*/
			if ( mwGetBle_Enable() == 0) {
               		rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
                break;
            }
						
			if(mwGetBleSleep_Enable() == 0)//如果BLE休眠，允许进行CLOSE，但是CLOSE之前先唤醒BLE建立通信，才能CLOSE
				{
				ble_wakeup_ctl(1);//拉高唤醒ble
                blereset_flag = 1;
                
				}
		
			Broadcast_Enable(0);
			blerecvmode = 0;
			set_deepsleep();
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)NULL);
            break;
        }				
        break;
    }
    case AT_READ_REQ:              /* AT+BLE? */
    {

        break;
    }

    default:
    {
        rc = atcReply(reqHandle, AT_RC_ERROR, 102, NULL);
        break;
    }
    }

    return rc;
}

//add for N23

CmsRetId  BLENAMEAtCmd(const AtCmdInputContext* pAtCmdReq)
{

	CmsRetId rc = CMS_FAIL;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32 operaType = (UINT32)pAtCmdReq->operaType;
	CHAR sg_cmd[MAX_MSG_LEN] = {0};
	CHAR rspBuf[MAX_MSG_LEN] = {0};
	UINT16 cmdlength;
	ble_enable();//查、改之前打开蓝牙
	g_ble_enable = 2;
    switch (operaType)
    {
    	case AT_TEST_REQ:
    	{ 
        break;
    	}
	    case AT_READ_REQ:             
    	{
		N23_BLENAME(rspBuf);
		set_deepsleep();//查完后关闭蓝牙
		rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)rspBuf);
		
        break;
    	}
	    case AT_SET_REQ:             
    	{
		if (atGetStrValue(pAtCmdReq->pParamList, 0, (UINT8*)sg_cmd, MAX_MSG_LEN + 1, &cmdlength, (CHAR*)NULL) == AT_PARA_ERR)
		{
			rc = atcReply(reqHandle, AT_RC_ERROR, 100, NULL);
			break;
		}
		if (set_name(sg_cmd, rspBuf) == 0) {
			rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
			break;
		}
		else {
			set_deepsleep();//改完后关闭蓝牙
			rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)rspBuf);
			break;
		}

        break;
    	}
   		 default:
    	{
        rc = atcReply(reqHandle, AT_RC_ERROR, 102, NULL);
        break;
    	}		
	}
	
}
CmsRetId  BLEOPENAtCmd(const AtCmdInputContext* pAtCmdReq)
{

	CmsRetId rc = CMS_FAIL;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32 operaType = (UINT32)pAtCmdReq->operaType;
	INT32  num;
	
    switch (operaType)
    {
    	case AT_EXEC_REQ:
    	{
 			//执行命令时以透传方式打开
			ble_open(1); 
			
			g_ble_enable = 2;//N23开关标志
			rc = atcReply(reqHandle, AT_RC_OK, 0, NULL);	

        break;
    	}
	    case AT_READ_REQ:             
    	{

        break;
    	}
	    case AT_SET_REQ:             
    	{
			//void ble_open(void)
			blerecvmode = 0;//N23 默认是ASCII
			
			if(atGetNumValue(pAtCmdReq->pParamList, 0, &num,0, 1, 0) != AT_PARA_ERR)
			{
            	if(num == 0)
				{
					//非透传打开
					ble_open(0);
					
				}
				else if(num == 1)
				{
					//透传打开
					ble_open(1);
				}
			g_ble_enable = 2;//N23开关标志
			rc = atcReply(reqHandle, AT_RC_OK, 0, NULL);	
			}

        break;
    	}
    default:
    {
        rc = atcReply(reqHandle, AT_RC_ERROR, 102, NULL);
        break;
    }		
	}

}


CmsRetId  BLERECVMODEAtCmd(const AtCmdInputContext* pAtCmdReq)
{

	CmsRetId rc = CMS_FAIL;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32 operaType = (UINT32)pAtCmdReq->operaType;
	INT32  num;
	CHAR rspBuf[MAX_MSG_LEN] = {0};
	
    switch (operaType)
    {
    	case AT_TEST_REQ:
    	{
    		sprintf((char*)rspBuf, "+BLERECVMODE: (0-1)\r\n");	 
		 	rc = atcReply(reqHandle, AT_RC_OK, 0, (CHAR *)rspBuf);
        break;
    	}
	    case AT_READ_REQ:             
    	{
    		sprintf((char*)rspBuf, "+BLERECVMODE: %d\r\n",blerecvmode);	 
		 	rc = atcReply(reqHandle, AT_RC_OK, 0, (CHAR *)rspBuf);

        break;
    	}
	    case AT_SET_REQ:             
    	{
			if(atGetNumValue(pAtCmdReq->pParamList, 0, &num,0, 1, 0) != AT_PARA_ERR)
			{
            	if(num == 0)
				{
					//ASCII
					blerecvmode = 0;
					
				}
				else if(num == 1)
				{
					//HEX
					blerecvmode = 1;
				}

			rc = atcReply(reqHandle, AT_RC_OK, 0, NULL);	
			}

        break;
    	}
    default:
    {
        rc = atcReply(reqHandle, AT_RC_ERROR, 102, NULL);
        break;
    }		
	}

}

CmsRetId  BLESTATUSAtCmd(const AtCmdInputContext* pAtCmdReq)
{

	CmsRetId rc = CMS_FAIL;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32 operaType = (UINT32)pAtCmdReq->operaType;
	CHAR rspBuf[MAX_MSG_LEN] = {0};
    switch (operaType)
    {
	    case AT_READ_REQ:             
    	{
    	BLESTATUS(rspBuf);
		rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)rspBuf);

        break;
    	}
    default:
    {
        rc = atcReply(reqHandle, AT_RC_ERROR, 102, NULL);
        break;
    }		
	}

}

#define BLE_MAX_DATA_LENGTH  100

typedef struct _BleDataInput{
	UINT32 	BleReqHandle;
	UINT16	dataOffset;
	INT32  	dataLen;
	UINT8	data[BLE_MAX_DATA_LENGTH];
} BleData;

static BleData *BleDataInput = PNULL;

void BleSendCancel(void)
{
    if(BleDataInput != PNULL)
    {
        OsaFreeMemory(&BleDataInput);
        BleDataInput = PNULL;
    }
}

CmsRetId  BLESENDAtCmd(const AtCmdInputContext* pAtCmdReq)
{

	CmsRetId rc = CMS_FAIL;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32 operaType = (UINT32)pAtCmdReq->operaType;
	INT32  len;
	CHAR send_date[MAX_MSG_LEN] = {0};
	CHAR rspBuf[MAX_MSG_LEN] = {0};
	UINT16 datelength;
	
    switch (operaType)
    {
	    case AT_SET_REQ:             
    	{
			if(atGetNumValue(pAtCmdReq->pParamList, 0, &len,1, 100, 1) == AT_PARA_OK)
			{
				if(len > 0 && pAtCmdReq->paramRealNum == 1)
				{
					if (BleDataInput == PNULL)
		            {
		                BleDataInput = (BleData *)OsaAllocZeroMemory(sizeof(BleData));
		                if(BleDataInput == NULL)
		                {
			                rc = atcReply(reqHandle, AT_RC_ERROR, 102, NULL);				
			                break;
		                }
		            }
		            else
		            {
		                memset(BleDataInput, 0, sizeof(BleData));
		            }
					
					BleDataInput->BleReqHandle = reqHandle;
					BleDataInput->dataLen = len;
					rc = atcChangeChannelState(pAtCmdReq->chanId, ATC_BLE_SEND_DATA_STATE);

		            if (rc == CMS_RET_SUCC)
		            {
		                rc = atcReply(reqHandle, AT_RC_RAW_INFO_CONTINUE, 0, "\r\n> ");
		            }
		            else
		            {
		                atcChangeChannelState(pAtCmdReq->chanId, ATC_ONLINE_CMD_STATE);
		            }
				}
				else
				{
					if (atGetStrValue(pAtCmdReq->pParamList, 1, (UINT8*)send_date, MAX_MSG_LEN + 1, &datelength, (CHAR*)NULL) != AT_PARA_ERR)
					{						
						if(len != strlen(send_date))
						{ 
							if(len == strlen(send_date)/2)
							{	
//								ble_send((UINT8*)send_date,len);							
//								rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);	
								
		           				 if (ble_send_msg(send_date, rspBuf) == 0) {
								 	
		                			rc = atcReply(reqHandle, AT_RC_ERROR, 101, NULL);
		                			break;
		            				}
									rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
		               				break;
					
							}
							else
							{
								rc = atcReply(reqHandle, AT_RC_ERROR, 102, NULL);
								break;							
							}
						}
						else
						{
							ble_send((UINT8*)send_date,len);
							rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
						}
		
					}
				}		
			}

        	break;
    	}
	    default:
	    {
	        rc = atcReply(reqHandle, AT_RC_ERROR, 102, NULL);
	        break;
	    }		
	}
	return rc;
}

CmsRetId  BLECLOSEAtCmd(const AtCmdInputContext* pAtCmdReq)
{

	CmsRetId rc = CMS_FAIL;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32 operaType = (UINT32)pAtCmdReq->operaType;
	
    switch (operaType)
    {
    	case AT_EXEC_REQ:
    	{
    	set_deepsleep();
		rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL );		
        break;
    	}
    default:
    {
        rc = atcReply(reqHandle, AT_RC_ERROR, 102, NULL);
        break;
    }		
	}

}

CmsRetId BleInputData(UINT8 chanId, UINT8 *pInput, UINT16 length)
{
    CmsRetId cmsRet = CMS_RET_SUCC;
	bool valid = false;

	//check input 
    OsaCheck(pInput != PNULL && length > 0, pInput, length, 0);

    // check the channId
    OsaCheck(AT_GET_HANDLER_CHAN_ID(BleDataInput->BleReqHandle) == chanId, BleDataInput->BleReqHandle, chanId, 0);

    //check the input length    
    if((length > BLE_MAX_DATA_LENGTH*2+4) ||(length > BleDataInput->dataLen*2+4))//"200" or 200\r\n or "200"\r\n
    {
    	atcChangeChannelState(chanId, ATC_ONLINE_CMD_STATE);
        cmsRet = atcReply(BleDataInput->BleReqHandle, AT_RC_ERROR, 102, NULL);
		BleSendCancel();
        return cmsRet;
    }

	//copy the data into buffer,
	if((pInput[0] == '"') && (pInput[length-1] == '"'))//"data"
	{
		 memcpy(BleDataInput->data+BleDataInput->dataOffset,pInput+1,length-2);
		 BleDataInput->dataOffset += length-2;
	}
	else if((pInput[length-1] == '\n') && (pInput[length-2] == '\r'))
	{
		if((pInput[0] == '"') && (pInput[length-3] == '"'))//"data"\r\n
		{
			memcpy(BleDataInput->data+BleDataInput->dataOffset,pInput+1,length-4);
			BleDataInput->dataOffset += length-4;
		}
		else//data\r\n
		{
			memcpy(BleDataInput->data+BleDataInput->dataOffset,pInput,length-2);
			BleDataInput->dataOffset += length-2;
		}
		valid = true;
	}
	else//data 
	{
	    memcpy(BleDataInput->data+BleDataInput->dataOffset,pInput,length);
		BleDataInput->dataOffset += length;
	}

   	if(BleDataInput->dataLen < BleDataInput->dataOffset)
	{
		atcChangeChannelState(chanId, ATC_ONLINE_CMD_STATE);
        cmsRet = atcReply(BleDataInput->BleReqHandle, AT_RC_ERROR, 102, NULL);
		BleSendCancel();
		return cmsRet;
	}
	
    //check end
	if(valid || BleDataInput->dataLen == BleDataInput->dataOffset)
	{
		ble_send(BleDataInput->data,BleDataInput->dataLen);
        atcChangeChannelState(chanId, ATC_ONLINE_CMD_STATE);

		cmsRet = atcReply(BleDataInput->BleReqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);

        BleSendCancel();
	}

    return cmsRet;
}



#endif
