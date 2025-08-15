
#ifdef BLE_TLINK_ENABLE

#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"

#include "timer_ec616s.h"
#include "bsp.h"
#include "at_api.h"
#include "atc_reply.h"
#include "at_ble_mgbsp.h"
#include "at_ble_mgapp.h"
#include "at_ble_fota.h"
#include "mw_config.h"

extern MidWareNvmConfig    mwNvmConfig;

char GetConnectedStatus(UART_BLE_INFO* pres)
{	

	if(pres->payload.trx.data[0] == 0x01)		
      	return 0;  //??????
	else if(pres->payload.trx.data[0] == 0x08)
	  	return 1;	 //??????
}


int conn_val = 0;
char SetConnectedStatus(unsigned char val)
{
	if(val == 0){
		conn_val = 0;
    	return 0;
	}
	else{
		conn_val = 1;
		return 1;
	}
}

char GetConnectedStatus_1()
{
	if(conn_val == 0)
		return 0;
	else
		return 1;
}

void dis_hex(char *msg,unsigned char* pbuf, int len)
{
    char* pHbuf;

    atUartPrint("--%s\n", msg);

    pHbuf = malloc(len * 2 + 6);
    if (pHbuf == NULL) {
        return;
    }
    memset(pHbuf, 0, len * 2 + 6);

    cmsHexToHexStr(pHbuf, len * 2 + 1, pbuf, len);
    atUartPrint("\n%s\n", pHbuf);

    free(pHbuf);

#if 0
    int i,ilen;

    atUartPrint("--%s\n", msg);
    ilen = len;
    if (len > 10) {
        ilen = 9;
    }
    for (i = 0; i < ilen; i++) {
        atUartPrint("%02x ", pbuf[i]);
        if (i % 16 == 15) atUartPrint("\n");
    }
    atUartPrint("\r\n");
#endif
}
void respone_software_version(void)
{
    unsigned char compTime[9] = { 0 };
    char rspBuf[64] = { 0 };
    PBLE_FOTA_TYPE_REQ ptr;
    int plen;
    uint16_t crc;

    memcpy(compTime, (char*)getNewBuildInfo(), 9);

    sprintf((char*)(rspBuf + sizeof(BLE_FOTA_TYPE_REQ)), "%s.1.39.%sT%sS%c%c%c%c_%s", MODLE_TYPE, BOARD_PATCH, VERSION_INFO_NEW, compTime[4], compTime[5], compTime[6], compTime[7], VERSION_DEV_TYPE);
    ptr = (PBLE_FOTA_TYPE_REQ)rspBuf;
    ptr->tag = htons(BLE_FOTA_TAG_TYPE_REQ);
    ptr->type = 0x00;
    ptr->data_size = htons(strlen(rspBuf + sizeof(BLE_FOTA_TYPE_REQ)));
    plen = sizeof(BLE_FOTA_TYPE_REQ) + strlen(rspBuf + sizeof(BLE_FOTA_TYPE_REQ));
    crc = blecrc((unsigned char *)rspBuf, plen);
    memcpy(rspBuf + plen,&crc, 2);
    plen += 2;

    //if (plen <= 20) {
        ble_send((unsigned char *)rspBuf, plen);
    //}
    //else {
     //   ble_send((unsigned char*)rspBuf, 20);
     //   ble_send ((unsigned char*)rspBuf + 20, plen - 20);
    //}
}
extern UINT16 blerecvmode; 
extern UINT8 g_ble_enable;

void disp_recv_msg(unsigned char * msg, int msglen)
{
    char *recvhex;
    PBLE_FOTA_TYPE_REQ ptype;
    char recv_ascii_str[255]={0};
    //dis_hex("disp_recv_msg",msg, msglen);

    if ((get_fota_step() == FOTA_STEP_CMD) || (get_fota() == 0)) {
        ptype = (PBLE_FOTA_TYPE_REQ)msg;
        //atUartPrint("%d/%s ...\n", __LINE__, __FUNCTION__);
        if (ntohs(ptype->tag) == BLE_FOTA_TAG_TYPE_REQ) {
            if (ptype->type == 0x0000) {
                respone_software_version();
                return;
            }
        }
    }

    if (get_fota() == 1) {
        //atUartPrint("%d/%s ...\n", __LINE__, __FUNCTION__);
        bfota_recv_handle(msg, msglen);
    }
    else {

        //atUartPrint("%d/%s ...\n", __LINE__, __FUNCTION__);
        recvhex = malloc(msglen * 2 + 16);
        if (recvhex == NULL) {
            return;
        }
        memset(recvhex, 0, msglen * 2 + 16);
		if(g_ble_enable == 2)//N23
		{
		
			if(blerecvmode == 1){
		
        	cmsHexToHexStr(recvhex, msglen * 2 + 2, msg, msglen);
			memcpy(recv_ascii_str,recvhex,strlen(recvhex));
			sprintf((char*)recvhex,"+BLERECV: %d,%s",msglen,recv_ascii_str);
			atcURC(AT_CHAN_DEFAULT, (char*)recvhex);
				}
			//ASCII  N23 默认ASCII
			else if(blerecvmode == 0){
			cmsHexToHexStr(recvhex , msglen * 2 + 2, msg, msglen);		 
			ascii_hex_to_str(recvhex ,msglen * 2 + 2,recv_ascii_str);
			sprintf((char*)recvhex,"+BLERECV: %d,%s",msglen,recv_ascii_str);
			atcURC(AT_CHAN_DEFAULT, (char*)recvhex);
			}

	
		}
		else{
		//HEX  160ET
		if(blerecvmode == 0){
        strcpy(recvhex, "+BLERECV: ");
        cmsHexToHexStr(recvhex + 10, msglen * 2 + 2, msg, msglen);
        strcat(recvhex, "\n");
		atcURC(AT_CHAN_DEFAULT, (char*)recvhex);
			}
		//ASCII  
		else if(blerecvmode == 1){
		strcpy(recvhex, "+BLERECV: ");
        cmsHexToHexStr(recvhex+10, msglen * 2 + 2, msg, msglen);        
		ascii_hex_to_str(recvhex + 10,msglen * 2 + 2,recv_ascii_str);
		sprintf((char*)recvhex + 10,recv_ascii_str);
		atcURC(AT_CHAN_DEFAULT, (char*)recvhex);	
		}
			}
		if(mwGetBleSleep_Enable() == 0)//如果BLE是休眠，则休眠保持模式下，收到BLE数据，NB把BLE唤醒。
			ble_resume();
    }
}

UART_BLE_INFO ble_send_buf;
int ble_send(unsigned char* sendmsg, int len)
{
    //atUartPrint("%d/%s ..Len:%d.\n", __LINE__, __FUNCTION__,len);
    if (len > MAX_BLE_DATA_TRX_LEN) {
        return 0;
    }
    ble_send_buf.head.tag = UART_BLE_INFO_TAG;
    ble_send_buf.head.addr = UART_BLE_INFO_ADDR;
    ble_send_buf.head.cmd = htons(UART_BLE_DATA_CMD_TRX);
    ble_send_buf.head.len = htons(len);
    memcpy(ble_send_buf.payload.trx.data, sendmsg, len);

    send_bleuart(&ble_send_buf, len + sizeof(UART_BLE_INFO_HEAD));

    return 1;
}

int ble_send_msg(char* sendmsg, char* respmsg)
{
    int len, rtn;
    unsigned char msgbuf[MAX_MSG_LEN];

    if (mwGetBle_Enable()== 0) {
        return 0;
    }

    len = strlen(sendmsg);
    if (len > MAX_MSG_LEN) {
        return 0;
    }
//    if (GetConnectedStatus_1() == 0) {
//        return 0;
//    }

	if(ble_status() == 0){
		return 0;
	}
    rtn = cmsHexStrToHex(msgbuf, MAX_MSG_LEN, sendmsg, len);
    if (rtn < 1) {
        return 0;
    }
	ble_resume();//发之确保BLE是真正唤醒的
    len = ble_send(msgbuf, rtn);

    sprintf(respmsg, "+BLESEND: %d\n", rtn);

    return 1;
}

void init_ble_app(void)
{
    bfota_init();
}

void init_bsp_load(void)
{
//    if (bsp_enable == 1) {
//        return;
//    }
    ble_task_init();
//    bsp_enable = 1;
//	ble_sleepmode_info();
}

UINT8 g_ble_enable = 0;
void ble_enable(void)
{
	    if (mwGetBle_Enable() == 1) {
			//atUartPrint("\r\nmwGetBle_Enable()=%d\r\n",mwGetBle_Enable());
        return;
    }
		g_ble_enable = 1;
		ble_resume();
		osDelay(100);
		Broadcast_Enable(1);
		mwSetBroadcast_Enable(1);
		mwSetBle_Enable(1);
		mwSetBleSleep_Enable(1);
		//atcURC(AT_CHAN_DEFAULT, (char*)"Init BLE OK\r\n");	
		
}

void ble_open(int n)//N23
{
//	    if (mwGetBle_Enable() == 1) {
//			//atUartPrint("\r\nmwGetBle_Enable()=%d\r\n",mwGetBle_Enable());
//        return;
//    }
		if(n == 0)
		{
			//非透传打开
		}
		else if(n == 1)
		{
		ble_resume();
		osDelay(100);
		Broadcast_Enable(1);
		mwSetBroadcast_Enable(1);
		mwSetBle_Enable(1);
		mwSetBleSleep_Enable(1);			
		g_ble_enable = 2;
		}
}


int get_bsp_load(void)
{
    return mwGetBle_Enable();
}

#endif
