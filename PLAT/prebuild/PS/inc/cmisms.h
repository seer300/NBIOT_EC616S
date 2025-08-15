#ifndef __CMI_SMS_H__
#define __CMI_SMS_H__
/******************************************************************************
Copyright:      - 2017- Copyrights of EigenComm Ltd.
File name:      - cmisms.h
Description:    - CMI (CIoT modem interface) SMS handling interface defination
History:        - 10/12/2017, Originated by xpliu
******************************************************************************/
#include "cmicomm.h"


typedef enum CMI_SMS_PRIM_ID_TAG
{
    CMI_SMS_PRIM_BASE = 0,

    CMI_SMS_SEND_MSG_REQ,//AT+CMGS=...<ctrl+z>
    CMI_SMS_SEND_MSG_CNF,

    CMI_SMS_SEND_COMMAND_REQ,//AT+CMGC=...<ctrl+z>
    CMI_SMS_SEND_COMMAND_CNF,

    CMI_SMS_NEW_MSG_INDEX_IND,//+CMTI
    CMI_SMS_NEW_MSG_IND,//+CMT
    CMI_SMS_NEW_MSG_RSP,//+CNMA

    CMI_SMS_GET_SMSC_ADDR_REQ,//AT+CSCA?
    CMI_SMS_GET_SMSC_ADDR_CNF,
    CMI_SMS_SET_SMSC_ADDR_REQ,//AT+CSCA=
    CMI_SMS_SET_SMSC_ADDR_CNF,

    CMI_SMS_SELECT_MESSAGE_SERVICE_REQ,   //AT+CSMS=
    CMI_SMS_SELECT_MESSAGE_SERVICE_CNF,
    CMI_SMS_GET_CURRENT_SMS_SERVICE_REQ,      //AT+CSMS?
    CMI_SMS_GET_CURRENT_SMS_SERVICE_CNF,
    CMI_SMS_GET_SUPPORTED_SMS_SERVICE_REQ,      //AT+CSMS=?
    CMI_SMS_GET_SUPPORTED_SMS_SERVICE_CNF,

    CMI_SMS_SET_MORE_MESSAGE_MODE_REQ,  //AT+CMMS=
    CMI_SMS_SET_MORE_MESSAGE_MODE_CNF,
    CMI_SMS_GET_MORE_MESSAGE_MODE_REQ,  //AT+CMMS?
    CMI_SMS_GET_MORE_MESSAGE_MODE_CNF,


    CMI_SMS_PRIM_END = 0x0fff
}CMI_SMS_PRIM_ID;


/******************************************************************************
 *****************************************************************************
 * STRUCT
 *****************************************************************************
******************************************************************************/

/******************************************************************************
 * CMI_SMS_SEND_MSG_REQ
******************************************************************************/
#define CMI_SMS_MAX_PDU_SIZE                180
#define CMI_SMS_MAX_LENGTH_OF_ADDRESS_VALUE 40


typedef struct CmiSmsPdu_Tag
{
    UINT16   pduLength;
    UINT16   reserved0;
    UINT8    pduData[CMI_SMS_MAX_PDU_SIZE];
}CmiSmsPdu;

/* Refer to TS 23.040-9.1.2.5 Address fields */
typedef enum CmiSmsTypeOfNumberEnum_Tag
{
    CMI_SMS_TYPE_OF_NUM_UNKNOWN          = 0,  /* Unknown */
    CMI_SMS_TYPE_OF_NUM_INTERNATIONAL    = 1,  /* Internation Number */
    CMI_SMS_TYPE_OF_NUM_NATIONAL         = 2,  /* National Number */
    CMI_SMS_TYPE_OF_NUM_NETWORK_SPECIFIC = 3,  /* Network Specific */
    CMI_SMS_TYPE_OF_NUM_SUBSCRIBER       = 4,  /* Subscriber number */
    CMI_SMS_TYPE_OF_NUM_ALPHANUMERIC     = 5,  /* Alphanumeric, GSM 7-bit */
    CMI_SMS_TYPE_OF_NUM_EXTENSION        = 7   /* Reserved for Extension */

}CmiSmsTypeOfNumberEnum;

typedef enum CmiSmsNumberPlanIdEnum_Tag
{
    CMI_SMS_NUM_PLAN_ID_UNKNOWN                = 0,     /* Unknown */
    CMI_SMS_NUM_PLAN_ID_ISDN_TELEPHONY         = 1,     /* ISDN/telephony numbering plan */
    CMI_SMS_NUM_PLAN_ID_DATA                   = 3,     /* Data Numbering Plan(X.121) */
    CMI_SMS_NUM_PLAN_ID_TELEX                  = 4,     /* Telex Numbering Plan */
    CMI_SMS_NUM_PLAN_SERVICE_CENTRE_SPECIFIC   = 5,     /* Service Centre Specific plan */
    CMI_SMS_NUM_PLAN_ID_NATIONAL               = 8,     /* National Number Plan */
    CMI_SMS_NUM_PLAN_ID_PRIVATE                = 9,     /* Private Numbering Plan */
    CMI_SMS_NUM_PLAN_ID_ERMES                  = 10,    /* ERMES numbering plan */
    CMI_SMS_NUM_PLAN_ID_RESERVED_FOR_EXTENSION = 15     /* Reserved for Extension */

}CmiSmsNumberPlanIdEnum;

typedef struct CmiSmsAddressType_Tag
{
    UINT8    typeOfNumber;   /* Type of Number  CmiSmsTypeOfNumberEnum */
    UINT8    numberPlanId;   /* Number Plan Identification  CmiSmsNumberPlanIdEnum */
    UINT16   reserved0;
}CmiSmsAddressType;

typedef struct CmiSmsAddressInfo_Tag
{
    CmiSmsAddressType    addressType;       /* Address Type Information */
    UINT8                addressLength;     /* Address Length in digits */
    UINT8                reserved0;
    UINT16               reserved1;
    UINT8                addressDigits[CMI_SMS_MAX_LENGTH_OF_ADDRESS_VALUE];    /* Address digits */
}CmiSmsAddressInfo;

typedef struct CmiSmsOptAddressInfo_Tag
{
    BOOL                 present;   /* Address info present or not */
    UINT8                reserved0;
    UINT16               reserved1;
    CmiSmsAddressInfo    addressInfo;
}CmiSmsOptAddressInfo;

typedef enum CmiSmsRPCause_Tag
{
    CMI_SMS_RP_CAUSE_UNASSIGNED_NUMBER          = 1,
    CMI_SMS_RP_CAUSE_OPERATOR_DETERMIN_BARRING  = 8,
    CMI_SMS_RP_CAUSE_BARRED                     = 10,
    CMI_SMS_RP_CAUSE_RESERVD                    = 11,
    CMI_SMS_RP_CAUSE_TRANSFER_REJECTED          = 21,
    CMI_SMS_RP_CAUSE_NEMORY_EXCEED              = 22,
    CMI_SMS_RP_CAUSE_DESTION_OUT_OF_ORDER       = 27,
    CMI_SMS_RP_CAUSE_UNIDENTIFIED_FORMAT        = 28,
    CMI_SMS_RP_CAUSE_FACILITY_REJECTED          = 29,
    CMI_SMS_RP_CAUSE_UNKNOWN_SUBSCRIBER         = 30,
    CMI_SMS_RP_CAUSE_NETWORK_OUT_OF_ORDER       = 38,
    CMI_SMS_RP_CAUSE_TEMP_FAILURE               = 41,
    CMI_SMS_RP_CAUSE_CONGETION                  = 42,
    CMI_SMS_RP_CAUSE_RESOURCE_UNAVAILABLE       = 47,
    CMI_SMS_RP_CAUSE_REQ_FAC_NOT_SUBSCR         = 50,
    CMI_SMS_RP_CAUSE_REQ_FACILITY_NOT_IMPLEMENT = 69,
    CMI_SMS_RP_CAUSE_INVALID_TI_VALUE           = 81,
    CMI_SMS_RP_CAUSE_INVALID_MSG_SEMANTICALLY   = 95,
    CMI_SMS_RP_CAUSE_MANDATORY_IE_ERROR         = 96,
    CMI_SMS_RP_CAUSE_MSG_TYPE_NO_EXISTENT       = 97,
    CMI_SMS_RP_CAUSE_MSG_NOT_COMPATIABLE        = 98,
    CMI_SMS_RP_CAUSE_IE_NON_EXISTENT            = 99,
    CMI_SMS_RP_CAUSE_PROTOCOL_ERROR             = 111,
    CMI_SMS_RP_CAUSE_INTERWORKING               = 127

}CmiSmsRPCause;

typedef struct CmiSmsSendMsgReq_Tag
{
    CmiSmsOptAddressInfo     optSca;
    CmiSmsPdu                pdu;
}CmiSmsSendMsgReq;

typedef struct CmiSmsSendMsgCnf_Tag
{
    UINT8           msgReference;   /* Message Reference */
    UINT8           rpCause;        /* RP cause */
    UINT8           tpCause;        /* TP cause */
    BOOL            ackPduPresent;
    CmiSmsPdu       pdu;
}CmiSmsSendMsgCnf;

typedef struct CmiSmsRspInfo_Tag
{
    CmiSmsErrorCode     errorCode;      /* Error code */
    UINT8               msgReference;   /* Message Reference */
    UINT8               rpCause;        /* RP cause */
    UINT8               tpCause;        /* TP cause */
}CmiSmsRspInfo;

/******************************************************************************
 * CMI_SMS_SEND_COMMAND_REQ
******************************************************************************/

typedef struct CmiSmsCmdRspInfo_Tag
{
    CmiSmsErrorCode     errorCode;
    UINT8               msgReference;   /* Message Reference */
}CmiSmsCmdRspInfo;

typedef struct CmiSmsSendCommandReq_Tag
{
    CmiSmsPdu           pdu;
}CmiSmsSendCommandReq;

typedef struct CmiSmsSendCommandCnf_Tag
{
    UINT8           msgReference;       /* Message Reference */
    BOOL            ackPduPresent;
    UINT16          rsvd;
    CmiSmsPdu       pdu;
}CmiSmsSendCommandCnf;


/******************************************************************************
 *****************************************************************************
 * STRUCT
 *****************************************************************************
******************************************************************************/

/******************************************************************************
 * CMI_SMS_NEWMSG_IND
******************************************************************************/
typedef enum CmiSmsMsgCoding_Tag
{
    CMI_SMS_CODING_DEFAULT_ALPHABET = 0,    /* Default 7 bit coding */
    CMI_SMS_CODING_8_BIT_DATA = 1,          /* 8bit coding */
    CMI_SMS_CODING_UCS2_ALPHABET = 3,       /* UCS2 coding */

}CmiSmsMsgCoding;

typedef enum CmiSmsMessageType_Tag
{
    CMI_SMS_TYPE_DELIVER = 0,       //SMS-Deliver PDU
    CMI_SMS_TYPE_DELIVER_REPORT,    //SMS-Deliver Report PDU
    CMI_SMS_TYPE_STATUS_REPORT      //SMS-Status Report PDU

}CmiSmsMessageType;

typedef enum CmiSmsStorage_Tag
{
    CMI_SMS_STORAGE_ME = 0, //ME Storage
    CMI_SMS_STORAGE_MT,     //MT Storage
    CMI_SMS_STORAGE_SM,     //SIM Storage
    CMI_SMS_STORAGE_SR      //SMS-Status Report Storage

}CmiSmsStorage;

typedef struct CmiNewSmsInfo_Tag
{
    UINT8               smsType;  //CmiSmsMessageType
    UINT8               smsId;
    UINT8               smsCoding; //CmiSmsMsgCoding
    UINT8               rsvd;
}CmiNewSmsInfo;

typedef struct CmiSmsNewMsgInd_Tag
{
    UINT8                smsType;  //CmiSmsMessageType
    UINT8                smsId;
    UINT8                smsCoding; //CmiSmsMsgCoding
    BOOL                 smscPresent;
    CmiSmsAddressInfo    smscAddress;
    CmiSmsPdu            pdu;
}CmiSmsNewMsgInd;

/******************************************************************************
 * CMI_SMS_NEW_MSG_RSP
******************************************************************************/
typedef struct CmiSmsNewMsgRsp_Tag
{
    BOOL         bRPAck;
    UINT8        smsId;
    UINT8        reserved0;
    BOOL         pduPresent;
    CmiSmsPdu    pdu;
}CmiSmsNewMsgRsp;

typedef CacCmiEmptySig CmiSmsGetScAddressRequest;

typedef struct CmiSmsGetScAddressConfirm_Tag
{
    BOOL                       smscPresent;
    UINT8                      reserved0;
    UINT16                     reserved1;
    CmiSmsAddressInfo          smscAddress;    /* Service center address */
}CmiSmsGetScAddressConfirm;

typedef struct CmiSmsSetScAddressRequest_Tag
{
    CmiSmsAddressInfo          smscAddress;    /* Service center address */
}CmiSmsSetScAddressRequest;

typedef CacCmiEmptySig CmiSmsSetScAddressCnfonfirm;

#define SMS_SERVICE_NUM     3

typedef enum CmiSmsMessageService_Tag
{
    CMI_SMS_MESSAGE_SERVICE_NO_ACKNOWLEDGEMENT   = 0,
    CMI_SMS_MESSAGE_SERVICE_ACKNOWLEDGEMENT      = 1,
    /* 2...127 reserved */
    CMI_SMS_MESSAGE_SERVICE_MANUFACTURE_SPECIFIC = 128

}CmiSmsMessageService;

typedef struct CmiSmsTypesOfMessages_Tag
{
    BOOL                    mtTypeSupported;
    BOOL                    moTypeSupported;
    BOOL                    bmTypeSupported;
    UINT8                   rsvd;
}CmiSmsTypesOfMessages;

typedef CacCmiEmptySig CmiSmsGetSupportedSmsServiceReq;

typedef struct CmiSmsGetSupportedSmsServiceCnf_Tag
{
    CmiSmsErrorCode         errorCode;
    UINT8                   length;
    CmiSmsMessageService    serviceList[SMS_SERVICE_NUM];
}CmiSmsGetSupportedSmsServiceCnf;

typedef struct CmiSmsSelectMessageServiceReq_Tag
{
    CmiSmsMessageService    smsMsgService;
}CmiSmsSelectMessageServiceReq;

typedef struct CmiSmsSelectMessageServiceCnf_Tag
{
    CmiSmsErrorCode             errorCode;
    UINT16                      rsvd;
    CmiSmsTypesOfMessages       typeOfMessage;
}CmiSmsSelectMessageServiceCnf;

typedef CacCmiEmptySig CmiSmsGetCurrentSmsServiceReq;

typedef struct CmiSmsGetCurrentSmsServiceCnf_Tag
{
    CmiSmsErrorCode             errorCode;
    CmiSmsMessageService        smsMsgService;
    CmiSmsTypesOfMessages       typeOfMessage;
}CmiSmsGetCurrentSmsServiceCnf;

typedef enum CmiSmsMoreMessage_Tag
{
    CMI_SMS_DISABLE_MORE_MESSAGE_SEND = 0,      /* disable more message send */
    CMI_SMS_TEMP_MORE_MESSAGE_SEND    = 1,      /* keep enabled until UE close the link */
    CMI_SMS_ALWAYS_MORE_MESSAGE_SEND  = 2,      /* keep enabled until UE set AT+CMMS=0 or 1 */
    CMI_SMS_ERROR_MORE_MESSAGE_SEND   = 255

}CmiSmsMoreMessage;

typedef struct CmiSmsSetMoreMessageReq_Tag
{
    CmiSmsMoreMessage           smsMoreMsgMode;
}CmiSmsSetMoreMessageReq;

typedef CacCmiEmptySig CmiSmsSetMoreMessageModeCnf;

typedef CacCmiEmptySig CmiSmsGetMoreMessageModeReq;

typedef struct CmiSmsGetMoreMessageModeCnf_Tag
{
    UINT8                       smsMoreMsgMode;
}CmiSmsGetMoreMessageModeCnf;

#endif



