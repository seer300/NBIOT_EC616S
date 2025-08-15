/******************************************************************************
*  Filename: at_ctlwm2m_task.c
*
*  Description: Process ctlwm2m related AT request commands 
*
*  History:
*
*  Notes:
*
******************************************************************************/
#include "cmsis_os2.h"
#include "osasys.h"
#include "queue.h"
#include "at_ctlwm2m_task.h"
#include "atec_ctlwm2m_cnf_ind.h"
#include "debug_log.h"
#include "ctiot_lwm2m_sdk.h"
//for sm9
#include "sockets.h"
#include "objects/lwm2mclient.h"
#include "port/dtlsconnection.h"
#include "port/ct_platform.h"
#include "ps_lib_api.h"

#define CT_SM9_CXTLIST_FILE "ctsm9cxt.nvm"

static const uint8_t parameter[] = {0x93,0xde,0x05,0x1d,0x62,0xbf,0x71,0x8f,0xf5,0xed,0x07,0x04,0x48,0x7d,0x01,0xd6,0xe1,0xe4,0x08,0x69,0x09,0xdc,0x32,0x80,0xe8,0xc4,0xe4,0x81,0x7c,0x66,0xdd,0xdd,
                                    0x21,0xfe,0x8d,0xda,0x4f,0x21,0xe6,0x07,0x63,0x10,0x65,0x12,0x5c,0x39,0x5b,0xbc,0x1c,0x1c,0x00,0xcb,0xfa,0x60,0x24,0x35,0x0c,0x46,0x4c,0xd7,0x0a,0x3e,0xa6,0x16,
                                    0x9f,0x78,0x39,0x7a,0xd8,0x9a,0x10,0xc0,0xc8,0xa2,0xa8,0xd6,0x43,0xda,0x02,0x69,0xb2,0x37,0xbd,0xbc,0xa5,0x6d,0x4e,0x41,0xb3,0xd1,0x2d,0xe2,0x22,0x71,0x05,0x2b,
                                    0x36,0x28,0x4b,0x6d,0x55,0x08,0x41,0x83,0xf5,0xaa,0xd7,0xd0,0x04,0xb1,0xf1,0x99,0xb6,0xa7,0x2b,0x9e,0xe1,0x11,0xa5,0x65,0x02,0x85,0x78,0xb1,0x8f,0x44,0xdb,0x87,
                                    0x37,0x22,0x75,0x52,0x92,0x13,0x0b,0x08,0xd2,0xaa,0xb9,0x7f,0xd3,0x4e,0xc1,0x20,0xee,0x26,0x59,0x48,0xd1,0x9c,0x17,0xab,0xf9,0xb7,0x21,0x3b,0xaf,0x82,0xd6,0x5b,
                                    0x85,0xae,0xf3,0xd0,0x78,0x64,0x0c,0x98,0x59,0x7b,0x60,0x27,0xb4,0x41,0xa0,0x1f,0xf1,0xdd,0x2c,0x19,0x0f,0x5e,0x93,0xc4,0x54,0x80,0x6c,0x11,0xd8,0x80,0x61,0x41,
                                    0xa7,0xcf,0x28,0xd5,0x19,0xbe,0x3d,0xa6,0x5f,0x31,0x70,0x15,0x3d,0x27,0x8f,0xf2,0x47,0xef,0xba,0x98,0xa7,0x1a,0x08,0x11,0x62,0x15,0xbb,0xa5,0xc9,0x99,0xa7,0xc7,
                                    0x17,0x50,0x9b,0x09,0x2e,0x84,0x5c,0x12,0x66,0xba,0x0d,0x26,0x2c,0xbe,0xe6,0xed,0x07,0x36,0xa9,0x6f,0xa3,0x47,0xc8,0xbd,0x85,0x6d,0xc7,0x6b,0x84,0xeb,0xeb,0x96,
                                    0x3b,0x79,0x1d,0x54,0xb1,0x25,0xfa,0x00,0x2e,0xcf,0x9c,0x83,0x97,0xec,0x49,0x41,0x85,0xd5,0x7f,0xb8,0x63,0x2f,0xd9,0xf7,0x92,0x9b,0xcd,0x37,0x0b,0x0e,0xe4,0x82,
                                    0x6f,0x51,0x22,0x9b,0x84,0x23,0x90,0xf2,0x4e,0xb7,0xd7,0x5c,0x65,0x2b,0x12,0x62,0xa2,0xf6,0x70,0xd1,0x33,0x1b,0xae,0xdb,0xd9,0x60,0x48,0x44,0x71,0xc8,0x4c,0x36,
                                    0x64,0xd6,0x67,0xc5,0x96,0xc9,0x0a,0x33,0x50,0x40,0x3c,0x66,0x2d,0xe4,0x0f,0x0d,0xdf,0x1e,0x20,0x41,0x3c,0x11,0xc5,0xef,0x7b,0x76,0x5b,0xca,0xdd,0x78,0x62,0x76,
                                    0x15,0xb3,0xc8,0xb7,0xb5,0xef,0xd3,0x8d,0x23,0x62,0xde,0x8b,0xc8,0xad,0xdb,0x55,0xef,0x49,0x8b,0x6d,0x2a,0xd1,0xd9,0x55,0x3f,0x57,0x24,0x26,0x1f,0x54,0xff,0xb5,
                                    0x09,0x84,0xf1,0x53,0xab,0x48,0xe1,0x14,0xe1,0x36,0xd9,0x0b,0x1d,0x2c,0x69,0x70,0xbd,0xe3,0x42,0x76,0x91,0x17,0x43,0xd7,0xa0,0xf8,0xb6,0xd4,0xc0,0xc5,0x8e,0x42,
                                    0x88,0x4e,0x58,0xd0,0xeb,0x6e,0x32,0xbc,0x61,0xbe,0x35,0x83,0x2a,0xe5,0x86,0x06,0xb7,0x8b,0x24,0xe1,0x29,0x8a,0xad,0xe5,0x6f,0x18,0xa1,0x50,0xf9,0x67,0x0f,0x31,
                                    0x19,0x3b,0x7f,0x83,0xa6,0xed,0xf3,0xce,0xc2,0x38,0xb8,0x7c,0x24,0x74,0xe6,0x89,0xfd,0xa5,0x98,0xe9,0xfa,0x8a,0xc5,0x70,0x46,0x5a,0xf2,0x6f,0x98,0x4a,0x82,0x3d,
                                    0x63,0xe2,0x45,0x05,0x03,0x33,0xde,0x71,0x7e,0x89,0xb9,0x46,0xf7,0xb7,0x88,0xd0,0x83,0x08,0x0d,0xf8,0x03,0xca,0x2d,0x92,0xa8,0xe9,0x51,0x23,0x6d,0x42,0x59,0x59,
                                    0x0d,0xc8,0xd7,0x4e,0x57,0xe0,0x7b,0xbe,0x50,0xb6,0x9a,0x61,0x08,0x9a,0x90,0x23,0x73,0x76,0xa9,0x2b,0xb1,0x8a,0x91,0xf9,0xcb,0x2f,0x70,0xf3,0x73,0x5d,0x62,0x95,
                                    0x47,0xcb,0x5f,0xd3,0xd6,0xb9,0x8a,0x72,0x3e,0x13,0xce,0xac,0xaf,0xfb,0xa2,0x5e,0x95,0x7b,0x7a,0x40,0xda,0xd5,0x2c,0xe2,0xf3,0x2a,0x17,0x14,0xf7,0xdf,0x3b,0xcf,
                                    0x1f,0xfd,0x60,0x3f,0x9b,0xe2,0x41,0xb9,0xb7,0x36,0xa5,0x67,0xc0,0x91,0x24,0x17,0x0b,0x55,0x12,0x05,0xa0,0xb3,0x6f,0x9b,0x4a,0x3b,0xb9,0x08,0x7c,0x5b,0xc2,0x2e,
                                    0x0b,0x54,0x7e,0xee,0xe2,0xc3,0xc5,0x80,0xe6,0xf2,0x1f,0x83,0xf7,0xa6,0x22,0xf2,0xe6,0x1d,0xed,0x8d,0xf8,0xcd,0x98,0x5d,0x20,0x8e,0x65,0xf3,0xb5,0xc8,0x35,0x62,
                                    0x87,0x6f,0x73,0xb8,0xc9,0x8f,0x2e,0xe3,0x44,0x36,0x73,0x7e,0x67,0x95,0x52,0x36,0xa4,0x67,0x93,0xe3,0xb0,0xfe,0x32,0x76,0x24,0x57,0x46,0x19,0x46,0xae,0xdb,0xcb,
                                    0x35,0x31,0x57,0x44,0x83,0x67,0x9d,0x68,0x83,0x13,0xf9,0x67,0x7d,0x45,0xff,0x91,0xf3,0xb7,0x79,0xba,0xeb,0xf3,0x54,0x4d,0x68,0x56,0xc0,0x7b,0x9f,0x2e,0x58,0xed,
                                    0x91,0x59,0xf1,0x4f,0xf8,0xb8,0x38,0x47,0xe2,0xbf,0x7b,0x12,0xe6,0x98,0xb0,0x06,0x6d,0x79,0x65,0x15,0x94,0xd2,0xaf,0x09,0x86,0x9a,0x95,0xdb,0x70,0x1c,0xb9,0xda,
                                    0x6d,0x60,0xcc,0xb8,0x20,0x39,0x45,0xdd,0x1b,0xda,0xb6,0xc3,0x34,0x52,0x77,0xeb,0x21,0xcf,0x9c,0x9c,0xdc,0x10,0x34,0x2c,0x9a,0x47,0x05,0xbf,0xe7,0xe7,0x67,0x74};

QueueHandle_t ctlwm2m_atcmd_handle = NULL;
osThreadId_t ctlwm2m_atcmd_task_handle = NULL;
int ctlwm2m_atcmd_task_flag = CTLWM2M_TASK_STAT_NONE;
osMutexId_t athdlTaskMutex = NULL;

QueueHandle_t ct_sm9_atcmd_handle = NULL;
bool ct_sm9_atcmd_task_open = FALSE;
bool ct_sm9_online_getkey_task_open = FALSE;
lwm2m_object_t* ct_sm9_objArray[2];
sm9Lwm2mlientContext* ct_sm9_lwm2mclient = NULL;

extern uint32_t gSm9ParamStatus; //bit0:has set parma; bit1: has init; bit2:
extern ct_sm9_context_t* gCtSm9Context;


typedef struct
{
    uint16_t fileBodySize; //file body size, not include size of header;
    uint8_t  version;
    uint8_t  itemNumber;
}sm9NvmHeader;

CmsRetId ctlwm2m_client_reg(UINT32 reqHandle)
{
    CTLWM2M_ATCMD_Q_MSG ctMsg;
    ECOMM_TRACE(UNILOG_CTLWM2M, ctlwm2m_client_reg_1, P_INFO, 0, "TO SEND AT+CTM2MREG");

    memset(&ctMsg, 0, sizeof(ctMsg));
    ctMsg.cmd_type = MSG_CTLWM2M_REG;
    ctMsg.reqhandle = reqHandle;
    
    xQueueSend(ctlwm2m_atcmd_handle, &ctMsg, CTLWM2M_MSG_TIMEOUT);

    return CMS_RET_SUCC;
}

CmsRetId ctlwm2m_client_update(UINT32 reqHandle)
{
    CTLWM2M_ATCMD_Q_MSG ctMsg;
    ECOMM_TRACE(UNILOG_CTLWM2M, ctlwm2m_client_update_1, P_INFO, 0, "TO SEND AT+CTM2MUPDATE");

    memset(&ctMsg, 0, sizeof(ctMsg));
    ctMsg.cmd_type = MSG_CTLWM2M_UPDATE;
    ctMsg.reqhandle = reqHandle;
    
    xQueueSend(ctlwm2m_atcmd_handle, &ctMsg, CTLWM2M_MSG_TIMEOUT);

    return CMS_RET_SUCC;
}

CmsRetId ctlwm2m_client_send(UINT32 reqHandle, char* data, UINT8 mode, UINT8 seqNum)
{
    CTLWM2M_ATCMD_Q_MSG ctMsg;
    ECOMM_TRACE(UNILOG_CTLWM2M, ctlwm2m_client_send_1, P_INFO, 0, "TO SEND AT+CTM2MSEND");

    memset(&ctMsg, 0, sizeof(ctMsg));
    ctMsg.cmd_type = MSG_CTLWM2M_SEND;
    ctMsg.reqhandle = reqHandle;
    ctMsg.send_data.mode = mode;
    ctMsg.send_data.seqNum = seqNum;
    ctMsg.send_data.data = data;
    
    xQueueSend(ctlwm2m_atcmd_handle, &ctMsg, CTLWM2M_MSG_TIMEOUT);

    return CMS_RET_SUCC;
}

CmsRetId ctlwm2m_client_dereg(UINT32 reqHandle)
{
    CTLWM2M_ATCMD_Q_MSG ctMsg;
    ECOMM_TRACE(UNILOG_CTLWM2M, ctlwm2m_client_dereg_1, P_INFO, 0, "TO SEND AT+CTM2MDEREG");

    memset(&ctMsg, 0, sizeof(ctMsg));
    ctMsg.cmd_type = MSG_CTLWM2M_DEREG_CLIENT;
    ctMsg.reqhandle = reqHandle;
    
    xQueueSend(ctlwm2m_atcmd_handle, &ctMsg, CTLWM2M_MSG_TIMEOUT);

    return CMS_RET_SUCC;
}

static void ctlwm2m_atcmd_processing(void *argument)
{
    int keepTask = 1;
    UINT16 ret = CTLWM2M_OK;
    int msg_type = 0xff;
    CTLWM2M_ATCMD_Q_MSG ctlwm2mMsg;
    int primSize;
    UINT16 atHandle;
    BOOL hasThread = FALSE;
    ctlwm2m_cnf_msg ctCnfMsg;
    primSize = sizeof(ctCnfMsg);
    memset(&ctCnfMsg, 0, primSize);

    ctiot_funcv1_context_t* pContext;
    pContext=ctiot_funcv1_get_context();

    while(1)
    {
        UINT8 count = 0;
        /* recv msg (block mode) */
        xQueueReceive(ctlwm2m_atcmd_handle, &ctlwm2mMsg, osWaitForever);
        msg_type = ctlwm2mMsg.cmd_type;
        atHandle = ctlwm2mMsg.reqhandle;
        ctCnfMsg.atHandle = atHandle;

        hasThread = FALSE;
        ctiot_funcv1_disable_sleepmode();
        
        while(!pContext->send_thread_run && count < 39 && msg_type != MSG_CTLWM2M_REG){//wait up to 40s
            ECOMM_TRACE(UNILOG_CTLWM2M, ctlwm2m_atcmd_process_0, P_INFO, 1, "wait send thread start count:%d", count);
            osDelay(1000);//wait 1000ms
            count += 1;
        }
        if(count < 39){
            hasThread = TRUE;
        }
        ctiot_funcv1_enable_sleepmode();

        switch(msg_type)
        {
            case MSG_CTLWM2M_REG:
                ECOMM_TRACE(UNILOG_CTLWM2M, ctlwm2m_atcmd_process_1, P_INFO, 2, "TO HANDLE AT+CTM2MREG logstatus(%d)",pContext->loginStatus);
                ret = ctiot_at_reg(pContext);
                if(ret != CTLWM2M_OK){
                    ctCnfMsg.ret = ret;
                    applSendCmsCnf(atHandle, APPL_RET_FAIL, APPL_CTLWM2M, APPL_CT_REG_CNF, primSize, &ctCnfMsg);
                }else{
                    applSendCmsCnf(atHandle, APPL_RET_SUCC, APPL_CTLWM2M, APPL_CT_REG_CNF, primSize, &ctCnfMsg);
                }
                break;
                
            case MSG_CTLWM2M_DEREG_CLIENT:
                ECOMM_TRACE(UNILOG_CTLWM2M, ctlwm2m_atcmd_process_2, P_INFO, 2, "TO HANDLE AT+CTM2MDEREG logstatus(%d)",pContext->loginStatus);
                if(!hasThread){
                    ctCnfMsg.ret = CTIOT_EA_OPERATION_FAILED_NOSESSION;
                    applSendCmsCnf(atHandle, APPL_RET_FAIL, APPL_CTLWM2M, APPL_CT_DEREG_CNF, primSize, &ctCnfMsg);
                    break;
                }
                ret = ctiot_at_dereg(pContext);
                if(ret != CTLWM2M_OK){
                    ctCnfMsg.ret = ret;
                    applSendCmsCnf(atHandle, APPL_RET_FAIL, APPL_CTLWM2M, APPL_CT_DEREG_CNF, primSize, &ctCnfMsg);
                }else{
                    keepTask = 0;
                    osDelay(600);
                    applSendCmsCnf(atHandle, APPL_RET_SUCC, APPL_CTLWM2M, APPL_CT_DEREG_CNF, primSize, &ctCnfMsg);
                }
                break;
            
            case MSG_CTLWM2M_SEND:
                /* send packet */
                ECOMM_TRACE(UNILOG_CTLWM2M, ctlwm2m_atcmd_process_3, P_INFO, 2, "TO HANDLE AT+CTM2MSEND logstatus(%d)",pContext->loginStatus);
                if(!hasThread){
                    ctCnfMsg.ret = CTIOT_EA_OPERATION_FAILED_NOSESSION;
                    applSendCmsCnf(atHandle, APPL_RET_FAIL, APPL_CTLWM2M, APPL_CT_SEND_CNF, primSize, &ctCnfMsg);
                    break;
                }
                ret = ctiot_at_send(pContext,ctlwm2mMsg.send_data.data, (ctiot_funcv1_send_mode_e)ctlwm2mMsg.send_data.mode, ctlwm2mMsg.send_data.seqNum);
                if(ret != CTLWM2M_OK){
                    ctCnfMsg.ret = ret;
                    applSendCmsCnf(atHandle, APPL_RET_FAIL, APPL_CTLWM2M, APPL_CT_SEND_CNF, primSize, &ctCnfMsg);
                }else{
                    applSendCmsCnf(atHandle, APPL_RET_SUCC, APPL_CTLWM2M, APPL_CT_SEND_CNF, primSize, &ctCnfMsg);
                }
                ct_lwm2m_free(ctlwm2mMsg.send_data.data);
                break;
         
            case MSG_CTLWM2M_UPDATE:
                /* send update packet */
                ECOMM_TRACE(UNILOG_CTLWM2M, ctlwm2m_atcmd_process_4, P_INFO, 1, "TO HANDLE AT+CTM2MUPDATE logstatus(%d)",pContext->loginStatus);
                if(!hasThread){
                    ctCnfMsg.ret = CTIOT_EA_OPERATION_FAILED_NOSESSION;
                    applSendCmsCnf(atHandle, APPL_RET_FAIL, APPL_CTLWM2M, APPL_CT_UPDATE_CNF, primSize, &ctCnfMsg);
                    break;
                }
                UINT16 msgId = 0;
                ret = ctiot_at_update_reg(NULL, &msgId, false);
                if(ret != CTLWM2M_OK){
                    ctCnfMsg.ret = ret;
                    applSendCmsCnf(atHandle, APPL_RET_FAIL, APPL_CTLWM2M, APPL_CT_UPDATE_CNF, primSize, &ctCnfMsg);
                }else{
                    applSendCmsCnf(atHandle, APPL_RET_SUCC, APPL_CTLWM2M, APPL_CT_UPDATE_CNF, primSize, &ctCnfMsg);
                }
                break;
        }

        if(keepTask == 0)
        {
            break;
        }
    }
    ECOMM_TRACE(UNILOG_CTLWM2M, ctlwm2m_atcmd_process_5, P_INFO, 0, "ct deregister delete the atcmd process");
    ctlwm2m_atcmd_task_flag = CTLWM2M_TASK_STAT_NONE;
    ctlwm2m_atcmd_task_handle = NULL;
    osThreadExit();
}

static int ctlwm2m_handleAT_task_Init(void)
{
    int ret = CTLWM2M_OK;

    if(ctlwm2m_atcmd_handle == NULL)
    {
        ctlwm2m_atcmd_handle = xQueueCreate(24, sizeof(CTLWM2M_ATCMD_Q_MSG));
    }
    else
    {
        xQueueReset(ctlwm2m_atcmd_handle);
    }

    osThreadAttr_t task_attr;
    memset(&task_attr, 0, sizeof(task_attr));
    task_attr.name = "ctAThdl";
    task_attr.stack_size = CTLWM2M_TASK_STACK_SIZE;
    task_attr.priority = osPriorityNormal;

    ctlwm2m_atcmd_task_handle = osThreadNew(ctlwm2m_atcmd_processing, NULL,&task_attr);
    if(ctlwm2m_atcmd_task_handle == NULL)
    {
        ret = CTLWM2M_TASK_ERR;
    }

    return ret;
}

int ctlwm2m_client_create(void)
{
    ECOMM_TRACE(UNILOG_CTLWM2M, ctlwm2m_client_create_1, P_INFO, 0, "to start ctlwm2m handleAT task");

    osStatus_t result = osMutexAcquire(athdlTaskMutex, osWaitForever);
    
    if(ctlwm2m_atcmd_task_flag == CTLWM2M_TASK_STAT_NONE)
    {
        ctlwm2m_atcmd_task_flag = CTLWM2M_TASK_STAT_CREATE;
        if(ctlwm2m_handleAT_task_Init() != CTLWM2M_OK)
        {
            ECOMM_TRACE(UNILOG_CTLWM2M, ctlwm2m_client_create_0, P_INFO, 0, "ctlwm2m handleAT task create failed");
            return CTLWM2M_TASK_ERR;
        }
    }
    else
    {
        ECOMM_TRACE(UNILOG_CTLWM2M, ctlwm2m_client_create_2, P_INFO, 0, "ctlwm2m handleAT task already start");
    }
    osMutexRelease(athdlTaskMutex);

    return CTLWM2M_OK;
}

CmsRetId ct_sm9cmd_init(UINT32 reqHandle, UINT8 index)
{
    CT_SM9_ATCMD_Q_MSG ctMsg = {0};
    ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9cmd_init_1, P_INFO, 0, "TO SEND AT+CTSSELECTKEY");

    ctMsg.cmd_type = MSG_CTSM9_INIT;
    ctMsg.reqhandle = reqHandle;
    ctMsg.index = index;
    xQueueSend(ct_sm9_atcmd_handle, &ctMsg, CTLWM2M_MSG_TIMEOUT);

    return CMS_RET_SUCC;
}

CmsRetId ct_sm9cmd_enc(UINT32 reqHandle, uint8_t* imei, uint8_t* msg, uint16_t length)
{
    CT_SM9_ATCMD_Q_MSG ctMsg = {0};
    ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9cmd_enc_1, P_INFO, 0, "TO SEND AT+CTSIBCENC");

    ctMsg.cmd_type = MSG_CTSM9_ENC;
    ctMsg.reqhandle = reqHandle;
    ctMsg.param1 = imei;
    ctMsg.param2 = msg;
    ctMsg.length = length;
    xQueueSend(ct_sm9_atcmd_handle, &ctMsg, CTLWM2M_MSG_TIMEOUT);

    return CMS_RET_SUCC;
}

CmsRetId ct_sm9cmd_dec(UINT32 reqHandle, uint8_t* cipher, uint16_t length)
{
    CT_SM9_ATCMD_Q_MSG ctMsg = {0};
    ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9cmd_dec_1, P_INFO, 0, "TO SEND AT+CTSIBCDEC");

    ctMsg.cmd_type = MSG_CTSM9_DEC;
    ctMsg.reqhandle = reqHandle;
    ctMsg.param1 = cipher;
    ctMsg.length = length;
    xQueueSend(ct_sm9_atcmd_handle, &ctMsg, CTLWM2M_MSG_TIMEOUT);

    return CMS_RET_SUCC;
}

CmsRetId ct_sm9cmd_sign(UINT32 reqHandle, uint8_t* msg, uint16_t length)
{
    CT_SM9_ATCMD_Q_MSG ctMsg = {0};
    ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9cmd_sign_1, P_INFO, 0, "TO SEND AT+CTSIBCSIGN");

    ctMsg.cmd_type = MSG_CTSM9_SIGN;
    ctMsg.reqhandle = reqHandle;
    ctMsg.param1 = msg;
    ctMsg.length = length;
    xQueueSend(ct_sm9_atcmd_handle, &ctMsg, CTLWM2M_MSG_TIMEOUT);

    return CMS_RET_SUCC;
}

CmsRetId ct_sm9cmd_verify(UINT32 reqHandle, uint8_t* imei, uint8_t* msgSign, uint16_t msgSignlength,uint8_t* sign, uint16_t signlength)
{
    CT_SM9_ATCMD_Q_MSG ctMsg = {0};
    ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9cmd_verify_1, P_INFO, 0, "TO SEND AT+CTSIBCVERIFY");

    ctMsg.cmd_type = MSG_CTSM9_VERIFY;
    ctMsg.reqhandle = reqHandle;
    ctMsg.param1 = imei;
    ctMsg.param2 = msgSign;
    ctMsg.length = msgSignlength;
    ctMsg.param3 = sign;
    ctMsg.length2 = signlength;
    xQueueSend(ct_sm9_atcmd_handle, &ctMsg, CTLWM2M_MSG_TIMEOUT);

    return CMS_RET_SUCC;
}

CmsRetId ct_sm9cmd_online_getkey(UINT32 reqHandle, UINT8 type, UINT8 index)
{
    CT_SM9_ATCMD_Q_MSG ctMsg = {0};
    ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9cmd_online_getkey_1, P_INFO, 0, "TO SEND AT+CTSIBCREQKEY");

    ctMsg.cmd_type = MSG_CTSM9_ONLINEKEY;
    ctMsg.reqhandle = reqHandle;
    ctMsg.index = index;
    ctMsg.type = type;
    xQueueSend(ct_sm9_atcmd_handle, &ctMsg, CTLWM2M_MSG_TIMEOUT);

    return CMS_RET_SUCC;
}


static void ct_sm9_check_init(BOOL* noInit)
{
    BOOL needInit = FALSE;
    ct_sm9_context_t *itemCxt = NULL;
    if((gSm9ParamStatus&2) == 0)//has initial but sleep or not initial
    {
        itemCxt = gCtSm9Context;
        while(itemCxt != NULL)
        {
            ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9_check_init_0, P_INFO, 1, "index:%d",itemCxt->index);
            if((itemCxt->valid & 8) == 8){//has initial but sleep
                ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9_check_init_1, P_INFO, 1, "find index:%d has init",itemCxt->index);
                needInit = TRUE;
                break;
            }
            itemCxt = itemCxt->next;
        }
        if(!needInit)
            *noInit = TRUE;
    }
    else
    {
        *noInit = FALSE;
    }
    if(needInit){
        ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9_check_init_2, P_INFO, 0, "to initial");
        ct_sm9_init(itemCxt);
    }
        
}

static void ct_sm9_lwm2m_remove_object(lwm2m_object_t *obj)
{
    if (obj->objID == 0) {
       ct_clean_security_object(obj);
       free(obj);
    } else if (obj->objID == 1) {
       ct_clean_server_object(obj);
       free(obj);
    }
}

static void ct_sm9_lwm2m_remove_client()
{
    ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9_lwm2m_remove_client_1, P_INFO, 0, "enter");
    if (ct_sm9_lwm2mclient != NULL) {
        lwm2m_context_t * lwm2mH = ct_sm9_lwm2mclient->context;
        ctiot_funcv1_client_data_t* data = NULL;
        lwm2m_object_t *object = NULL;
        lwm2m_object_t *old_object = NULL;

        // remove lwm2mClientData* data and lwm2mH
        if (lwm2mH) {
            data = (ctiot_funcv1_client_data_t*)lwm2mH->userData;
            if(data){
                object = lwm2mH->objectList;
                while (object != NULL) {
                    old_object = object;
                    object = object->next;
                    ct_sm9_lwm2m_remove_object(old_object);
                }
                ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9_lwm2m_remove_client_2, P_INFO, 0, "to delete all list and close socket");
                lwm2m_close(lwm2mH);
                close(data->sock);
                ct_connection_free(data->connList);
            }
            ct_lwm2m_free(lwm2mH->epub);
        }
        ct_lwm2m_free(ct_sm9_lwm2mclient->clientData);
        ct_lwm2m_free(ct_sm9_lwm2mclient);
        ct_sm9_lwm2mclient = NULL;
        return;
    }
}

void ct_sm9_save_key_get_from_online(uint8_t index, char* imei, uint8_t type, uint16_t keylen, uint8_t* key)
{
    ct_sm9_context_t* listNode = NULL;
    
    listNode = (ct_sm9_context_t*)sm9ListFind((sm9Template_t*)gCtSm9Context, index);
    if(listNode == NULL){
        listNode = insertNewCxt(index);
    }
    if(listNode->imei != NULL){
        free(listNode->imei);
    }
    listNode->imei = ct_lwm2m_strdup(imei);
    ECOMM_STRING(UNILOG_CTLWM2M, ct_sm9_save_key_get_from_online_0, P_INFO, "listNode->imei:%s",(uint8_t*)listNode->imei);
    listNode->paramLen = MAX_SM9_PARAM_SIZE;
    if(listNode->param != NULL){
        free(listNode->param);
    }
    listNode->param = malloc(MAX_SM9_PARAM_SIZE);
    memcpy(listNode->param, parameter, MAX_SM9_PARAM_SIZE);
    listNode->index = index;
    listNode->valid |= 1;
    listNode->ptype = type;
    if(type == 1)
    {
        listNode->valid |= 2;
    }
    else
    {
        listNode->valid |= 4;
    }
    listNode->keyLen = keylen;
    if(listNode->key != NULL){
        free(listNode->key);
    }
    listNode->key = key;
    ctSaveSm9CxtList(gCtSm9Context);
}

static void ct_sm9_getkey_mainloop(void *argument)
{
    ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9_getkey_mainloop_1, P_INFO, 0, "lwm2mMainLoop enter !!!");
    ctlwm2m_cnf_msg cnfMsg;
    int primSize = sizeof(cnfMsg);
    INT32 result;
    fd_set readfds;
    struct timeval tv;
    ctiot_funcv1_client_data_t * data = NULL;
    ct_sm9_cnf_msg ctCnfMsg={0};
    ctiot_funcv1_disable_sleepmode();
    while (ct_sm9_online_getkey_task_open)
    {

        tv.tv_sec = 1;
        tv.tv_usec = 0;

        /*
         * This function does two things:
         *  - first it does the work needed by liblwm2m (eg. (re)sending some packets).
         *  - Secondly it adjusts the timeout value (default 60s) depending on the state of the transaction
         *    (eg. retransmission) and the time between the next operation
         */

        result = lwm2m_step(ct_sm9_lwm2mclient->context, (time_t*)&(tv.tv_sec));

        if (result == COAP_BS_GETKEY_FINISHED)
        {
            uint8_t ret = 0;
            uint8_t* key = NULL;
            uint16_t keyLen = 0;
            //char* keyStr = NULL;
            ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9_getkey_mainloop_2_0, P_INFO, 2, "bootstrap finished.secretKeyLen=%d,type=%d", ct_sm9_lwm2mclient->context->secretKeyLen,ct_sm9_lwm2mclient->type);
            if(ct_sm9_lwm2mclient->context->secretKeyLen != 0)
            {
                if(ct_sm9_lwm2mclient->type == 1){
                    key = malloc(MAX_SM9_KEY_SIZE);
                    keyLen = MAX_SM9_KEY_SIZE;
                }else{
                    key = malloc(MAX_SM9_SIGNKEY_SIZE);
                    keyLen = MAX_SM9_SIGNKEY_SIZE;
                }
                ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9_getkey_mainloop_2_1, P_INFO, 2, "pubKey[0]=%x,pubKey[0]=%x", ct_sm9_lwm2mclient->pubKey[0],ct_sm9_lwm2mclient->pubKey[1]);
                ret = ct_sm2_key_dec(ct_sm9_lwm2mclient->priKey, ct_sm9_lwm2mclient->pubKey, ct_sm9_lwm2mclient->context->secretKey, ct_sm9_lwm2mclient->context->secretKeyLen, key, &keyLen);
                if(ret == 0){
                    ECOMM_DUMP(UNILOG_CTLWM2M, ct_sm9_getkey_mainloop_3_1, P_INFO, "key:", keyLen, key);
                    ct_sm9_save_key_get_from_online(ct_sm9_lwm2mclient->index, ct_sm9_lwm2mclient->context->endpointName, ct_sm9_lwm2mclient->type,keyLen,key);
                    applSendCmsCnf(ct_sm9_lwm2mclient->reqHandle, APPL_RET_SUCC, APPL_CTLWM2M, APPL_CT_SM9_ONLINEKEY_CNF, 0, NULL);
                }else{
                    ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9_getkey_mainloop_4_1, P_INFO, 1, "dec key fail ret=%d", ret);
                    free(key);
                    ctCnfMsg.ret = CTIOT_SM9_GETONLINE_FAIL;
                    applSendCmsCnf(ct_sm9_lwm2mclient->reqHandle, APPL_RET_FAIL, APPL_CTLWM2M, APPL_CT_SM9_ONLINEKEY_CNF, primSize, &ctCnfMsg);
                }
                free(ct_sm9_lwm2mclient->context->secretKey);
            }
            else
            {
                ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9_getkey_mainloop_5, P_INFO, 0, "bootstrap fail to get key");
                ctCnfMsg.ret = CTIOT_SM9_GETONLINE_FAIL;
                applSendCmsCnf(ct_sm9_lwm2mclient->reqHandle, APPL_RET_FAIL, APPL_CTLWM2M, APPL_CT_SM9_ONLINEKEY_CNF, primSize, &ctCnfMsg);
            }
            free(ct_sm9_lwm2mclient->priKey);
            free(ct_sm9_lwm2mclient->pubKey);
            ct_sm9_lwm2m_remove_client();
            ct_sm9_online_getkey_task_open = false;
            break;
        }
        else if(result == COAP_BS_GETKEY_FAILED)
        {
            ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9_getkey_mainloop_5_1, P_INFO, 0, "bootstrap fail server no answer");
            ctCnfMsg.ret = CTIOT_SM9_GETONLINE_FAIL;
            applSendCmsCnf(ct_sm9_lwm2mclient->reqHandle, APPL_RET_FAIL, APPL_CTLWM2M, APPL_CT_SM9_ONLINEKEY_CNF, primSize, &ctCnfMsg);
            free(ct_sm9_lwm2mclient->priKey);
            free(ct_sm9_lwm2mclient->pubKey);
            ct_sm9_lwm2m_remove_client();
            ct_sm9_online_getkey_task_open = false;
            break;
        }

        data = (ctiot_funcv1_client_data_t*)ct_sm9_lwm2mclient->clientData;

        FD_ZERO(&readfds);
        FD_SET(data->sock, &readfds);

        /*
         * This part will set up an interruption until an event happen on SDTIN or the socket until "tv" timed out (set
         * with the precedent function)
         */
        result = select(FD_SETSIZE, &readfds, NULL, NULL, &tv);

        if (result < 0)
        {
            if (errno != EINTR)
            {
                ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9_getkey_mainloop_6, P_INFO, 1, "Error in select(): %d ", errno);
            }
        }
        else if (result > 0)
        {
            UINT8* buffer = (UINT8*)malloc(CTIOT_MAX_PACKET_SIZE);
            memset(buffer, 0, CTIOT_MAX_PACKET_SIZE);
            INT32 numBytes;
            ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9_getkey_mainloop_7, P_INFO, 0, "select return >0");

            /*
             * If an event happens on the socket
             */
            if (FD_ISSET(data->sock, &readfds))
            {
                struct sockaddr_storage addr;
                socklen_t addrLen;

                addrLen = sizeof(addr);

                /*
                 * We retrieve the data received
                 */
                numBytes = recvfrom(data->sock, buffer, CTIOT_MAX_PACKET_SIZE, 0, (struct sockaddr *)&addr, &addrLen);

                if (0 > numBytes)
                {
                    ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9_getkey_mainloop_8, P_INFO, 1, "Error in recvfrom(): %d ", errno);
                }
                else if (0 < numBytes)
                {
                    CHAR s[INET6_ADDRSTRLEN];

                    mbedtls_connection_t * connP;
                    if (AF_INET == addr.ss_family)
                    {
                        struct sockaddr_in *saddr = (struct sockaddr_in *)&addr;
                        ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9_getkey_mainloop_9, P_INFO, 1, "AF_INET saddr = %x", (INT32)saddr->sin_addr.s_addr);

                        inet_ntop(saddr->sin_family, &saddr->sin_addr, s, INET6_ADDRSTRLEN);
                    }
                    else if (AF_INET6 == addr.ss_family)
                    {
                        struct sockaddr_in6 *saddr = (struct sockaddr_in6 *)&addr;
                        inet_ntop(saddr->sin6_family, &saddr->sin6_addr, s, INET6_ADDRSTRLEN);
                    }
                    ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9_getkey_mainloop_a, P_INFO, 1, "%d bytes received", numBytes);

                    connP = ct_connection_find(data->connList, &addr, addrLen);

                    if (connP != NULL)
                    {
                        /*
                         * Let liblwm2m respond to the query depending on the context
                         */
                        lwm2m_handle_packet(ct_sm9_lwm2mclient->context, buffer, numBytes, connP);
                    }
                    else
                    {
                        ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9_getkey_mainloop_c, P_INFO, 0, "no find connP can't handle recv data!!!");
                    }
                }else{
                    ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9_getkey_mainloop_d, P_INFO, 0, "socket closed!!!");
                }
            }
            free(buffer);
        }else{
            ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9_getkey_mainloop_e, P_INFO, 0, "select return 0");
        }
    }
    ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9_getkey_mainloop_f, P_INFO, 0, "exit getkey task");
    ctiot_funcv1_enable_sleepmode();

    thread_exit(NULL);

    return;
}

/*
static CHAR * lwm2mGetServerUri(lwm2m_object_t * objectP, UINT16 secObjInstID)
{
    security_instance_t * targetP = (security_instance_t *)LWM2M_LIST_FIND(objectP->instanceList, secObjInstID);

    if (NULL != targetP)
    {
        return ct_lwm2m_strdup(targetP->uri);
    }

    return NULL;
}

static void * ct_sm9_lwm2m_connect_server(UINT16 secObjInstID, void * userData)
{
    ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9_lwm2m_connect_server_1, P_INFO, 0, "enter");
    lwm2mClientData * dataP;
    lwm2m_list_t * instance;
    dtls_connection_t * newConnP = NULL;
    dataP = (lwm2mClientData *)userData;
    lwm2m_object_t  * securityObj = dataP->securityObject;
    uint8_t i = 0;

    instance = LWM2M_LIST_FIND(dataP->securityObject->instanceList, secObjInstID);
    if (instance == NULL) return NULL;

    newConnP = connection_create(dataP->connList, dataP->socket, securityObj, instance->id, dataP->lwm2mCxt, dataP->addressFamily);
    if (newConnP == NULL)
    {
        ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9_lwm2m_connect_server_2, P_INFO, 0, "Connection create failed.");
        return NULL;
    }

    ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9_lwm2m_connect_server_3, P_INFO, 0, "Connection create success.");

    dataP->connList = newConnP;
    return (void *)newConnP;
}
*/
static char* ct_sm9_lwm2m_get_secret_key(UINT16 secObjInstID, void * userData, int* keyLen)
{
    ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9_lwm2m_get_secret_key_1, P_INFO, 0, "enter");
    ctiot_funcv1_client_data_t * dataP;
    lwm2m_list_t * instance;
    dataP = (ctiot_funcv1_client_data_t *)userData;
    lwm2m_object_t  * securityObj = dataP->securityObjP;

    instance = LWM2M_LIST_FIND(dataP->securityObjP->instanceList, secObjInstID);
    if (instance == NULL) return NULL;

    char * key;
    key = ct_security_get_secret_key(securityObj, instance->id, keyLen);
    return key;
}
/*
static void ct_sm9_lwm2m_close_connection(void * sessionH, void * userData)
{
    lwm2mClientData * dataP;
    mbedtls_connection_t * targetP;

    dataP = (lwm2mClientData *)userData;
    targetP = (mbedtls_connection_t *)sessionH;

    if (targetP == dataP->connList)
    {
        dataP->connList = targetP->next;
        ct_lwm2m_free(targetP);
    }
    else
    {
        mbedtls_connection_t * parentP;

        parentP = dataP->connList;
        while (parentP != NULL && parentP->next != targetP)
        {
            parentP = parentP->next;
        }
        if (parentP != NULL)
        {
            parentP->next = targetP->next;
            ct_lwm2m_free(targetP);
        }
    }
}
*/

static int ct_sm9_lwm2m_create_client(char* epub)
{
    CHAR enderpoint[20] = {0};
    ctiot_funcv1_client_data_t *data = NULL;
    ct_sm9_lwm2mclient = (sm9Lwm2mlientContext*)malloc(sizeof(sm9Lwm2mlientContext));
    ct_sm9_lwm2mclient->clientData = (ctiot_funcv1_client_data_t*)malloc(sizeof(ctiot_funcv1_client_data_t));
    data  = ct_sm9_lwm2mclient->clientData;
    lwm2m_context_t* lwm2m_cxt = NULL;

    memset(data, 0, sizeof(ctiot_funcv1_client_data_t));
    data->addressFamily = AF_INET;
    data->sock = ct_create_socket("56831", data->addressFamily);
    ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9_lwm2m_create_client_1, P_INFO, 0, "get objects like security, server");
    CHAR serverUri[50] = {0};
    INT32 serverId = 123;
    strcpy(serverUri, "coap://180.106.148.146:5683");
    ct_sm9_objArray[0] = ct_get_security_object(serverId, serverUri, NULL, NULL, 0, true);
    if (NULL == ct_sm9_objArray[0])
    {
        return -1;
    }
    data->securityObjP = ct_sm9_objArray[0];

    ct_sm9_objArray[1] = ct_get_server_object(serverId, "U", 86400, FALSE);
    if (NULL == ct_sm9_objArray[1])
    {
        return -1;
    }
    data->serverObject = ct_sm9_objArray[1];

    lwm2m_cxt = lwm2m_init(data);
    lwm2m_cxt->ctGetKeyOnline = TRUE;

    appGetImeiNumSync(enderpoint);

    lwm2m_cxt->ctGetKeyOnline = true;
    lwm2m_cxt->epub = epub;
    lwm2m_cxt->getSecrityKeyCallback = ct_sm9_lwm2m_get_secret_key;
    lwm2m_configure(lwm2m_cxt, enderpoint, NULL, NULL, 2, ct_sm9_objArray);
    ct_sm9_lwm2mclient->context = lwm2m_cxt;

    return 0;
}

static void ct_sm9_online_getkey_task_create()
{
    if(!ct_sm9_online_getkey_task_open)
    {
        ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9_online_getkey_task_create_1, P_INFO, 0, "to start online getkey task");
        ct_sm9_online_getkey_task_open = TRUE;
        
        osThreadAttr_t task_attr;
        memset(&task_attr, 0, sizeof(task_attr));
        task_attr.name = "sm9getkey";
        task_attr.stack_size = CT_SM9_GETKEY_TASK_STACK_SIZE;
        task_attr.priority = osPriorityBelowNormal7;
        
        osThreadNew(ct_sm9_getkey_mainloop, NULL,&task_attr);
    }
    else
    {
        ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9_online_getkey_task_create_2, P_INFO, 0, "online getkey task already start");
    }

}

static uint8_t ct_sm9_get_key(uint8_t type, uint8_t index, uint16_t athandle)
{
    uint8_t ret = 0;
    uint8_t* pkey = NULL;
    uint8_t* skey = NULL;
    char* pkeyStr = NULL;
    pkey = malloc(64);
    skey = malloc(32);
    ret = ct_sm2_key_gen(pkey, skey);
    if(ret != 0){
        goto genkeyfail;
    }else{
        pkeyStr = (char*)malloc(65*2+1);//free after bootstrap request has assembled
        if(type == 1){
            pkeyStr[0] = '0';
            pkeyStr[1] = '4';
        }else{
            pkeyStr[0] = '1';
            pkeyStr[1] = '4';
        }
        cmsHexToHexStr(&(pkeyStr[2]), 64*2+1, pkey, 64);
        ECOMM_DUMP(UNILOG_CTLWM2M, ct_sm9_get_key_1, P_INFO, "skey:", 32, skey);
    }
    if(ct_sm9_lwm2m_create_client(pkeyStr) == 0){
        ct_sm9_lwm2mclient->reqHandle = athandle;
        ct_sm9_lwm2mclient->pubKey = pkey;
        ct_sm9_lwm2mclient->priKey = skey;
        ct_sm9_lwm2mclient->index = index;
        ct_sm9_lwm2mclient->type = type;
        ct_sm9_online_getkey_task_create();
        goto exit;
    }else{
        ret = CTIOT_SM9_GETONLINE_FAIL;
        ct_sm9_lwm2m_remove_client();
        goto createclientfail;
    }
createclientfail:
    free(pkeyStr);
genkeyfail:
    free(pkey);
    free(skey);
exit:
    return ret;
}

static void ct_sm9_atcmd_processing(void *argument)
{
    UINT8 outTask = 0; 
    UINT8 ret = 0;
    int msg_type = 0xff;
    CT_SM9_ATCMD_Q_MSG sm9Msg;
    int primSize;
    UINT16 atHandle;
    ct_sm9_context_t *listNode = NULL;
    ct_sm9_context_t *itemCxt = NULL;
    BOOL noInit = FALSE;
    UINT8 cipher[512+97] = {0};
    UINT16 cipherlen = 128;
    CHAR* sm9Str = NULL;
    UINT8* plain = NULL;
    UINT16 plainLen = 0;
    ct_sm9_cnf_msg ctCnfMsg={0};
    primSize = sizeof(ctCnfMsg);

    while(1)
    {
        /* recv msg (block mode) */
        xQueueReceive(ct_sm9_atcmd_handle, &sm9Msg, osWaitForever);
        msg_type = sm9Msg.cmd_type;
        atHandle = sm9Msg.reqhandle;
        
        while((gSm9ParamStatus&1) == 0)
        {
            ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9_atcmd_processing_0, P_INFO, 0, "wait status ready");
            usleep(300*1000);
        }

        switch(msg_type)
        {
            case MSG_CTSM9_INIT:
                ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9_atcmd_processing_1, P_INFO, 1, "TO HANDLE AT+CTSSELECTKEY(%d)",sm9Msg.index);
                listNode = (ct_sm9_context_t*)sm9ListFind((sm9Template_t*)gCtSm9Context, sm9Msg.index);
                if(listNode == NULL)
                {
                    ctCnfMsg.ret = CTIOT_SM9_NO_SUCH_INDEX_ERROR;
                    applSendCmsCnf(atHandle, APPL_RET_FAIL, APPL_CTLWM2M, APPL_CT_SM9_INIT_CNF, primSize, &ctCnfMsg);
                    break;
                }
                ret = ct_sm9_init(listNode);
                if(ret != 0)
                {
                    ctCnfMsg.ret = CTIOT_SM9_INIT_FAIL;
                    applSendCmsCnf(atHandle, APPL_RET_FAIL, APPL_CTLWM2M, APPL_CT_SM9_INIT_CNF, primSize, &ctCnfMsg);
                }
                else
                {
                    gSm9ParamStatus |= 2;
                    listNode->valid |= 8;
                    itemCxt = gCtSm9Context;
                    while(itemCxt != NULL)
                    {
                        if(itemCxt->index != sm9Msg.index){//zero other item's inital bit
                            itemCxt->valid &= ~8;
                            ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9_atcmd_processing_1_1, P_INFO, 2, "clear index(%d) valid(%x)",itemCxt->index,itemCxt->valid);
                        }
                        itemCxt = itemCxt->next;
                    }
                    ctSaveSm9CxtList(gCtSm9Context);
                    applSendCmsCnf(atHandle, APPL_RET_SUCC, APPL_CTLWM2M, APPL_CT_SM9_INIT_CNF, primSize, &ctCnfMsg);
                }
                break;
                
            case MSG_CTSM9_ENC:
                ct_sm9_check_init(&noInit);
                if(noInit){
                    ctCnfMsg.ret = CTIOT_SM9_N0_INIT;
                    applSendCmsCnf(atHandle, APPL_RET_FAIL, APPL_CTLWM2M, APPL_CT_SM9_ENC_CNF, primSize, &ctCnfMsg);
                    break;
                }
                ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9_atcmd_processing_2, P_INFO, 0, "to enc");
                ret = ct_sm9_enc(sm9Msg.param1, sm9Msg.param2, sm9Msg.length, cipher, &cipherlen);
                if(ret != 0){
                    ctCnfMsg.ret = CTIOT_SM9_ENC_FAIL;
                    applSendCmsCnf(atHandle, APPL_RET_FAIL, APPL_CTLWM2M, APPL_CT_SM9_ENC_CNF, primSize, &ctCnfMsg);
                    break;
                }
                sm9Str = malloc(cipherlen*2+1);
                cmsHexToHexStr(sm9Str, cipherlen*2+1, cipher, cipherlen);
                ctCnfMsg.len = cipherlen;
                ctCnfMsg.rsp = sm9Str;
                applSendCmsCnf(atHandle, APPL_RET_SUCC, APPL_CTLWM2M, APPL_CT_SM9_ENC_CNF, primSize, &ctCnfMsg);
                break;
            
            case MSG_CTSM9_DEC:
                ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9_atcmd_processing_3, P_INFO, 0, "TO HANDLE AT+CTSICDEC");
                ct_sm9_check_init(&noInit);
                if(noInit){
                    ctCnfMsg.ret = CTIOT_SM9_N0_INIT;
                    applSendCmsCnf(atHandle, APPL_RET_FAIL, APPL_CTLWM2M, APPL_CT_SM9_DEC_CNF, primSize, &ctCnfMsg);
                    break;
                }
                plain = malloc(sm9Msg.length);
                ret = ct_sm9_dec(sm9Msg.param1, sm9Msg.length, plain, &plainLen);
                if(ret != 0){
                    ctCnfMsg.ret = CTIOT_SM9_DEC_FAIL;
                    applSendCmsCnf(atHandle, APPL_RET_FAIL, APPL_CTLWM2M, APPL_CT_SM9_DEC_CNF, primSize, &ctCnfMsg);
                    break;
                }
                sm9Str = malloc(plainLen*2+1);
                cmsHexToHexStr(sm9Str, plainLen*2+1, plain, plainLen);
                ctCnfMsg.len = plainLen;
                ctCnfMsg.rsp = sm9Str;
                applSendCmsCnf(atHandle, APPL_RET_SUCC, APPL_CTLWM2M, APPL_CT_SM9_DEC_CNF, primSize, &ctCnfMsg);
                free(plain);
                outTask = 1;
                break;
         
            case MSG_CTSM9_SIGN:
                ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9_atcmd_processing_4, P_INFO, 0, "TO HANDLE AT+CTSICSIGN");
                ct_sm9_check_init(&noInit);
                if(noInit){
                    ctCnfMsg.ret = CTIOT_SM9_N0_INIT;
                    applSendCmsCnf(atHandle, APPL_RET_FAIL, APPL_CTLWM2M, APPL_CT_SM9_SIGN_CNF, primSize, &ctCnfMsg);
                    break;
                }
                ret = ct_sm9_sign(sm9Msg.param1, sm9Msg.length, cipher, &cipherlen);
                if(ret != 0){
                    ctCnfMsg.ret = CTIOT_SM9_SIGN_FAIL;
                    applSendCmsCnf(atHandle, APPL_RET_FAIL, APPL_CTLWM2M, APPL_CT_SM9_SIGN_CNF, primSize, &ctCnfMsg);
                    break;
                }
                sm9Str = malloc(cipherlen*2+1);
                cmsHexToHexStr(sm9Str, cipherlen*2+1, cipher, cipherlen);
                ctCnfMsg.len = cipherlen;
                ctCnfMsg.rsp = sm9Str;
                applSendCmsCnf(atHandle, APPL_RET_SUCC, APPL_CTLWM2M, APPL_CT_SM9_SIGN_CNF, primSize, &ctCnfMsg);
                break;

            case MSG_CTSM9_VERIFY:
                ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9_atcmd_processing_5, P_INFO, 0, "TO HANDLE AT+CTSICVERIFY");
                ct_sm9_check_init(&noInit);
                if(noInit){
                    ctCnfMsg.ret = CTIOT_SM9_N0_INIT;
                    applSendCmsCnf(atHandle, APPL_RET_FAIL, APPL_CTLWM2M, APPL_CT_SM9_VERI_CNF, primSize, &ctCnfMsg);
                    break;
                }
                ret = ct_sm9_verify(sm9Msg.param1, sm9Msg.param2, sm9Msg.length, sm9Msg.param3, sm9Msg.length2);
                if(ret != 0){
                    ctCnfMsg.ret = CTIOT_SM9_VERIFY_FAIL;
                    applSendCmsCnf(atHandle, APPL_RET_FAIL, APPL_CTLWM2M, APPL_CT_SM9_VERI_CNF, primSize, &ctCnfMsg);
                    break;
                }else{
                    applSendCmsCnf(atHandle, APPL_RET_SUCC, APPL_CTLWM2M, APPL_CT_SM9_VERI_CNF, primSize, &ctCnfMsg);
                }
                outTask = 1;
                break;

            case MSG_CTSM9_ONLINEKEY:
                ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9_atcmd_processing_6, P_INFO, 0, "TO HANDLE AT+CTSIBCREQKEY");
                ret = ct_sm9_get_key(sm9Msg.type, sm9Msg.index, atHandle);
                if(ret != 0){
                    ctCnfMsg.ret = CTIOT_SM9_GETONLINE_FAIL;
                    applSendCmsCnf(atHandle, APPL_RET_FAIL, APPL_CTLWM2M, APPL_CT_SM9_ONLINEKEY_CNF, primSize, &ctCnfMsg);
                }
                outTask = 1;
        }

        if(sm9Msg.param1 != NULL){
            free(sm9Msg.param1);
        }
        if(sm9Msg.param2 != NULL){
            free(sm9Msg.param2);
        }
        if(sm9Msg.param3 != NULL){
            free(sm9Msg.param3);
        }
        if(outTask == 1){
            ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9_atcmd_processing_a, P_INFO, 0, "quit task");
            break;
        }
    }
    ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9_atcmd_processing_b, P_INFO, 0, "task exit");
    ct_sm9_atcmd_task_open = FALSE;
    osThreadExit();
}

int8_t ctRestoreSm9CxtList(ct_sm9_context_t** ctSm9Cxt)
{
    OSAFILE fp = PNULL;
    uint32_t  readCount = 0;
    int i = 0;
    sm9NvmHeader    nvmHdr;   //4 bytes
    ct_sm9_retent_t *cxtList = NULL;
    ct_sm9_context_t *contextP = NULL;

    EC_ASSERT(ctSm9Cxt!=NULL,0,0,0);

    /*
     * open the NVM file
    */
    fp = OsaFopen(CT_SM9_CXTLIST_FILE, "rb");   //read only
    if (fp == PNULL)
    {
        ECOMM_TRACE(UNILOG_CTLWM2M, ctRestoreSm9CxtList_0_1, P_INFO, 0, "can't open NVM: 'ctsm9cxt.nvm', restore list fail");
        return -1;
    }
    /*
     * read the file header
    */
    readCount = OsaFread(&nvmHdr, sizeof(sm9NvmHeader), 1, fp);
    if(readCount != 1)
    {
        ECOMM_TRACE(UNILOG_CTLWM2M, ctRestoreSm9CxtList_0_2, P_INFO, 0, "can't read header, restore list fail");
        OsaFclose(fp);
        return -2;
    }
    else
    {
        ECOMM_TRACE(UNILOG_CTLWM2M, ctRestoreSm9CxtList_1_0, P_INFO, 2, "itemNumber=%d, version=%d",nvmHdr.itemNumber,nvmHdr.version);
        if(nvmHdr.version < 2){
            ECOMM_TRACE(UNILOG_CTLWM2M, ctRestoreSm9CxtList_1_4, P_INFO, 0, "version old abandon old key");
            OsaFclose(fp);
            return -3;
        }
        if(nvmHdr.itemNumber == 0){
            ECOMM_TRACE(UNILOG_CTLWM2M, ctRestoreSm9CxtList_1_5, P_INFO, 0, "nvmHdr.itemNumber = 0");
            OsaFclose(fp);
            return -4;
        }
            
        cxtList = (ct_sm9_retent_t *)malloc(nvmHdr.itemNumber * sizeof(ct_sm9_retent_t));
        memset(cxtList, 0, nvmHdr.itemNumber * sizeof(ct_sm9_retent_t));
        /*
         * read the file body
        */
        readCount = OsaFread(cxtList, sizeof(ct_sm9_retent_t), nvmHdr.itemNumber, fp);

        if (readCount != nvmHdr.itemNumber)
        {
            ECOMM_TRACE(UNILOG_CTLWM2M, ctRestoreSm9CxtList_0_3, P_INFO, 1, "readCount = %d mismatch",readCount);
            OsaFclose(fp);
            free(cxtList);
            return -3;
        }
        OsaFclose(fp);
        
        do
        {
            ECOMM_TRACE(UNILOG_CTLWM2M, ctRestoreSm9CxtList_1_11, P_INFO, 3, "nv %d item's index is %d,type is %d",i, cxtList[i].index, cxtList[i].ptype);
            contextP = malloc(sizeof(ct_sm9_context_t));
            memset(contextP, 0, sizeof(ct_sm9_context_t));
            contextP->index = cxtList[i].index;
            contextP->ptype = cxtList[i].ptype;
            if(cxtList[i].bInitial == 1){
                ECOMM_TRACE(UNILOG_CTLWM2M, ctRestoreSm9CxtList_1_2, P_INFO, 0, "this params has initial");
                contextP->valid |= 8;
            }
            contextP->imei = malloc(16);
            strcpy(contextP->imei,  cxtList[i].imei);
            ECOMM_STRING(UNILOG_CTLWM2M, ctRestoreSm9CxtList_1_3, P_INFO, "this params's imei:%s",(uint8_t*)contextP->imei);
            if(cxtList[i].paramLen != 0){
                contextP->paramLen = cxtList[i].paramLen;
                contextP->param = malloc(contextP->paramLen);
                memcpy(contextP->param, cxtList[i].param, cxtList[i].paramLen);
                contextP->valid |= 1;
            }
            if(cxtList[i].keyLen != 0){
                contextP->keyLen = cxtList[i].keyLen;
                contextP->key = malloc(contextP->keyLen);
                memcpy(contextP->key, cxtList[i].key, cxtList[i].keyLen);
                if(contextP->ptype == 1)
                    contextP->valid |= 2;
                else
                    contextP->valid |= 4;
            }
            if(*ctSm9Cxt == NULL){
                contextP->next = NULL;
                *ctSm9Cxt = contextP;
            }else{
                contextP->next = *ctSm9Cxt;
                *ctSm9Cxt = contextP;
            }
            i++;
        }while(i<nvmHdr.itemNumber);
        return 0;
    }
}

void ctSaveSm9CxtList(ct_sm9_context_t* ctSm9Cxt)
{
    OSAFILE fp = PNULL;
    uint32_t  writeCount = 0;
    sm9NvmHeader nvmHdr;   //4 bytes
    ct_sm9_retent_t saveItem = {0};
    /*
     * open the NVM file
    */
    fp = OsaFopen(CT_SM9_CXTLIST_FILE, "wb");   //read & write
    if (fp == PNULL)
    {
        ECOMM_TRACE(UNILOG_CTLWM2M, ctSaveSm9CxtList_0_1, P_INFO, 0, "can't open/create NVM: ctsm9cxt.nvm, save NVM failed");
        return;
    }

    /*
     * write the header
    */
    nvmHdr.version        = 2;
    nvmHdr.itemNumber     = sm9ListSize((sm9Template_t*)ctSm9Cxt);
    nvmHdr.fileBodySize   = sizeof(ct_sm9_context_t) * nvmHdr.itemNumber;

    writeCount = OsaFwrite(&nvmHdr, sizeof(sm9NvmHeader), 1, fp);
    if (writeCount != 1)
    {
        ECOMM_TRACE(UNILOG_CTLWM2M, ctSaveSm9CxtList_0_2, P_INFO, 0, "ctsm9cxt.nvm, write the file header failed");

        OsaFclose(fp);
        return;
    }

    /*
     * write the file body
    */
    ct_sm9_context_t *listNode = ctSm9Cxt;
    while(listNode)
    {
        memset(&saveItem,0,sizeof(ct_sm9_retent_t));
        saveItem.index = listNode->index;
        saveItem.ptype = listNode->ptype;
        if((listNode->valid & 8) == 8){
            saveItem.bInitial = 1;
            ECOMM_TRACE(UNILOG_CTLWM2M, ctSaveSm9CxtList_1_2, P_INFO, 0, "this params has initial");
        }
        strcpy(saveItem.imei, listNode->imei);
        ECOMM_STRING(UNILOG_CTLWM2M, ctSaveSm9CxtList_1_3, P_INFO, "this params's imei:%s",(uint8_t*)saveItem.imei);
        if((listNode->valid & 1) == 1){
            memcpy(saveItem.param, listNode->param, listNode->paramLen);
            saveItem.paramLen = listNode->paramLen;
        }
        if(((listNode->valid & 2) == 2) || ((listNode->valid & 4) == 4)){
            ECOMM_TRACE(UNILOG_CTLWM2M, ctSaveSm9CxtList_1_4, P_INFO, 0, "has encryptkey or signkey");
            memcpy(saveItem.key, listNode->key, listNode->keyLen);
            saveItem.keyLen = listNode->keyLen;
        }
        writeCount = OsaFwrite(&saveItem, sizeof(ct_sm9_retent_t), 1, fp);
        if (writeCount != 1)
        {
            ECOMM_TRACE(UNILOG_CTLWM2M, ctSaveSm9CxtList_0_3, P_INFO, 0, "ctsm9cxt.nvm, write the file body failed");
            OsaFclose(fp);
            return;
        }
        ECOMM_TRACE(UNILOG_CTLWM2M, ctSaveSm9CxtList_1, P_INFO, 1, "save the cxtId:%d", listNode->index);
        listNode = listNode->next;
    }

    OsaFclose(fp);
    return;
}

void ctCleanSm9CxtList()
{
    OsaFremove(CT_SM9_CXTLIST_FILE);
}

void ct_sm9_task_create()
{
    if(!ct_sm9_atcmd_task_open)
    {
        ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9_task_create_1, P_INFO, 0, "to start sm9 handleAT task");
        ct_sm9_atcmd_task_open = TRUE;
        if(ct_sm9_atcmd_handle == NULL)
        {
            ct_sm9_atcmd_handle = xQueueCreate(4, sizeof(CT_SM9_ATCMD_Q_MSG));
        }
        else
        {
            xQueueReset(ct_sm9_atcmd_handle);
        }
        
        osThreadAttr_t task_attr;
        memset(&task_attr, 0, sizeof(task_attr));
        task_attr.name = "sm9task";
        task_attr.stack_size = CT_SM9_TASK_STACK_SIZE;
        task_attr.priority = osPriorityNormal;
        
        osThreadNew(ct_sm9_atcmd_processing, NULL,&task_attr);
    }
    else
    {
        ECOMM_TRACE(UNILOG_CTLWM2M, ct_sm9_task_create_2, P_INFO, 0, "sm9 handleAT task already start");
    }

}




