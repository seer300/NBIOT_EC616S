#ifdef BLE_TLINK_ENABLE


#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"
#include "at_api.h"
#include "atc_reply.h"
#include "at_ble_mgbsp.h"
#include "at_ble_mgapp.h"
#include "at_ble_fota.h"
#include "debug_trace.h"

uint16_t blecrc(unsigned char* data, int len)
{
    uint16_t cc, crc = 0xFFFF;
    uint32_t polynomial = 0x0000a001;

    int i, j;
    for (i = 0; i < len; i++) {
        cc = data[i] & 0x00FF;
        crc ^= cc;
        for (j = 0; j < 8; j++) {
            if ((crc & 0x0001) != 0) {
                crc >>= 1;
                crc ^= polynomial;
            }
            else {
                crc >>= 1;
            }
        }
    }

    return crc;
}

int call_at(char *patcmd)
{
#if 1
    if (atRilAtCmdReq(patcmd, strlen(patcmd), atFotaRespCallback, NULL, 10000) == CMS_RET_SUCC)
    {
        return 0;
    }
#else
    atUartPrint("call_at:%s", patcmd);
#endif
    return 1;
}

void resp_fota_cmd(int errcode)
{
    BLE_FOTA_CMD_RES cmdres;

    ECOMM_TRACE(UNILOG_BLE, resp_fota_cmd_0, P_INFO, 1, "resp_fota_cmd: %d",errcode);

    memset(&cmdres, 0, sizeof(cmdres));
    cmdres.tag = htons(BLE_FOTA_TAG_CMD_RESP);
    cmdres.size = sizeof(cmdres);
    cmdres.cmd = 0x00;
    cmdres.forward = 0x00;
    cmdres.err_code = htonl(errcode);
    cmdres.crc = blecrc((unsigned char *)&cmdres, sizeof(cmdres) - 2);

    ble_send((unsigned char*)&cmdres, sizeof(cmdres));

    return;
}


void resp_fota_pkg(uint16_t pkg_count,uint16_t pkg_id,int errcode)
{
    BLE_FOTA_PKG_RES pkgres;

    ECOMM_TRACE(UNILOG_BLE, resp_fota_pkg_0, P_INFO, 3, "resp_fota_pkg: %d/%d/%d",
        pkg_count, pkg_id, errcode);

    memset(&pkgres, 0, sizeof(pkgres));
    pkgres.tag = htons(BLE_FOTA_TAG_PKG_RESP);
    pkgres.pkg_size = htons(sizeof(pkgres));
    pkgres.forward = 0x00;
    pkgres.total_packet_count = htons(pkg_count);
    pkgres.packet_id = htons(pkg_id);
    pkgres.err_code = htonl(errcode);
    pkgres.crc = blecrc((unsigned char *)&pkgres, sizeof(pkgres) - 2);

    ble_send((unsigned char*)&pkgres, sizeof(pkgres));

    return;
}


int fota_step = FOTA_STEP_CMD;

/*
    包缓存数据和已经收到的数据长度
*/
uint8_t* pfotaBuf = NULL;
int fotaBufOffset = 0;

char* pfotaATBuf = NULL;
/*
    整个包总大小，Byte
*/
uint32_t total_size;
uint32_t total_size_offset;
uint32_t total_size_offset_o;

uint16_t pkg_size;

/*
    整个包的分片个数
*/
uint16_t total_packet_count;
/*
    当前分片包ID
*/
uint16_t packet_id;

int rtimer_cnt = 0;

unsigned int rvid = 0;

void atFotaResp(const CHAR* pStr, UINT32 strLen)
{
    int bok;

    if (strstr(pStr, "OK") == NULL) {
        bok = 0;
    }
    else {
        bok = 1;
    }
    
    ECOMM_TRACE(UNILOG_BLE, atFotaResp_0, P_INFO, 2, "fota_step:%d,bok:%d", fota_step,bok);

    if (fota_step == FOTA_STEP_CMD) {
        if (bok == 1) {
            fota_step = FOTA_STEP_PKG;
            resp_fota_cmd(FOTA_CMD_ERRCODE_OK);
        }
        else {
            resp_fota_cmd(FOTA_CMD_ERRCODE_FAILED);
        }
        
        return;
    }
    else if (fota_step == FOTA_STEP_PKG) {
        if (bok == 1) {
            resp_fota_pkg(total_packet_count, packet_id, FOTA_PKG_ERRCODE_OK);
            fotaBufOffset = 0;
            ECOMM_TRACE(UNILOG_BLE, atFotaResp_1, P_INFO, 2,
                "total_size:%d/%d", 
                total_size_offset, total_size);

			rtimer_cnt = 0;
            if (total_size == total_size_offset) {
                fota_step = FOTA_STEP_DOWNLOADED_FOTA;
                setBleFotaEvent();
            }
        }
        else {
            resp_fota_pkg(total_packet_count, packet_id, FOTA_PKG_ERRCODE_FLASH);
            fotaBufOffset = 0;
        }
    }
    else if (fota_step == FOTA_STEP_DOWNLOADED_FOTA) {
        if (bok == 1) {
            fota_step = FOTA_STEP_CHECK_FOTA;
            setBleFotaEvent();
        }
        else {
            resp_fota_cmd(FOTA_CMD_ERRCODE_FAILED);
        }
    }
    else if (fota_step == FOTA_STEP_CHECK_FOTA) {
        if (bok == 1) {
            resp_fota_cmd(FOTA_CMD_ERRCODE_SUCCESS);
            fota_step = FOTA_STEP_FOTA_UPGRADE;
            setBleFotaEvent();
        }
        else {
            resp_fota_cmd(FOTA_CMD_ERRCODE_FAILED);
        }
    }
}
uint8_t fota_calcXor8Chksum(uint8_t* buf, int32_t nbytes)
{
    uint8_t    csum8 = 0;
    int32_t     loop = 0;

    for (loop = 0; loop < nbytes; loop++)
    {
        csum8 ^= buf[loop];
    }

    return csum8;
}
void atFotaReq(void)
{
    int dLen,aLen;
    uint8_t csum;
    char crcbuf[8];

	int num_0;
	int dLen_o;

    ECOMM_TRACE(UNILOG_BLE, atFotaReq_0, P_INFO, 1, "fota_step %d", fota_step);

    if (fota_step == FOTA_STEP_CMD) {
        call_at("AT+NFWUPD=0\r\n");
    }
    else if (fota_step == FOTA_STEP_PKG) {
        dLen = fotaBufOffset - 2 - sizeof(BLE_FOTA_PKG_REQ);
		dLen_o = dLen;
        if ((dLen % 4) != 0) {
            dLen += 4 - dLen % 4;
        }
        
        num_0 = dLen - dLen_o;
        ECOMM_TRACE(UNILOG_BLE, atFotaReq_1, P_INFO, 6, 
            "total size:%d/%d;pkg size:%d/%d;pkg index:%d/%d", 
            total_size_offset,total_size, fotaBufOffset,pkg_size,packet_id,total_packet_count);

        memset(pfotaATBuf, 0, BLE_MAX_FOTA_AT_SIZE);
        sprintf(pfotaATBuf, "at+nfwupd=1,%d,%d,", packet_id, dLen);
       
        aLen = strlen(pfotaATBuf);
        
        //cmsHexToHexStr(pfotaATBuf + aLen, dLen * 2 + 1, pfotaBuf + sizeof(BLE_FOTA_PKG_REQ), dLen);
        cmsHexToHexStr(pfotaATBuf + aLen, dLen_o * 2 + 1, pfotaBuf + sizeof(BLE_FOTA_PKG_REQ), dLen_o);

		if(num_0 > 0){
			switch(num_0)
			{	
			case 1:
					strcat(pfotaATBuf,"00");
					break;
			case 2:
					strcat(pfotaATBuf,"0000");
					break;
			case 3:
					strcat(pfotaATBuf,"000000");
					break;			
			}

		}
        //csum = fota_calcXor8Chksum((uint8_t *)pfotaBuf + sizeof(BLE_FOTA_PKG_REQ), dLen);
        csum = fota_calcXor8Chksum((uint8_t *)pfotaBuf + sizeof(BLE_FOTA_PKG_REQ), dLen_o);
        memset(crcbuf, 0, sizeof(crcbuf));
        sprintf(crcbuf, ",%02x\r\n", csum);
        strncat(pfotaATBuf, crcbuf,6);

        aLen = strlen(pfotaATBuf);

        call_at(pfotaATBuf);
    }
    else if (fota_step == FOTA_STEP_DOWNLOADED_FOTA) {
        
        atcURC(AT_CHAN_DEFAULT, (char*)"FOTA Downloaed\r\n");

        osDelay(500);
        call_at("AT+NFWUPD=6\r\n");
    }
    else if (fota_step == FOTA_STEP_CHECK_FOTA) {
        osDelay(500);
        call_at("AT+NFWUPD=2\r\n");
    }
    else if (fota_step == FOTA_STEP_FOTA_UPGRADE) {

        atcURC(AT_CHAN_DEFAULT, (char*)"FOTA Upgrade\r\n");

        osDelay(500);
        call_at("AT+NFWUPD=5\r\n");
    }
}
/*
    检测收到的该包，是否完整：
    0： 不完整，需要重发
    >0： crc正确, 已经写入到Flash, 返回实际有效数据长度
*/
int check_fota_pkg(void)
{
    uint16_t crcp,crcd;

    crcd = blecrc((unsigned char*)pfotaBuf, fotaBufOffset - 2);
    memcpy(&crcp, (unsigned char*)(pfotaBuf + (fotaBufOffset - 2)), 2);

    if (crcp != crcd) {
        return 0;
    }
    return fotaBufOffset - 2 - sizeof(BLE_FOTA_PKG_REQ);
}

void bfota_recv_handle(u8* msg, u8 msglen)
{
    PBLE_FOTA_PKG_REQ pData;
    PBLE_FOTA_CMD_REQ pCmd;
    int rtn;

    ECOMM_TRACE(UNILOG_BLE, atFotaRecv_0, P_INFO, 2, "step:%d msglen %d", fota_step, msglen);
    if (fota_step == FOTA_STEP_CMD) {
        pCmd = (PBLE_FOTA_CMD_REQ)msg;
        if (ntohs(pCmd->tag) != BLE_FOTA_TAG_CMD_REQ) {
            ECOMM_TRACE(UNILOG_BLE, atFotaRecv_1, P_INFO, 0, "tag error");
            resp_fota_cmd(FOTA_CMD_ERRCODE_TAG);
            return;
        }
        if (pCmd->crc != blecrc(msg, msglen - 2)) {
            ECOMM_TRACE(UNILOG_BLE, atFotaRecv_2, P_INFO, 0, "crc error");
            resp_fota_cmd(FOTA_CMD_ERRCODE_CRC);
            return;
        }

        total_size = ntohl(pCmd->data_size);
        if (total_size > BLE_MAX_FOTA_SW_SIZE) {
            ECOMM_TRACE(UNILOG_BLE, atFotaRecv_3, P_INFO, 1, "total size error:%d",total_size);
            resp_fota_cmd(FOTA_CMD_ERRCODE_SIZE);
            return;
        }
        total_size_offset = 0;
        total_size_offset_o = 0;

        fotaBufOffset = 0;
        
        atcURC(AT_CHAN_DEFAULT, (char*)"FOTA Start\r\n");

        setBleFotaEvent();
        
        return;
    } 

    if (fota_step == FOTA_STEP_PKG) {
        
        rtimer_cnt = 0;

        if (fotaBufOffset == 0) {
            pData = (PBLE_FOTA_PKG_REQ)msg;

            if (ntohs(pData->tag) != BLE_FOTA_TAG_PKG_REQ) {
                ECOMM_TRACE(UNILOG_BLE, atFotaRecv_4, P_INFO, 0, "tag error");
                resp_fota_pkg(0, 0, FOTA_PKG_ERRCODE_TAG);
                return;
            }
            if (pfotaBuf == NULL) {
                return;
            }
            pkg_size = ntohs(pData->pkg_size);
            total_packet_count = ntohs(pData->total_packet_count);
            packet_id = ntohs(pData->packet_id);

            ECOMM_TRACE(UNILOG_BLE, atFotaRecv_5, P_INFO, 3, 
                "pkg: %d/%d/%d",
                packet_id, total_packet_count, pkg_size);
			memset(pfotaBuf, 0, BLE_MAX_PKG_SIZE);
            memcpy(pfotaBuf, msg, msglen);
            fotaBufOffset = msglen;
            total_size_offset_o = total_size_offset;
			
			if(((total_size - total_size_offset) == (msglen - 2 - sizeof(BLE_FOTA_PKG_REQ))) && ((packet_id + 1) == total_packet_count))
			{
				total_size_offset+= msglen - 2 - sizeof(BLE_FOTA_PKG_REQ);
				setBleFotaEvent();
			}	
        }
        else {
            memcpy(pfotaBuf + fotaBufOffset, msg, msglen);
            fotaBufOffset += msglen;
            ECOMM_TRACE(UNILOG_BLE, atFotaRecv_else, P_INFO, 3, 
                "fotaBufOffset:%d,pkg_size:%d,packet_id:%d",
                fotaBufOffset, pkg_size,packet_id);
            if(fotaBufOffset == pkg_size ) {

                rtn = check_fota_pkg();
                if (rtn == 0) {
                    ECOMM_TRACE(UNILOG_BLE, atFotaRecv_6, P_INFO, 0,"crc error");
                    resp_fota_pkg(total_packet_count, packet_id, FOTA_PKG_ERRCODE_CRC);
                }
                else {
                    total_size_offset += rtn;
                    setBleFotaEvent();
                    
                }

            }

        }
    }

}
/*
500ms 进入一次
*/
void fotaTimer(void)
{
    if (fota_step != FOTA_STEP_PKG) {
        return;
    }
	else
    	rtimer_cnt++;
    if (rtimer_cnt == 4) {
		ECOMM_TRACE(UNILOG_BLE, fotaTimer_rtimer_cnt, P_INFO, 2,"fota_step:%d,rtimer_cnt:%d", fota_step, rtimer_cnt);
        resp_fota_pkg(total_packet_count, packet_id, FOTA_PKG_ERRCODE_TIMEOUT);
        fotaBufOffset = 0;
        total_size_offset = total_size_offset_o;

        ECOMM_TRACE(UNILOG_BLE, fotaTimer_0, P_INFO, 3,
            "pkg timeout: %d/%d/%d",
            packet_id, total_packet_count, pkg_size);
    }
    else if (rtimer_cnt == 16) {
        fota_step = FOTA_STEP_CMD;
        resp_fota_cmd(FOTA_CMD_ERRCODE_FAILED);

        ECOMM_TRACE(UNILOG_BLE, fotaTimer_1, P_INFO, 0,
            "pkg recv timeout, and upgrade failed.");

        atcURC(AT_CHAN_DEFAULT, (char*)"FOTA Failed\r\n");
    }
    
}

static void bleFotaAppTask(void* arg)
{
    while (1)
    {
        uint32_t event=osThreadFlagsWait(BLE_FOTA_EVENT, osFlagsWaitAny, osWaitForever);
        if(event&BLE_FOTA_EVENT)
        {
            atFotaReq();
        }
    }
}

#define BLEFOTA_INIT_TASK_STACK_SIZE  2048
static StaticTask_t             bleFotainitTask;
static UINT8                    bleFotaTaskStack[BLEFOTA_INIT_TASK_STACK_SIZE];
osThreadId_t bleFotaTaskHandle = NULL;

void setBleFotaEvent(void) {
    osThreadFlagsSet(bleFotaTaskHandle, BLE_FOTA_EVENT);
}


void bfota_task_init(void)
{
    osThreadAttr_t task_attr;

    memset(&task_attr, 0, sizeof(task_attr));
    memset(bleFotaTaskStack, 0xA5, BLEFOTA_INIT_TASK_STACK_SIZE);
    task_attr.name = "blefota";
    task_attr.stack_mem = bleFotaTaskStack;
    task_attr.stack_size = BLEFOTA_INIT_TASK_STACK_SIZE;
    task_attr.priority = osPriorityBelowNormal;
    task_attr.cb_mem = &bleFotainitTask;//task control block
    task_attr.cb_size = sizeof(StaticTask_t);//size of task control block

    bleFotaTaskHandle = osThreadNew((osThreadFunc_t)bleFotaAppTask, NULL, &task_attr);


}

void bleRWTimerCallback(TimerHandle_t xTimer)
{
    fotaTimer();
}
TimerHandle_t myTimer;
void bfota_init(void)
{
	if(pfotaBuf != NULL )
		free(pfotaBuf);
    pfotaBuf = malloc(BLE_MAX_PKG_SIZE);
    if (pfotaBuf == NULL) {
        ECOMM_TRACE(UNILOG_BLE, bfota_start_0, P_INFO, 0, "malloc pfotaBuf failed.");
        return;
    }

	if(pfotaATBuf != NULL )
		free(pfotaATBuf);
    pfotaATBuf = malloc(BLE_MAX_FOTA_AT_SIZE);
    if (pfotaATBuf == NULL) {
        ECOMM_TRACE(UNILOG_BLE, bfota_start_1, P_INFO, 0, "malloc pfotaATBuf failed.");
        return;
    }

    myTimer = xTimerCreate("bleRwTimer", pdMS_TO_TICKS(500), pdTRUE, (void*)0, bleRWTimerCallback);
    if (myTimer != NULL) {
        xTimerStart(myTimer, 0);
    }
    else {
        ECOMM_TRACE(UNILOG_BLE, bfota_start_2, P_INFO, 0, "xTimerCreate failed.");
    }

    bfota_task_init();

    ECOMM_TRACE(UNILOG_BLE, bfota_start_3, P_INFO, 0, "Fota task start.");

}
int fota_enable = 0;
void bfota_start(void)
{
    if (get_bsp_load() == 0) {
        return;
    }
    fota_enable = 1;
    atcURC(AT_CHAN_DEFAULT, (char*)"Fota Enable\r\n");
}

void bfota_stop(void)
{
    fota_enable = 0;
    atcURC(AT_CHAN_DEFAULT, (char*)"Fota Disable\r\n");
}
int get_fota(void)
{
    return fota_enable;
}

int get_fota_step(void)
{
    return fota_step;
}

#endif
