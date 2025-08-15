
#ifdef BLE_TLINK_ENABLE

#include <stdio.h>
#include <string.h>

#include "bsp.h"
#include "timer_ec616s.h"
#include "at_api.h"
#include "atc_reply.h"
#include "at_ble_mgbsp.h"
#include "at_ble_mgapp.h"
#include "at_ble_fota.h"
#include "mw_config.h"

#if BLE_CFG_SAVE_TO_NV10
#include "nvram.h"
#endif

#define BLE_INIT_TASK_STACK_SIZE  2048
static StaticTask_t             bleinitTask;
static UINT8                    bleTaskStack[BLE_INIT_TASK_STACK_SIZE];
osThreadId_t bleUart2TaskHandle = NULL;

#define RTE_UART_RX_IO_MODE     RTE_UART2_RX_IO_MODE
extern ARM_DRIVER_USART Driver_USART2;

static ARM_DRIVER_USART* USARTdrv;// = &Driver_USART2;

static BLE_INFO ble_info;

extern MidWareNvmConfig    mwNvmConfig;//cjh add 0707

extern UINT8 g_ble_enable;

extern UINT8 blereset_flag;

extern UINT16 blerecvmode;

/*
    标识ble是否已经在休眠，默认在休眠
*/
int mBleStandby = 1;
int get_ble_standyby(void)
{
    return mBleStandby;

}

int hexcharToInt(char c)
{
	if (c >= '0' && c <= '9') return (c - '0');
	if (c >= 'A' && c <= 'F') return (c - 'A' + 10);
	if (c >= 'a' && c <= 'f') return (c - 'a' + 10);
	return 0;
}
void ascii_hex_to_str(unsigned char *ascii_hex, int len, char *output) 
{
	int i = 0,j=0;
	for (i = 0,j = 0; i < len -1 ; i+=2,j++) {
		sprintf((char*)(output + j),"%c",(hexcharToInt(ascii_hex[i]) << 4 | hexcharToInt(ascii_hex[i+1])));
	}
}

int get_cmd(char* type, char* res_buf)
{	
	
    UART_BLE_INFO biReq,biRes;
    int ret;


    memset(&biReq, 0, sizeof(biReq));
    memset(&biRes, 0, sizeof(biRes));
    if (strcasecmp(type, "mac") == 0) {
        biReq.head.tag = UART_BLE_INFO_TAG;
        biReq.head.addr = UART_BLE_INFO_ADDR;
        biReq.head.cmd = htons(GET_UART_BLE_INFO_CMD_MAC);
        biReq.head.len = 0;

        ret = call_bleuart(&biReq, sizeof(UART_BLE_INFO_HEAD), &biRes, GET_UART_BLE_INFO_CMD_MAC);

		if(ntohs(biRes.head.cmd) != 0x0004)//重发一次，保证稳定性
			ret = call_bleuart(&biReq, sizeof(UART_BLE_INFO_HEAD), &biRes,GET_UART_BLE_INFO_CMD_MAC);		

        if (ret > 0) {
            sprintf(res_buf, "+MAC: %02X%02X%02X%02X%02X%02X\r",
                biRes.payload.mac.mac[5], biRes.payload.mac.mac[4], biRes.payload.mac.mac[3],
                biRes.payload.mac.mac[2], biRes.payload.mac.mac[1], biRes.payload.mac.mac[0]
            );
        }
        else {
            sprintf(res_buf, "+MAC: 000000000000\r");
        }
        return 1;
    }
    else if (strcasecmp(type, "txpwr") == 0) {
		
        biReq.head.tag = UART_BLE_INFO_TAG;
        biReq.head.addr = UART_BLE_INFO_ADDR;
        biReq.head.cmd = htons(GET_UART_BLE_INFO_CMD_TXPWR);
        biReq.head.len = htons(0);
        ret = call_bleuart(&biReq, sizeof(UART_BLE_INFO_HEAD), &biRes,GET_UART_BLE_INFO_CMD_TXPWR);
		
		if(ntohs(biRes.head.cmd) != 0x000A)//重发一次，保证稳定性
			ret = call_bleuart(&biReq, sizeof(UART_BLE_INFO_HEAD), &biRes,GET_UART_BLE_INFO_CMD_TXPWR);
		
		if(ret > 0){
			char hex_str[2];
//			sprintf(hex_str,"%02x",biRes.payload.trx.data[0]);
//			 int dec_txpwr = strtol(hex_str, NULL, 16);
        	sprintf(res_buf, "+TXPWR: %d\r", biRes.payload.trx.data[0]);
			}
		return 1;
    }
    else if (strcasecmp(type, "name") == 0) {
		biReq.head.tag = UART_BLE_INFO_TAG;
		biReq.head.addr = UART_BLE_INFO_ADDR;
		biReq.head.cmd = htons(GET_UART_BLE_INFO_CMD_NAME);
		biReq.head.len = htons(0);

		ret = call_bleuart(&biReq, sizeof(UART_BLE_INFO_HEAD), &biRes,GET_UART_BLE_INFO_CMD_NAME);
		
		if(ntohs(biRes.head.cmd) != 0x000A)//重发一次，保证稳定性
			ret = call_bleuart(&biReq, sizeof(UART_BLE_INFO_HEAD), &biRes,GET_UART_BLE_INFO_CMD_TXPWR);

		UINT32 hex_str_len = ntohs(biRes.head.len);
		char hex_str[255]={0};
		char name_ascii_str[255]={0};//name的ASCII码字符串
		cmsHexToHexStr(hex_str, hex_str_len*2, biRes.payload.trx.data, hex_str_len);
		ascii_hex_to_str(hex_str,hex_str_len*2,name_ascii_str);		
        sprintf(res_buf, "+NAME: %s\r", name_ascii_str);
        return 1;
    }
	
	//查询BLE版本号
		else if (strcasecmp(type, "version") == 0) {
			biReq.head.tag = UART_BLE_INFO_TAG;
			biReq.head.addr = UART_BLE_INFO_ADDR;
			biReq.head.cmd = htons(SET_UART_BLE_INFO_CMD_VER);
			biReq.head.len = htons(0);
	
			ret = call_bleuart(&biReq, sizeof(UART_BLE_INFO_HEAD), &biRes,SET_UART_BLE_INFO_CMD_VER);
	
			UINT32 hex_str_len = ntohs(biRes.head.len);
			char hex_str[255]={0};
			char name_ascii_str[255]={0};//name的ASCII码字符串
			cmsHexToHexStr(hex_str, hex_str_len*2, biRes.payload.trx.data, hex_str_len);
			ascii_hex_to_str(hex_str,hex_str_len*2,name_ascii_str); 	
			sprintf(res_buf, "+VERSION: SLM160ET_BLE_%s\r", name_ascii_str);
			return 1;
		}

    else if (strcasecmp(type, "conn") == 0) {
		biReq.head.tag = UART_BLE_INFO_TAG;
		biReq.head.addr = UART_BLE_INFO_ADDR;
		biReq.head.cmd = htons(GET_UART_BLE_INFO_CMD_STATUS);
		biReq.head.len = htons(0);
		ret = call_bleuart(&biReq, sizeof(UART_BLE_INFO_HEAD), &biRes,GET_UART_BLE_INFO_CMD_STATUS);
		
		if(ntohs(biRes.head.cmd) != 0x000D)//重发一次，保证稳定性
			ret = call_bleuart(&biReq, sizeof(UART_BLE_INFO_HEAD), &biRes,GET_UART_BLE_INFO_CMD_STATUS);

		if (ret > 0) {
        sprintf(res_buf, "+BLECONN: %d\r", GetConnectedStatus(&biRes));
			}
        return 1;

    }

    else if (strcasecmp(type, "status") == 0) {
	  if(mwGetBleSleep_Enable() == 1)//BLE唤醒状态
	  {
		biReq.head.tag = UART_BLE_INFO_TAG;
		biReq.head.addr = UART_BLE_INFO_ADDR;
		biReq.head.cmd = htons(GET_UART_BLE_INFO_CMD_STATUS);
		biReq.head.len = htons(0);
		ret = call_bleuart(&biReq, sizeof(UART_BLE_INFO_HEAD), &biRes,GET_UART_BLE_INFO_CMD_STATUS);
		
		if(ntohs(biRes.head.cmd) != 0x000D)//重发一次，保证稳定性
			ret = call_bleuart(&biReq, sizeof(UART_BLE_INFO_HEAD), &biRes,GET_UART_BLE_INFO_CMD_STATUS);
		
        sprintf(res_buf, "+BLESTATUS: %d\r", GetConnectedStatus(&biRes));//BLE唤醒未连接，唤醒已连接
        
	  }
	  else if(mwGetBleSleep_Enable() == 0)//BLE休眠状态
		{
		if(mwGetBle_Enable() == 1)
			sprintf(res_buf, "+BLESTATUS: 2\r");//BLE休眠
		else if(mwGetBle_Enable() == 0)
			sprintf(res_buf, "+BLESTATUS: 3\r");//BLE关闭
		}
	  return 1;

    }

	
    else if (strcasecmp(type, "advd") == 0) {
		biReq.head.tag = UART_BLE_INFO_TAG;
		biReq.head.addr = UART_BLE_INFO_ADDR;
		biReq.head.cmd = htons(GET_UART_BLE_INFO_CMD_ADVD);
		biReq.head.len = htons(0);
		ret = call_bleuart(&biReq, sizeof(UART_BLE_INFO_HEAD), &biRes,GET_UART_BLE_INFO_CMD_ADVD);
		
		if(ntohs(biRes.head.cmd) != 0x000C)//重发一次，保证稳定性
			ret = call_bleuart(&biReq, sizeof(UART_BLE_INFO_HEAD), &biRes,GET_UART_BLE_INFO_CMD_ADVD);	
		char hbuf[64];
		memset(hbuf, 0, sizeof(hbuf));
		UINT32 hex_str_len = ntohs(biRes.head.len);
//		if(ret > 0)
//		{
            cmsHexToHexStr(hbuf, hex_str_len*2, biRes.payload.trx.data, hex_str_len);//cjh add 0707
            sprintf(res_buf, "+ADVD: %s\r",hbuf);
//        }
//		else
//			sprintf(res_buf, "+ADVD:\r");
        
        return 1;
    }
    else if (strcasecmp(type, "Broadcast") == 0) {
		biReq.head.tag = UART_BLE_INFO_TAG;
		biReq.head.addr = UART_BLE_INFO_ADDR;
		biReq.head.cmd = htons(GET_UART_BLE_INFO_CMD_BDENABLE);
		biReq.head.len = htons(0);		
		ret = call_bleuart(&biReq, sizeof(UART_BLE_INFO_HEAD), &biRes,GET_UART_BLE_INFO_CMD_BDENABLE); 
		
		if(ntohs(biRes.head.cmd) != 0x0006)//重发一次，保证稳定性
			ret = call_bleuart(&biReq, sizeof(UART_BLE_INFO_HEAD), &biRes,GET_UART_BLE_INFO_CMD_BDENABLE);	
		
		//atUartPrint("\r\nbiRes.payload.trx.data[0]=%02x\r\n",biRes.payload.trx.data[0]);
		if(ret > 0)
			if(biRes.payload.trx.data[0]==0x01)
        		sprintf(res_buf, "+BLEBROADCAST: 1");
			else if(biReq.payload.trx.data[0]==0x00)
				sprintf(res_buf, "+BLEBROADCAST: 0");
        return 1;
    }
    else if (strcasecmp(type, "advt") == 0) {//广播时间间隔
		biReq.head.tag = UART_BLE_INFO_TAG;
		biReq.head.addr = UART_BLE_INFO_ADDR;
		biReq.head.cmd = htons(GET_UART_BLE_INFO_CMD_BDPARTMER);
		biReq.head.len = htons(0);
		ret = call_bleuart(&biReq, sizeof(UART_BLE_INFO_HEAD), &biRes,GET_UART_BLE_INFO_CMD_BDPARTMER);
		
		if(ntohs(biRes.head.cmd) != 0x0008)//重发一次，保证稳定性
			ret = call_bleuart(&biReq, sizeof(UART_BLE_INFO_HEAD), &biRes,GET_UART_BLE_INFO_CMD_BDPARTMER);	
		
		//atUartPrint("\r\nbiRes.payload.trx.data[0]=%02x\r\nbiRes.payload.trx.data[1]=%02x\r\nbiRes.payload.trx.data[2]=%02x",biRes.payload.trx.data[0],
		//biRes.payload.trx.data[1],biRes.payload.trx.data[2]);
		if (ret > 0) {
			if(biRes.payload.trx.data[0] == 0x11)
				ble_info.advt = 100;//100ms
			else if(biRes.payload.trx.data[0] == 0x17)
				ble_info.advt = 300;//300ms
			else if(biRes.payload.trx.data[0] == 0x1D)
				ble_info.advt = 500;//500ms
			else if(biRes.payload.trx.data[0] == 0x21)
				ble_info.advt = 800;//800ms
			else if(biRes.payload.trx.data[0] == 0x23)
				ble_info.advt = 1000;//1000ms
			else if(biRes.payload.trx.data[0] == 0x25)
				ble_info.advt = 1500;//1500ms
			else if(biRes.payload.trx.data[0] == 0x26)
				ble_info.advt = 1800;//1800ms
			else if(biRes.payload.trx.data[0] == 0x27)
				ble_info.advt = 2000;//2000ms
			else if(biRes.payload.trx.data[0] == 0x28)
				ble_info.advt = 2500;//2500ms
			else if(biRes.payload.trx.data[0] == 0x29)
				ble_info.advt = 3000;//3000ms
            sprintf(res_buf, "+ADVT: %d\r", ble_info.advt);
        }
        return 1;
    }	

    else if (strcasecmp(type, "advpara") == 0) {//广播各项参数
		biReq.head.tag = UART_BLE_INFO_TAG;
		biReq.head.addr = UART_BLE_INFO_ADDR;
		biReq.head.cmd = htons(GET_UART_BLE_INFO_CMD_BDPARTMER);
		biReq.head.len = htons(0);
		ret = call_bleuart(&biReq, sizeof(UART_BLE_INFO_HEAD), &biRes,GET_UART_BLE_INFO_CMD_BDPARTMER);

		if(ntohs(biRes.head.cmd) != 0x0008)//重发一次，保证稳定性
			ret = call_bleuart(&biReq, sizeof(UART_BLE_INFO_HEAD), &biRes,GET_UART_BLE_INFO_CMD_BDPARTMER);	

		if (ret > 0) {
            sprintf(res_buf, "+ADVPARA: %02X%02X%02X%02X%02X%02X\r",
                biRes.payload.trx.data[0], biRes.payload.trx.data[1], biRes.payload.trx.data[2],
                biRes.payload.trx.data[3], biRes.payload.trx.data[4], biRes.payload.trx.data[5]
            );
        }
        return 1;
    }

    else if (strcasecmp(type, "FOTA") == 0) {
        sprintf(res_buf, "+FOTA: %d\r", get_fota());
        return 1;
    }
    else if (strcasecmp(type, "ENABLE") == 0) {
        sprintf(res_buf, "+ENABLE: %d\r", get_bsp_load());
        return 1;
    }
	
     else if (strcasecmp(type, "sleepmode") == 0) {
        sprintf(res_buf, "+SLEEPMODE: %d\r", mwGetBleSleepmode());
        return 1;
    }   
	      else if (strcasecmp(type, "wakeupmode") == 0) {
        sprintf(res_buf, "+WAKEUPMODE: %d\r", mwGetBleWakeupmode());
        return 1;
    } 
    return 0;
}

int set_advt(char* itval, char* res_buf)
{
    UART_BLE_INFO biReq,biRes;
    int ret;
    int16_t itval_time;
	char hex_str[2];
    itval_time = atoi(itval);
	 
    if ((itval_time < 20) || (itval_time > 3000)) { //广播间隔范围为：20—3000ms
        return 0;
    }
	memset(&biReq, 0, sizeof(biReq));
    memset(&biRes, 0, sizeof(biRes));	
	biReq.head.tag = UART_BLE_INFO_TAG;
	biReq.head.addr = UART_BLE_INFO_ADDR;
	biReq.head.cmd = htons(SET_UART_BLE_INFO_CMD_BDPARTMER);
	biReq.head.len = htons(6);//长度

	if(itval_time >= 20 && itval_time <= 100)
		itval_time = 100;
	else if(itval_time > 100 && itval_time <=300)
		itval_time = 300;
	else if(itval_time > 300 && itval_time <=500)
		itval_time = 500;
	else if(itval_time > 500 && itval_time <=800)
		itval_time = 800;
	else if(itval_time > 800 && itval_time <=1000)
		itval_time = 1000;
	else if(itval_time > 1000 && itval_time <=1500)
		itval_time = 1500;
	else if(itval_time > 1500 && itval_time <=1800)
		itval_time = 1800;	
	else if(itval_time > 1800 && itval_time <=2000)
		itval_time = 2000;	
	else if(itval_time > 2000 && itval_time <=2500)
		itval_time = 2500;
	else if(itval_time > 2500 && itval_time <=3000)
		itval_time = 3000;

	switch(itval_time)
	{
		case 100:
			biReq.payload.trx.data[0] = 0x11;//100ms //20 - 100
			ble_info.advt = 100;
			break;
		
		case 300:
			biReq.payload.trx.data[0] = 0x17;//300ms //100 - 300
			ble_info.advt = 300;
			break;
		
		case 500:
			biReq.payload.trx.data[0] = 0x1D;//500ms //300-500	
			ble_info.advt = 500;
			break;	
		
		case 800:
			biReq.payload.trx.data[0] = 0x21;//800ms  //500 - 800
			ble_info.advt = 800;
			break;	
		
		case 1000:
			biReq.payload.trx.data[0] = 0x23;//1000ms  // 800 - 1000
			ble_info.advt = 1000;
			break;

		case 1500:
			biReq.payload.trx.data[0] = 0x25;//1500ms  //1000 - 1500
			ble_info.advt = 1500;
			break;
		
		case 1800:
			biReq.payload.trx.data[0] = 0x26;//1800ms	//1500 - 1800
			ble_info.advt = 1800;
			break;	
		
		case 2000:
			biReq.payload.trx.data[0] = 0x27;//2000ms	//1800 - 2000
			ble_info.advt = 2000;
			break;		
		
		case 2500:
			biReq.payload.trx.data[0] = 0x28;//2500ms	//2000 - 2500
			ble_info.advt = 2500;
			break;	
		
		case 3000:
			biReq.payload.trx.data[0] = 0x29;//3000ms	//2500 - 30000
			ble_info.advt = 3000;
			break;
		
	}
	biReq.payload.trx.data[1]=biReq.payload.trx.data[0];
	biReq.payload.trx.data[2]=0xA0; 
	biReq.payload.trx.data[3]=0xB0;
	biReq.payload.trx.data[4]=0xC0;
	biReq.payload.trx.data[5]=0xD4;
	ret = call_bleuart(&biReq, 12, &biRes,SET_UART_BLE_INFO_CMD_BDPARTMER);

	if(ntohs(biRes.head.cmd) != 0x0007)//重发一次，保证稳定性
		ret = call_bleuart(&biReq, sizeof(UART_BLE_INFO_HEAD), &biRes,SET_UART_BLE_INFO_CMD_BDPARTMER);	

    return 1;
}

int is_hex_string(char *str) {
    int i;
    for (i = 0; str[i] != '\0'; i++) {
        if (!isxdigit(str[i])) { // 如果不是16进制数字
            return 0; // 返回0表示不全是16进制数字
        }
    }
    return 1; // 返回1表示全是16进制数字
}

int set_advpara( char* padvpara, char* res_buf)
{
    int plen;
	UART_BLE_INFO biReq,biRes;
    int ret;	
	plen = strlen(padvpara);
	if(is_hex_string(padvpara) == 0)
	{
		return 0;
	}
	if (plen > 12) 
	{
		return 0;
	}
	plen = cmsHexStrToHex(ble_info.advpara, BLE_ADVPARA_LEN, padvpara, plen);
 	if(ble_info.advpara[0] < 0x01 || ble_info.advpara[0] > 0x27)
		return 0;
 	if(ble_info.advpara[1] < 0x01 || ble_info.advpara[1] > 0x27)
		return 0;
 	if(ble_info.advpara[2] < 0xA0 || ble_info.advpara[2] > 0xA4)
		return 0;
 	if(ble_info.advpara[3] < 0xB0 || ble_info.advpara[3] > 0xB3)
		return 0;
 	if(ble_info.advpara[4] < 0xC0 || ble_info.advpara[4] > 0xC3)
		return 0;
 	if(ble_info.advpara[5] < 0xD0 || ble_info.advpara[5] > 0xD4)
		return 0;
	
	memset(&biReq, 0, sizeof(biReq));
    memset(&biRes, 0, sizeof(biRes));

	biReq.head.tag = UART_BLE_INFO_TAG;
	biReq.head.addr = UART_BLE_INFO_ADDR;
	biReq.head.cmd = htons(SET_UART_BLE_INFO_CMD_BDPARTMER);
	biReq.head.len = htons(6);
	memcpy(&biReq.payload.trx,ble_info.advpara,plen); 	
	ret = call_bleuart(&biReq,(sizeof(UART_BLE_INFO_HEAD) + plen), &biRes,SET_UART_BLE_INFO_CMD_BDPARTMER); 

	if(ntohs(biRes.head.cmd) != 0x0007)//重发一次，保证稳定性
		ret = call_bleuart(&biReq, sizeof(UART_BLE_INFO_HEAD), &biRes,SET_UART_BLE_INFO_CMD_BDPARTMER);	

	if(ret < 0)
		return 0;

    return 1;
}
int set_disconn(void)
{
	UART_BLE_INFO biReq,biRes;
	int ret;
		biReq.head.tag = UART_BLE_INFO_TAG;
		biReq.head.addr = UART_BLE_INFO_ADDR;
		biReq.head.cmd = htons(SET_UART_BLE_INFO_CMD_DISCONN);
		biReq.head.len = htons(1);
		biReq.payload.trx.data[0]=0x13;		
		ret = call_bleuart(&biReq,7, &biRes,SET_UART_BLE_INFO_CMD_DISCONN);
		
		if(ntohs(biRes.head.cmd) != 0x000E)//重发一次，保证稳定性
			ret = call_bleuart(&biReq, sizeof(UART_BLE_INFO_HEAD), &biRes,SET_UART_BLE_INFO_CMD_DISCONN); 

	if(ret < 0)
		return 0;
    return 1;
}

UINT8 BD_ENABLE = 0;//cjh add 0707
int set_broadcast(char* setv)
{
	UART_BLE_INFO biReq,biRes;
	int ret;
    if (atoi(setv) == 0) {
        ble_info.enable = 0;
		memset(&biReq, 0, sizeof(biReq));
    	memset(&biRes, 0, sizeof(biRes));
		biReq.head.tag = UART_BLE_INFO_TAG;
		biReq.head.addr = UART_BLE_INFO_ADDR;
		biReq.head.cmd = htons(SET_UART_BLE_INFO_CMD_BDENABLE);
		biReq.head.len = htons(1);
		biReq.payload.trx.data[0]=0x00;
		ret = call_bleuart(&biReq,7, &biRes,SET_UART_BLE_INFO_CMD_BDENABLE);

		if(ntohs(biRes.head.cmd) != 0x0005)//重发一次，保证稳定性
			ret = call_bleuart(&biReq, sizeof(UART_BLE_INFO_HEAD), &biRes,SET_UART_BLE_INFO_CMD_BDENABLE); 		

	BD_ENABLE = 0;
    }
    else {
        ble_info.enable = 1;
		memset(&biReq, 0, sizeof(biReq));
   		memset(&biRes, 0, sizeof(biRes));		
		biReq.head.tag = UART_BLE_INFO_TAG;
		biReq.head.addr = UART_BLE_INFO_ADDR;
		biReq.head.cmd = htons(SET_UART_BLE_INFO_CMD_BDENABLE);
		biReq.head.len = htons(1);
		biReq.payload.trx.data[0]=0x01;
		ret = call_bleuart(&biReq,7, &biRes,SET_UART_BLE_INFO_CMD_BDENABLE);

		if(ntohs(biRes.head.cmd) != 0x0005)//重发一次，保证稳定性
			ret = call_bleuart(&biReq, sizeof(UART_BLE_INFO_HEAD), &biRes,SET_UART_BLE_INFO_CMD_BDENABLE); 
		
	BD_ENABLE = 1;
    }
	if(ret < 0)
		return 0;    
    

    return 1;
}

void Broadcast_Enable(int broadcast_enable) //cjh add 0707
{	
		UART_BLE_INFO biReq,biRes;
		int ret;
		int enable = broadcast_enable;
		biReq.head.tag = UART_BLE_INFO_TAG;
		biReq.head.addr = UART_BLE_INFO_ADDR;
		biReq.head.cmd = htons(SET_UART_BLE_INFO_CMD_BDENABLE);
		biReq.head.len = htons(1);
		if(enable == 1)
		biReq.payload.trx.data[0]=0x01;
		else
			biReq.payload.trx.data[0]=0x00;

		ret = send_bleuart(&biReq,7);	
		if(enable == 1)
			mwSetBroadcast_Enable(1);
		else
			mwSetBroadcast_Enable(0);
}
int set_advd(char* padvd, char* res_buf)
{
    int plen;
	UART_BLE_INFO biReq,biRes;
    int ret;	
    plen = strlen(padvd);
    if (plen > (BLE_ADVD_MAX_LEN * 2)) {
        ble_info.advd_len = 0;
        goto exit_ok;
    }
    if (plen < 2) {
        ble_info.advd_len = 0;
        goto exit_ok;
    }

    plen = cmsHexStrToHex(ble_info.advd, BLE_ADVD_MAX_LEN, padvd, plen);
    if (plen < 1) {
        ble_info.advd_len = 0;
        goto exit_ok;
    }

    ble_info.advd_len = plen;
	memset(&biReq, 0, sizeof(biReq));
    memset(&biRes, 0, sizeof(biRes));
	biReq.head.tag = UART_BLE_INFO_TAG;
	biReq.head.addr = UART_BLE_INFO_ADDR;
	biReq.head.cmd = htons(SET_UART_BLE_INFO_CMD_ADVD);
	biReq.head.len = htons(plen);
	memcpy(&biReq.payload.trx,ble_info.advd,plen); 	
	ret = call_bleuart(&biReq,(sizeof(UART_BLE_INFO_HEAD) + plen), &biRes,SET_UART_BLE_INFO_CMD_ADVD); 

	if(ntohs(biRes.head.cmd) != 0x000B)//重发一次，保证稳定性
		ret = call_bleuart(&biReq, sizeof(UART_BLE_INFO_HEAD), &biRes,SET_UART_BLE_INFO_CMD_ADVD); 


	if(ret < 0)
		return 0;	
exit_ok:
    return 1;// save_ble_nv();
}

void ascii_str_to_hex(unsigned char *ascii_str, int len, unsigned char *output) 
{
	int i=0,j = 0;
	unsigned char buff[255] = {0};
 for (i = 0,j = 0; i < len; i++, j += 2) {
  sprintf((buff + j), "%02X", ascii_str[i]);
 }
	memcpy(output,buff,len*2);
}
int set_name(char* pname, char* res_buf)
{
 //    atUartPrint("\r\npname:%s\r\n",pname);
	UART_BLE_INFO biReq,biRes;
    int ret;
	int len = strlen(pname);
	u8 *buff = pname;
	char hex_str[48];
	unsigned char ble_name[24];

	ascii_str_to_hex(buff, len, hex_str);

	cmsHexStrToHex(ble_name, len, hex_str, len*2);

	biReq.head.tag = UART_BLE_INFO_TAG;
	biReq.head.addr = UART_BLE_INFO_ADDR;
	biReq.head.cmd = htons(SET_UART_BLE_INFO_CMD_NAME);
   	memcpy(biReq.payload.name.name, ble_name, len);
    biReq.head.len = htons(len);
    ret = call_bleuart(&biReq, sizeof(UART_BLE_INFO_HEAD) + len, &biRes, SET_UART_BLE_INFO_CMD_NAME);

	if(ntohs(biRes.head.cmd) != 0x0001)//重发一次，保证稳定性
		ret = call_bleuart(&biReq, sizeof(UART_BLE_INFO_HEAD), &biRes,SET_UART_BLE_INFO_CMD_NAME); 


    return 1;
}

int set_txpwr(char* ptxpwr, char* res_buf)
{
    UART_BLE_INFO biReq,biRes;
    int ret;
    int16_t rfp;
	char hex_str[2];
    rfp = atoi(ptxpwr);
	 
    if ((rfp < 0) || (rfp > 50)) {
        return 0;
    }
	sprintf(hex_str, "%02x", rfp);
	unsigned char hex_txpwr[1];
	cmsHexStrToHex(hex_txpwr, 1, hex_str, 2);
	
	memset(&biReq, 0, sizeof(biReq));
    memset(&biRes, 0, sizeof(biRes));	
	biReq.head.tag = UART_BLE_INFO_TAG;
	biReq.head.addr = UART_BLE_INFO_ADDR;
	biReq.head.cmd = htons(SET_UART_BLE_INFO_CMD_TXPWR);
	biReq.head.len = htons(1);//长度
	biReq.payload.trx.data[0]=hex_txpwr[0];
	ret = call_bleuart(&biReq, 7, &biRes,SET_UART_BLE_INFO_CMD_TXPWR);

	if(ntohs(biRes.head.cmd) != 0x0009)//重发一次，保证稳定性
		ret = call_bleuart(&biReq, sizeof(UART_BLE_INFO_HEAD), &biRes,SET_UART_BLE_INFO_CMD_TXPWR); 

	if(ret > 0)
    	ble_info.rfpower = rfp;
    sprintf(res_buf, "+TXPWR: %d\r", ble_info.rfpower);
    return 1;
}

int set_mac(char* macaddr, char* res_buf)
{
    UART_BLE_INFO biReq, biRes;
    int ret;

    unsigned char macb[BLE_NAME_MAX_LEN];

  //atUartPrint("setmac:%s\n", macaddr);

    if (strlen(macaddr) != 12) {
        return 0;
    }

    if (cmsHexStrToHex(macb, BLE_MAC_LEN, macaddr, 12) != 6) {
        return 0;
    }

    //修改了mac地址，名称重新设置为默认的

    biReq.head.tag = UART_BLE_INFO_TAG;
    biReq.head.addr = UART_BLE_INFO_ADDR;
    biReq.head.cmd = htons(SET_UART_BLE_INFO_CMD_MAC);
    biReq.head.len = htons(sizeof(UART_BLE_INFO_MAC));

    biReq.payload.mac.mac[0] = macb[5];
    biReq.payload.mac.mac[1] = macb[4];
    biReq.payload.mac.mac[2] = macb[3];
    biReq.payload.mac.mac[3] = macb[2];
    biReq.payload.mac.mac[4] = macb[1];
    biReq.payload.mac.mac[5] = macb[0];

    memset(&biRes, 0, sizeof(biRes));
    ret = call_bleuart(&biReq, sizeof(UART_BLE_INFO_HEAD) + sizeof(UART_BLE_INFO_MAC), &biRes, SET_UART_BLE_INFO_CMD_MAC);

	if(ntohs(biRes.head.cmd) != 0x0003)//重发一次，保证稳定性
		ret = call_bleuart(&biReq, sizeof(UART_BLE_INFO_HEAD), &biRes,SET_UART_BLE_INFO_CMD_MAC);	
		
    if (ret > 0) {
        if (biRes.payload.status == 0) {

            memset(macb, 0, sizeof(macb));
            sprintf((char*)macb, "%s-%02x%02x%02x", BLE_NAME_DEFAULT,
                biReq.payload.mac.mac[2], biReq.payload.mac.mac[1], biReq.payload.mac.mac[0]);
            //reset name
            memset(&biReq, 0, sizeof(biReq));
            biReq.head.tag = UART_BLE_INFO_TAG;
            biReq.head.addr = UART_BLE_INFO_ADDR;
            biReq.head.cmd = htons(SET_UART_BLE_INFO_CMD_NAME);

            ret = strlen((char *)macb);
            memcpy(biReq.payload.name.name, macb, ret);
            biReq.head.len = htons(ret);

            ret = call_bleuart(&biReq, sizeof(UART_BLE_INFO_HEAD) + ret, &biRes, SET_UART_BLE_INFO_CMD_NAME);

            return 1;
        }
    }
    
    return 0;
}

// *************************************************************************************
int set_sleepmode(char* mode, char* res_buf)
{
    int16_t rfp;
    rfp = atoi(mode);
	//atUartPrint("\r\nrfp=%d\r\n",rfp);
    if ((rfp < 0) || (rfp > 1)) {
        return 0;
    }

	mwSetBleSleepmode(rfp);	
    sprintf(res_buf, "+SLEEPMODE: %d\r", rfp);
    return 1;
}

int set_wakeupmode(char* mode, char* res_buf)
{
    int16_t rfp;
    rfp = atoi(mode);
	//atUartPrint("\r\nrfp=%d\r\n",rfp);
    if ((rfp < 0) || (rfp > 1)) {
        return 0;
    }
	
	mwSetBleWakeupmode((UINT8)rfp);
		
    sprintf(res_buf, "+WAKEUPMODE: %d\r", rfp);
    return 1;
}
extern int fota_enable;
int set_reset(void)
{
	
	UART_BLE_INFO biReq,biRes;
	int ret;
		biReq.head.tag = UART_BLE_INFO_TAG;
		biReq.head.addr = UART_BLE_INFO_ADDR;
		biReq.head.cmd = htons(SET_UART_BLE_INFO_CMD_RESET);
		biReq.head.len = htons(1);
		biReq.payload.trx.data[0]=0x01;		
		ret = call_bleuart(&biReq,7, &biRes,SET_UART_BLE_INFO_CMD_RESET);	

	//ret = send_bleuart(&biReq,7);

	if(ret < 0)
		return 0;

	ble_wakeup_ctl(0);
	mwSetBle_Enable(0);//复位之后，BLE恢复默认关闭
	mwSetBleSleep_Enable(0);//复位之后，BLE恢复默认未休眠保持
	mwSetBroadcast_Enable(0);//复位之后，BLE恢复默认关闭广播
	if(get_fota() == 1)//复位之后，fota恢复默认关闭
		fota_enable = 0;
		
    return 1;
}

int set_deepsleep(void)
{
	UART_BLE_INFO biReq,biRes;
	int ret;
		biReq.head.tag = UART_BLE_INFO_TAG;
		biReq.head.addr = UART_BLE_INFO_ADDR;
		biReq.head.cmd = htons(SET_UART_BLE_INFO_CMD_DEEPSLEEP);
		biReq.head.len = htons(1);
		biReq.payload.trx.data[0]=0x01;		
		ret = call_bleuart(&biReq,7, &biRes,SET_UART_BLE_INFO_CMD_DEEPSLEEP);
		
	if(ret < 0)
		return 0;

	ble_wakeup_ctl(0);
	mwSetBle_Enable(0);//close之后，BLE恢复默认关闭
	mwSetBleSleep_Enable(0);//close之后，BLE恢复默认未休眠保持
	mwSetBroadcast_Enable(0);//close之后，BLE恢复默认关闭广播
	if(get_fota() == 1)//close之后，fota恢复默认关闭
		fota_enable = 0;

    return 1;	
}
void info_to_ble_0()
{
	char arr[7] = {0x3A,0x00,0x00,0x0F,0x00,0x01,0x00};
	USARTdrv->Send(arr, 7);
}
void info_to_ble_1()
{
	char arr[7] = {0x3A,0x00,0x00,0x0F,0x00,0x01,0x01};
	USARTdrv->Send(arr, 7);	
}

int ble_status()
{
    UART_BLE_INFO biReq,biRes;
    int ret;
		biReq.head.tag = UART_BLE_INFO_TAG;
		biReq.head.addr = UART_BLE_INFO_ADDR;
		biReq.head.cmd = htons(GET_UART_BLE_INFO_CMD_STATUS);
		biReq.head.len = htons(0);
		ret = call_bleuart(&biReq, sizeof(UART_BLE_INFO_HEAD), &biRes,GET_UART_BLE_INFO_CMD_STATUS);
		  
	if(GetConnectedStatus(&biRes) == 1)
		return 1;
	else 
		return 0;
    
}

BOOL wakeup_urc = true;

void ble_standby(void)//让Ble休眠需给它发00和拉低 //cjh add 0707
{   

	info_to_ble_0();
    ble_wakeup_ctl(0);
    mBleStandby = 1;
	//mwSetBleSleep_Enable(1);//Ble已休眠，保存NV 
	
}

void ble_resume(void)//让Ble唤醒需拉高
{
    ble_wakeup_ctl(1);
    mBleStandby = 0;
	wakeup_urc = true;
	//mwSetBleSleep_Enable(0);//Ble未休眠，保存NV
}

void ble_error_code_handle(PUART_BLE_INFO pBleReq, int req_len)
{
    //atcURC(AT_CHAN_DEFAULT, (char*)"ble_error_code_handle entry.\r\n");
    atcURC(AT_CHAN_DEFAULT, (char*)"SEND FAILED\r\n");
}

void ble_connect_status_handle(PUART_BLE_INFO pBleReq, int req_len)
{  CHAR   rspBuf[32] = {0};
	//atUartPrint("\r\npBleReq->head.tag =%02x\r\n",pBleReq->head.tag);	
	if(mwGetBleSleep_Enable() == 0 && GetConnectedStatus_1() == 1)//ble休眠连接情况下,不是真正唤醒。
		{
		wakeup_urc = true;
		}
	if(pBleReq->payload.trx.data[1] == 0x83){
		if(g_ble_enable == 2){
			atcURC(AT_CHAN_DEFAULT, (char*)"CONNECT\r\n");//N23
			}
		else{
    		atcURC(AT_CHAN_DEFAULT, (char*)"+BLECONN: 1\r\n");
			//blerecvmode = 1;
			}
		SetConnectedStatus(1);
	}
	else if(pBleReq->payload.trx.data[1] == 0x84){
		if(g_ble_enable == 2){
			atcURC(AT_CHAN_DEFAULT, (char*)"DISCONNECTED\r\n");
			}
		else
			atcURC(AT_CHAN_DEFAULT, (char*)"+BLECONN: 0\r\n");
		SetConnectedStatus(0);
	}
	else if(pBleReq->payload.trx.data[1] == 0x89 && wakeup_urc == true){
		if(g_ble_enable == 0 && blereset_flag == 0) 
		{
			atcURC(AT_CHAN_DEFAULT, (char*)"\r\nBLE WAKEUP\r\n");
		}
		g_ble_enable = 0;
		mBleStandby = 0;
		wakeup_urc = false;
		mwSetBleSleep_Enable(1);//BLE已唤醒，保存NV //cjh add 0707
		}
	else if(pBleReq->payload.trx.data[1] == 0xA6){
		blereset_flag = 0;
		atUartPrint("\r\nBLE RESET\r\n");		
	}
	else if(pBleReq->payload.trx.data[1] == 0xA7 && g_ble_enable != 2)
		{
		if(pBleReq->payload.trx.data[1] != 0xA7)
			return;
		blereset_flag = 0;
		atUartPrint("\r\nBLE CLOSE\r\n");
		}
}

void ble_forward_trx_handle(PUART_BLE_INFO pBleReq, int req_len)
{
    //atcURC(AT_CHAN_DEFAULT, (char*)"ble_forward_trx_handle entry.\r\n");
    ECOMM_TRACE(UNILOG_BLE, ble_forward_trx_handle_0, P_INFO, 1, "recvdatalen:%d",ntohs(pBleReq->head.len));
    disp_recv_msg(pBleReq->payload.trx.data, ntohs(pBleReq->head.len));
}


/*when nb sleep ，info ble to slepp or wakeup */
int sleepinfo_to_ble()
{

		char arr[7] = {0x3A,0x00,0x00,0x0F,0x00,0x01,0x01};
		if(mwNvmConfig.sleepmode == 0)//休眠nb，蓝牙保持唤醒
			
{
			//ble_wakeup_ctl(1);
			arr[6] = 0x01;
			mBleStandby = 0;
			}
		if(mwNvmConfig.sleepmode == 1)//休眠nb，蓝牙也休眠
			{			
			arr[6] = 0x00;			
			}
		USARTdrv->Send(arr, 7);
		return 1;
}
int wakeupinfo_to_ble()
{
		char arr[7] = {0x3A,0x00,0x00,0x0F,0x00,0x01,0x01};
		if(mwNvmConfig.wakeupmode == 1)//唤醒nb，蓝牙保持唤醒
			{
			arr[6] = 0x01;
//		    ble_wakeup_ctl(1);
//			mBleStandby = 0;
			ble_resume();
		}
		if(mwNvmConfig.wakeupmode == 0)//唤醒nb，蓝牙休眠
			{
			arr[6] = 0x00;
			ble_standby();
//			ble_wakeup_ctl(0);
//			ble_resume();
			}
//		osDelay(200);
		USARTdrv->Send(arr, 7);	
}
int NBSTATUS_TO_BLE()//通知ble我NB进入休眠了  //cjh add 0707
{	
	char arr1[7] = {0x3A,0x00,0x00,0x0F,0x00,0x01,0x01};	
	char arr2[7] = {0x3A,0x00,0x00,0x0F,0x00,0x01,0x02};
	if(mwGetBleSleep_Enable() == 1)//BLE唤醒的时候才发，让BLE保持唤醒 cjh add 0714
		{
		USARTdrv->Send(arr1, 7);

		}
	USARTdrv->Send(arr2, 7);	
	return 1;	
}
/*
    蓝牙ic复位io定义
*/
#define RESET_GPIO_INSTANCE        (0)
#define RESET_GPIO_PIN             (3)
#define RESET_PAD_INDEX            (14)
#define RESET_PAD_ALT_FUNC         (PAD_MuxAlt0)

/*
GPIO6, 唤醒蓝牙模块
*/
#define WAKEUP_BLE_GPIO_INSTANCE        (0)
#define WAKEUP_BLE_GPIO_PIN             (6)
#define WAKEUP_BLE_PAD_INDEX            (17)
#define WAKEUP_BLE_PAD_ALT_FUNC         (PAD_MuxAlt0)


#define RECV_BUFFER_LEN     (268)
uint8_t recBuffer[RECV_BUFFER_LEN];
uint16_t gcmdRecvMask = 0xFFFF;
osThreadId_t bleUart2RecvHandle = NULL;

PUART_BLE_INFO pUartInfo= (PUART_BLE_INFO)recBuffer;

RAM_CODE2_SECTION static  void USART2_callback(uint32_t event)
{
	ECOMM_TRACE(UNILOG_BLE, USART2_callback_0, P_INFO, 1, "event=%d",event);
    //atcURC(AT_CHAN_DEFAULT, (char*)"USART2_callback 1 \r\n");
    if (event & (ARM_USART_EVENT_RX_TIMEOUT | ARM_USART_EVENT_RECEIVE_COMPLETE | ARM_USART_EVENT_RX_OVERFLOW))
    {
        if (ntohs(pUartInfo->head.cmd) == gcmdRecvMask) {
            osThreadFlagsSet(bleUart2RecvHandle, BLE_UART2_MASK_EVENT);
        }
        else {
			ECOMM_TRACE(UNILOG_BLE, USART2_callback_1, P_INFO, 0, "BLE_UART2_COMMON_EVENT");
            osThreadFlagsSet(bleUart2TaskHandle, BLE_UART2_COMMON_EVENT);
        }
        

    }
    if (event & (ARM_USART_EVENT_RX_OVERFLOW | ARM_USART_EVENT_RX_FRAMING_ERROR
        | ARM_USART_EVENT_RX_PARITY_ERROR | ARM_USART_EVENT_RX_BREAK))
    {
        USARTdrv->Control(ARM_USART_CONTROL_PURGE_COMM, 0);
    }
}

typedef void(*MSGCMDHANDLE)(PUART_BLE_INFO pBleReq, int req_len);

typedef struct
{
    uint16_t msg_cmd;
    MSGCMDHANDLE cmdhandle;
} MSG_CMD_HANDLE_ITEM, * PMSG_CMD_HANDLE_ITEM;

MSG_CMD_HANDLE_ITEM msgcmd_item[] = {
    {UART_BLE_DATA_CMD_TRX, ble_forward_trx_handle},
    {UART_BLE_INFO_CMD_CONNECT, ble_connect_status_handle},
    {UART_BLE_INFO_CMD_ERROR_CODE, ble_error_code_handle},
};

void ble_uart_recv_handle(void)
{

    PUART_BLE_INFO pBleInfo;
    int i,rCnt;

    //atcURC(AT_CHAN_DEFAULT, (char*)"ble_uart_recv_handle Start 1.1 \r\n");

    pBleInfo = (PUART_BLE_INFO)recBuffer;
    rCnt = USARTdrv->GetRxCount();

    //dis_hex("ble_uart_recv_handle", recBuffer, rCnt);

    if (rCnt != (ntohs(pBleInfo->head.len) + sizeof(UART_BLE_INFO_HEAD))) {
        USARTdrv->Receive(recBuffer, RECV_BUFFER_LEN);
        //atcURC(AT_CHAN_DEFAULT, (char*)"ble_uart_recv_handle len error\r\n");
        return;
    }
//	if(mBleStandby == 1){ //BLE休眠时，接受到的数据每次都清除掉不要
//		memset(pBleInfo, 0, sizeof(pBleInfo));
//		}
    for (i = 0; i < (sizeof(msgcmd_item) / sizeof(MSG_CMD_HANDLE_ITEM)); i++){
        if (pBleInfo->head.cmd == ntohs(msgcmd_item[i].msg_cmd)){
            msgcmd_item[i].cmdhandle(pBleInfo, rCnt);
            break;
        }
    }

    USARTdrv->Receive(recBuffer, RECV_BUFFER_LEN);

}

int call_bleuart(UART_BLE_INFO* preq, int reqlen, UART_BLE_INFO* pres, uint16_t cmdmask)
{
    uint32_t event;
    int ret;

    USARTdrv->Send(preq, reqlen);
    
    gcmdRecvMask = cmdmask;
    bleUart2RecvHandle = osThreadGetId();
    
    //atcURC(AT_CHAN_DEFAULT, (char*)"call_bleuart Start 1.0 \r\n");
    
    //dis_hex("call_bleuart->", (unsigned char *)preq, reqlen);

    event = osThreadFlagsWait(BLE_UART2_MASK_EVENT, osFlagsWaitAny, 1000);
    if (event & BLE_UART2_MASK_EVENT)
    {
        ret = USARTdrv->GetRxCount();
        
        //dis_hex("call_bleuart-<", recBuffer, ret);

        memcpy(pres, recBuffer, ret);
        //atcURC(AT_CHAN_DEFAULT, (char*)"call_bleuart Start 1.1 \r\n");
        USARTdrv->Receive(recBuffer, RECV_BUFFER_LEN);
        cmdmask = 0xFFFF;

        return ret;
    }
    else {
        //atcURC(AT_CHAN_DEFAULT, (char*)"call_bleuart Start 1.2 \r\n");
        cmdmask = 0xFFFF;
        return 0;
    }
  
}
int send_bleuart(UART_BLE_INFO* preq, int reqlen)
{
    //atUartPrint("%d/%s ..reqlen:%d.\n", __LINE__, __FUNCTION__, reqlen);

 
    USARTdrv->Send(preq, reqlen);
    
    //dis_hex("send_bleuart:", (unsigned char*)preq, reqlen);

    return 1;
}
void ble_reset_ctl(char on_flag)
{
    //atUartPrint("ldo_pwr_ctl 1 %d.\r\n", on_flag);
    if (on_flag)
    {
        GPIO_PinWrite(RESET_GPIO_INSTANCE, 1 << RESET_GPIO_PIN, 1 << RESET_GPIO_PIN);
        osDelay(1000);
		GPIO_PinWrite(RESET_GPIO_INSTANCE, 1 << RESET_GPIO_PIN, 0);
    }
    else
    {
        GPIO_PinWrite(RESET_GPIO_INSTANCE, 1 << RESET_GPIO_PIN, 0);
    }
}
void ble_reset_io_init(void)
{

    pad_config_t padConfig;
    gpio_pin_config_t config;

    PAD_GetDefaultConfig(&padConfig);

    padConfig.mux = RESET_PAD_ALT_FUNC;
    PAD_SetPinConfig(RESET_PAD_INDEX, &padConfig);
    config.pinDirection = GPIO_DirectionOutput;
    config.misc.initOutput = 0;
    GPIO_PinConfig(RESET_GPIO_INSTANCE, RESET_GPIO_PIN, &config);

}

void ble_wakeup_ctl(char on_flag)
{
    //atUartPrint("%d/%s %d.\r\n",__LINE__,__FUNCTION__,on_flag);
    if (on_flag)
    {
        GPIO_PinWrite(WAKEUP_BLE_GPIO_INSTANCE, 1 << WAKEUP_BLE_GPIO_PIN, 1 << WAKEUP_BLE_GPIO_PIN);
    }
    else
    {
        GPIO_PinWrite(WAKEUP_BLE_GPIO_INSTANCE, 1 << WAKEUP_BLE_GPIO_PIN, 0);
    }
}

void ble_wakeup_io_init(void)
{

    pad_config_t padConfig;
    gpio_pin_config_t config;

    PAD_GetDefaultConfig(&padConfig);

    padConfig.mux = WAKEUP_BLE_PAD_ALT_FUNC;
    PAD_SetPinConfig(WAKEUP_BLE_PAD_INDEX, &padConfig);
    config.pinDirection = GPIO_DirectionOutput;
    config.misc.initOutput = 0;
    GPIO_PinConfig(WAKEUP_BLE_GPIO_INSTANCE, WAKEUP_BLE_GPIO_PIN, &config);

}

void init_ble_io(void)
{
    ble_reset_io_init();
//    ble_reset_ctl(0);
    ble_wakeup_io_init();
//   atUartPrint("\r\nmwNvmConfig.blesleep_enable=%d\r\n",mwNvmConfig.blesleep_enable);
	if(mwGetBle_Enable() == 1)//如果nb休眠复位前，BLE是唤醒的，则把mBleStandb这个标志位置0，表示唤醒		
  		 {
		 mBleStandby = 0;
		}
   // atcURC(AT_CHAN_DEFAULT, (char*)"init_ble_reset_io ok 1.2\r\n");

}

int wakeup_info = 0;
void BLE_MainInitEntry(void)
{
    uint32_t event;

    USARTdrv =&CREATE_SYMBOL(Driver_USART, 2);

    //atcURC(AT_CHAN_DEFAULT, (char*)"BLE_UART2_MainInitEntry Start 1 \r\n");
    /*Initialize the USART driver */
    USARTdrv->Initialize(USART2_callback);

    /*Power up the USART peripheral */
    USARTdrv->PowerControl(ARM_POWER_FULL);

    /*Configure the USART to 115200 Bits/sec */
    USARTdrv->Control(ARM_USART_MODE_ASYNCHRONOUS |
        ARM_USART_DATA_BITS_8 |
        ARM_USART_PARITY_NONE |
        ARM_USART_STOP_BITS_1 |
        ARM_USART_FLOW_CONTROL_NONE, 115200);

    //uint8_t* greetStr = "UART Echo Demo\n";

    //USARTdrv->Send(greetStr, strlen((const char*)greetStr));
    USARTdrv->Receive(recBuffer, RECV_BUFFER_LEN);
   // atcURC(AT_CHAN_DEFAULT, (char*)"BLE_MainInitEntry Start 2\r\n");
    while (1)
    {

	if(wakeup_info == 0)
	{
		wakeup_info = 1;
		if(mwGetBleSleep_Enable() == 1)//如果蓝牙是唤醒状态，发个01给它让它保持唤醒
		{
			if(mwNvmConfig.broadcast_enable == 1){

			atcURC(AT_CHAN_DEFAULT, (char*)"BLE WAKEUP\r\n");
			blereset_flag = 0;
			ble_wakeup_ctl(1);//拉高ble，才能发出去
			Broadcast_Enable(1);//用打开蓝牙进行串口唤醒时,来不及打开广播，此时在这里再重复打开一下
			
			}
			else{  /*广播关闭，蓝牙唤醒状态，复位后拉高就行*/
				//atcURC(AT_CHAN_DEFAULT, (char*)"BLE OPEN\r\n");
				ble_wakeup_ctl(1);			
			}
			//info_to_ble_1();
			}
		if(mwGetBleSleep_Enable()==0 && mwGetBle_Enable()==0 && mwNvmConfig.broadcast_enable == 0)
		{//atUartPrint("\r\nyes set_reset\r\n");
		//atcURC(AT_CHAN_DEFAULT, (char*)"BLE RESET\r\n");//开机的URC
			set_reset();		
		}
		if(mwGetBleSleep_Enable() == 0 && mwGetBle_Enable() == 1 && mwNvmConfig.broadcast_enable == 1)			
			atcURC(AT_CHAN_DEFAULT, (char*)"BLE SLEEP\r\n");
//		wakeupinfo_to_ble();   //cjh add 0707
	}
        // In polling mode, receive api will block until required recv len is reached.
        // In interrupt or dma mode, receive api returns immdiately after transation starts.  
/*
#if(RTE_UART_RX_IO_MODE == POLLING_MODE)   
        USARTdrv->Receive(recBuffer, 1);
        USARTdrv->Send(recBuffer, 1);
#el*/
#if (RTE_UART_RX_IO_MODE == IRQ_MODE) || (RTE_UART_RX_IO_MODE == DMA_MODE)

        
        event = osThreadFlagsWait(BLE_UART2_COMMON_EVENT, osFlagsWaitAny, osWaitForever);
        if (event & BLE_UART2_COMMON_EVENT)
        {
            ble_uart_recv_handle();
        }
#else
#error "UART RX IO MODE IS NOT SUPPORTED IN THIS EXAMPLE"
#endif
    }

}

static void bleAppTask(void* arg)
{
    
    ECOMM_TRACE(UNILOG_BLE, bleAppTask_0, P_INFO, 0,"bleAppTask entry.");


    //ble_resume();
    
    //atUartPrint("%d/%s bleAppTask.\r\n", __LINE__, __FUNCTION__);

    osDelay(200);
    init_ble_app();

    BLE_MainInitEntry();

}

void ble_task_init(void)
{

    osThreadAttr_t task_attr;

    memset(&task_attr, 0, sizeof(task_attr));
    memset(bleTaskStack, 0xA5, BLE_INIT_TASK_STACK_SIZE);
    task_attr.name = "bleapp";
    task_attr.stack_mem = bleTaskStack;
    task_attr.stack_size = BLE_INIT_TASK_STACK_SIZE;
    task_attr.priority = osPriorityNormal;// osPriorityHigh7;// osPriorityNormal;
    task_attr.cb_mem = &bleinitTask;//task control block
    task_attr.cb_size = sizeof(StaticTask_t);//size of task control block

    bleUart2TaskHandle = osThreadNew((osThreadFunc_t)bleAppTask, NULL, &task_attr);

}  

void atFotaRespCallback(const CHAR* pStr, UINT32 strLen, void* pArg)
{
    //atUartPrint("%d %s entry.\r\n", __LINE__, __FUNCTION__);
    atFotaResp(pStr, strLen);
    //atUartPrint("%d %s entry end.\r\n", __LINE__, __FUNCTION__);
    //osThreadFlagsSet(bleUart2TaskHandle, BLE_AT_RESP_EVENT);
}
void N23_BLENAME(char* res_buf)
{
    UART_BLE_INFO biReq,biRes;
    int ret;

	biReq.head.tag = UART_BLE_INFO_TAG;
	biReq.head.addr = UART_BLE_INFO_ADDR;
	biReq.head.cmd = htons(GET_UART_BLE_INFO_CMD_NAME);
	biReq.head.len = htons(0);	
	ret = call_bleuart(&biReq, sizeof(UART_BLE_INFO_HEAD), &biRes,GET_UART_BLE_INFO_CMD_NAME);
	
	UINT32 hex_str_len = ntohs(biRes.head.len);
	char hex_str[255]={0};
	char name_ascii_str[255]={0};//name的ASCII码字符串
	cmsHexToHexStr(hex_str, hex_str_len*2, biRes.payload.trx.data, hex_str_len);
	ascii_hex_to_str(hex_str,hex_str_len*2,name_ascii_str); 	
//	sprintf(res_buf, "+NAME: %s\r", name_ascii_str);


    memset(&biReq, 0, sizeof(biReq));
    memset(&biRes, 0, sizeof(biRes));
        biReq.head.tag = UART_BLE_INFO_TAG;
        biReq.head.addr = UART_BLE_INFO_ADDR;
        biReq.head.cmd = htons(GET_UART_BLE_INFO_CMD_MAC);
        biReq.head.len = 0;
        ret = call_bleuart(&biReq, sizeof(UART_BLE_INFO_HEAD), &biRes, GET_UART_BLE_INFO_CMD_MAC);

        if (ret > 0) {
            sprintf(res_buf, "+BLENAME: %s,%02X:%02X:%02X:%02X:%02X:%02X\r",name_ascii_str,
                biRes.payload.mac.mac[5], biRes.payload.mac.mac[4], biRes.payload.mac.mac[3],
                biRes.payload.mac.mac[2], biRes.payload.mac.mac[1], biRes.payload.mac.mac[0]
            );
        }	
		
}

void BLESTATUS(char* res_buf)
{
    UART_BLE_INFO biReq,biRes;
    int ret;

	if(mwGetBle_Enable() == 0)
		sprintf(res_buf, "+BLESTATUS: 0\r");//BLE关闭
		
	else if(mwGetBle_Enable() == 1)
		{
		biReq.head.tag = UART_BLE_INFO_TAG;
		biReq.head.addr = UART_BLE_INFO_ADDR;
		biReq.head.cmd = htons(GET_UART_BLE_INFO_CMD_STATUS);
		biReq.head.len = htons(0);
		ret = call_bleuart(&biReq, sizeof(UART_BLE_INFO_HEAD), &biRes,GET_UART_BLE_INFO_CMD_STATUS);

		if(GetConnectedStatus(&biRes) == 0)
			sprintf(res_buf, "+BLESTATUS: 1\r");//BLE打开
		else if(GetConnectedStatus(&biRes) == 1)               
			sprintf(res_buf, "+BLESTATUS: 2\r");//BLE已连接
		}

}

#endif
