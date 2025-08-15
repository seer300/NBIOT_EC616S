/******************************************************************************

*(C) Copyright 2018 EIGENCOMM International Ltd.

* All Rights Reserved

******************************************************************************
*  Filename: at_lwm2m_task.h
*
*  Description: Process LWM2M client related AT commands
*
*  History:
*
*  Notes:
*
******************************************************************************/
#ifndef _AT_CTLWM2M_TASK_H
#define _AT_CTLWM2M_TASK_H

#include "cms_api.h"
#include "ec_ctlwm2m_api.h"
//for sm9
#include "liblwm2m.h"


#ifdef WITH_MBEDTLS
#define CTLWM2M_TASK_STACK_SIZE   4608
#else
#define CTLWM2M_TASK_STACK_SIZE   2048
#endif
#define CTLWM2M_MSG_TIMEOUT 500

#define CT_SM9_TASK_STACK_SIZE   3584

#define CT_SM9_GETKEY_TASK_STACK_SIZE   3072

enum CTLWM2M_RC
{
    CTLWM2M_OK = 0,
    CTLWM2M_TASK_ERR
};

enum CTLWM2M_MSG_CMD
{
    MSG_CTLWM2M_DEREG_CLIENT, 
    MSG_CTLWM2M_SEND, 
    MSG_CTLWM2M_UPDATE, 
    MSG_CTLWM2M_REG, 
    MSG_CTSM9_INIT,
    MSG_CTSM9_ENC,
    MSG_CTSM9_DEC,
    MSG_CTSM9_SIGN,
    MSG_CTSM9_VERIFY,
    MSG_CTSM9_ONLINEKEY
};

enum CTLWM2M_TASK_STATUS
{
    CTLWM2M_TASK_STAT_NONE, 
    CTLWM2M_TASK_STAT_CREATE
};

typedef struct
{
	UINT8 mode;
    UINT8 seqNum;
    CHAR *data;
}CTLWM2M_SEND_DATA_STRUCT;

typedef struct
{
    BOOL  update;
	UINT8 bindingMode;
}CTLWM2M_UPDATE_STRUCT;

typedef struct
{
    uint8_t cmd_type;
    UINT16 reqhandle;
    CTLWM2M_SEND_DATA_STRUCT send_data;
}CTLWM2M_ATCMD_Q_MSG;

typedef struct
{
	int ret;
	int atHandle;
}ctlwm2m_cnf_msg;

typedef struct
{
    uint8_t cmd_type;
    UINT16 reqhandle;
    uint8_t index;
    UINT16 length;
    UINT16 length2;
    uint8_t* param1;
    uint8_t* param2;
    uint8_t* param3;
    uint8_t type;
}CT_SM9_ATCMD_Q_MSG;

typedef struct
{
	uint8_t ret;
	uint16_t len;
    char* rsp;
}ct_sm9_cnf_msg;

typedef struct {
    UINT16 reqHandle;
    uint8_t index;
    uint8_t type;
    uint8_t* pubKey;
    uint8_t* priKey;
    lwm2m_context_t* context;
    ctiot_funcv1_client_data_t* clientData;
} sm9Lwm2mlientContext;


CmsRetId ctlwm2m_client_reg(UINT32 reqHandle);
CmsRetId ctlwm2m_client_update(UINT32 reqHandle);
CmsRetId ctlwm2m_client_send(UINT32 reqHandle, char* data, UINT8 mode, UINT8 seqNum);
CmsRetId ctlwm2m_client_dereg(UINT32 reqHandle);
int ctlwm2m_client_create(void);

void ctSaveSm9CxtList(ct_sm9_context_t* ctSm9Cxt);
int8_t ctRestoreSm9CxtList(ct_sm9_context_t** ctSm9Cxt);
void ctCleanSm9CxtList(void);
CmsRetId ct_sm9cmd_init(UINT32 reqHandle, UINT8 index);
CmsRetId ct_sm9cmd_enc(UINT32 reqHandle, uint8_t* imei, uint8_t* msg, uint16_t length);
CmsRetId ct_sm9cmd_dec(UINT32 reqHandle, uint8_t* cipher, uint16_t length);
CmsRetId ct_sm9cmd_sign(UINT32 reqHandle, uint8_t* msg, uint16_t length);
CmsRetId ct_sm9cmd_verify(UINT32 reqHandle, uint8_t* imei, uint8_t* msgSign, uint16_t msgSignlength,uint8_t* sign, uint16_t signlength);
CmsRetId ct_sm9cmd_online_getkey(UINT32 reqHandle, UINT8 type, UINT8 index);
void ct_sm9_task_create(void);

#endif
