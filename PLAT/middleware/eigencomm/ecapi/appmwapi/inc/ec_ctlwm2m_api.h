/****************************************************************************
 *
 * Copy right:   2017-, Copyrigths of EigenComm Ltd.
 * File name:    ec_ctlwm2m_api.h
 * Description:  API interface implementation header file for ChinaNet lwm2m
 * History:      Rev1.0   2018-11-27
 *
 ****************************************************************************/
#ifndef __EC_CTLWM2M_API_H__
#define __EC_CTLWM2M_API_H__
#include "cms_util.h"
//#include "port/ct_platform.h"
#include "ctiot_lwm2m_sdk.h"

#define MAX_PSKID_LEN         (32)
#define MAX_PSK_LEN           (32)
#define MAX_SERVER_LEN        (256)
#define MAX_IMSI_LEN          (15)

#define ENDPOINT_NAME_SIZE 250

#define MAX_SM9_PARAM_SIZE       (768)
#define MAX_SM9_KEY_SIZE         (176)
#define MAX_SM9_SIGNKEY_SIZE     (112)
#define MAX_SM9_SIGN_SIZE        (161)

typedef struct _smTemplate
{
    struct _smTemplate *next;    
    uint8_t id;
} sm9Template_t;

typedef struct _ct_sm9_context
{
    struct _ct_sm9_context *next;    
    uint8_t  index;
    uint8_t  valid;  //0:not valid;1:valid. bit0:param; bit1:encryptKey; bit2:signkey; bit3:be inited
    uint16_t paramLen;
    uint16_t keyLen;
    uint8_t  ptype;  //1:encode/decode; 2:sign/verfiy;
    uint8_t* param;
    uint8_t* key;    //ptype:1 -> encryptKey  ptype:2 -> signkey
    char* imei;
}ct_sm9_context_t;

typedef struct _ct_sm9_retent
{
    uint8_t  index;
    uint8_t  bInitial;  //0:no inital 1: has inital;
    uint16_t paramLen;
    uint16_t reserve;
    uint16_t keyLen;
    uint8_t  ptype;  //1:encode/decode; 2:sign/verfiy;
    uint8_t  param[MAX_SM9_PARAM_SIZE] ;
    uint8_t  key[MAX_SM9_KEY_SIZE];
    char     imei[16];
}ct_sm9_retent_t;

/*
 * APPL SGID: APPL_CTLWM2M, related PRIM ID
*/
typedef enum applCtPrimId_Enum
{
    APPL_CT_PRIM_ID_BASE = 0,
    APPL_CT_REG_CNF,
    APPL_CT_DEREG_CNF,
    APPL_CT_SEND_CNF,
    APPL_CT_UPDATE_CNF,
    APPL_CT_SM9_INIT_CNF,
    APPL_CT_SM9_ENC_CNF,
    APPL_CT_SM9_DEC_CNF,
    APPL_CT_SM9_SIGN_CNF,
    APPL_CT_SM9_VERI_CNF,
    APPL_CT_SM9_ONLINEKEY_CNF,
    APPL_CT_IND,
    APPL_CT_PRIM_ID_END = 0xFF
}applCtPrimId;

typedef INT32 (*ps_event_callback_t) (urcID_t eventID, void *param, UINT32 paramLen);

uint16_t ctiot_funcv1_set_dfota_mode(ctiot_funcv1_context_t* pTContext, uint8_t mode);

void ctiot_funcv1_save_context(void);
uint16_t ctiot_funcv1_set_mod(ctiot_funcv1_context_t* pTContext, char idAuthMode, char autoTAUUpdate, char onUQMode, char autoHeartBeat, char wakeupNotify, char protocolMode);
uint16_t ctiot_funcv1_get_mod(ctiot_funcv1_context_t* pContext,uint8_t* idAuthMode,uint8_t* autoTAUUpdate,uint8_t* onUQMode,uint8_t* autoHeartBeat,uint8_t* wakeupNotify, uint8_t* protocolMode);
uint16_t ctiot_set_authtype(uint8_t type);
uint16_t ctiot_get_authtype(uint8_t* type);
uint16_t ctiot_funcv1_set_pm(ctiot_funcv1_context_t* pTContext,char* serverIP,uint16_t port, int32_t lifeTime, uint32_t reqhandle);
uint16_t ctiot_funcv1_get_pm(ctiot_funcv1_context_t* pContext,char* serverIP,uint16_t* port,uint32_t* lifeTime);
uint16_t ctiot_funcv1_session_init(ctiot_funcv1_context_t* pContext);
uint16_t ctiot_funcv1_reg(ctiot_funcv1_context_t* pTContext);
uint16_t ctiot_funcv1_dereg(ctiot_funcv1_context_t* pContext, ps_event_callback_t eventcallback);
uint16_t ctiot_funcv1_update_reg(ctiot_funcv1_context_t* pTContext,uint16_t*msgId,bool withObjects, lwm2m_transaction_callback_t updateCallback);
uint16_t ctiot_funcv1_cmdrsp(ctiot_funcv1_context_t* pTContext,uint16_t msgId,char* token,uint16_t responseCode,char* uriStr,uint8_t observe,uint8_t dataFormat,char* dataS);
uint16_t ctiot_funcv1_notify(ctiot_funcv1_context_t* pTContext,char* token,char* uriStr,uint8_t dataFormat,char* dataS,uint8_t sendMode);
uint16_t ctiot_funcv1_get_status(ctiot_funcv1_context_t* pTContext,uint8_t queryType,uint16_t msgId);
uint16_t ctiot_funcv1_send(ctiot_funcv1_context_t* pTContext,char* data,ctiot_funcv1_send_mode_e sendMode, ctiot_callback_notify notifyCallback, UINT8 seqNum);
void ctiot_funcv1_clean_params(void);
void ctiot_funcv1_clean_context(void);
uint16_t ctiot_funcv1_set_psk(ctiot_funcv1_context_t* pContext,uint8_t securityMode,uint8_t* pskId,uint8_t* psk,uint8_t psklen);
uint16_t ctiot_funcv1_get_pskid(ctiot_funcv1_context_t* pContext, char* pskid);
uint16_t ctiot_funcv1_get_sec_mode(ctiot_funcv1_context_t* pContext,uint8_t* securityMode);
uint16_t ctiot_funcv1_set_idauth_pm(ctiot_funcv1_context_t* pTContext,char* idAuthStr);

void ctiot_funcv1_init_sleep_handler(void);
void ctiot_funcv1_disable_sleepmode(void);
void ctiot_funcv1_enable_sleepmode(void);
void ctiot_funcv1_sleep_vote(system_status_e status);
uint16_t ctiot_funcv1_wait_cstate(ctiot_funcv1_chip_info* pChipInfo);
uint16_t ctiot_funcv1_set_imsi(ctiot_funcv1_context_t* pTContext, char* imsi);
uint16_t ctiot_funcv1_get_imsi(ctiot_funcv1_context_t* pContext, char* imsi);
void ctiot_funcv1_clear_session(BOOL saveToNV);


uint16_t ctiot_funcv1_set_regswt_mode(ctiot_funcv1_context_t* pTContext, uint8_t type);
uint16_t ctiot_funcv1_get_regswt_mode(ctiot_funcv1_context_t* pContext,uint8_t* type);
uint16_t ctiot_funcv1_reset_dtls(ctiot_funcv1_context_t* pTContext);
uint16_t ctiot_funcv1_get_dtls_status(ctiot_funcv1_context_t* pTContext, uint8_t * status);
uint16_t ctiot_funcv1_get_bs_server(ctiot_funcv1_context_t* pContext,char* serverIP,uint16_t* port);
uint16_t ctiot_funcv1_set_bs_server(ctiot_funcv1_context_t* pTContext,char* serverIP,uint16_t port, uint32_t reqHandle);
uint16_t ctiot_funcv1_del_serverIP(ctiot_funcv1_context_t* pTContext,char* serverIP,uint16_t port);
uint16_t ctiot_funcv1_get_ep(ctiot_funcv1_context_t* pContext, char* endpoint);
uint16_t ctiot_funcv1_set_ep(ctiot_funcv1_context_t* pContext, char* endpoint);
uint16_t ctiot_funcv1_get_lifetime(ctiot_funcv1_context_t* pContext, uint32_t* lifetime);
uint16_t ctiot_funcv1_set_lifetime(ctiot_funcv1_context_t* pContext, uint32_t lifeTime);
uint16_t ctiot_funcv1_get_dlpm(ctiot_funcv1_context_t* pContext, uint32_t* buffered, uint32_t* received, uint32_t* dropped);
uint16_t ctiot_funcv1_get_ulpm(ctiot_funcv1_context_t* pContext, uint32_t* pending, uint32_t*sent, uint32_t*error);
uint16_t ctiot_funcv1_get_dtlstype(ctiot_funcv1_context_t* pContext, uint8_t* type, uint8_t* natType);
uint16_t ctiot_funcv1_set_dtlstype(ctiot_funcv1_context_t* pContext, uint8_t type, uint8_t natType);
uint16_t ctiot_funcv1_set_nsmi_mode(ctiot_funcv1_context_t* pTContext, uint8_t type);
uint16_t ctiot_funcv1_get_nsmi_mode(ctiot_funcv1_context_t* pTContext, uint8_t* type);
BOOL ctiot_funcv1_get_data_status(ctiot_funcv1_context_t* pTContext,uint8_t* status,uint8_t* seqNum);

uint16_t ctiot_funcv1_set_nnmi_mode(ctiot_funcv1_context_t* pTContext, uint8_t type);
uint16_t ctiot_funcv1_get_nnmi_mode(ctiot_funcv1_context_t* pContext, uint8_t* type);
uint16_t ctiot_funcv1_get_recvData(ctiot_funcv1_context_t* pTContext, uint16_t* datalen, uint8_t** dataStr);

sm9Template_t* sm9ListFind(sm9Template_t *list, uint8_t id);
void sm9ListInsert(sm9Template_t **list, sm9Template_t *listNode);
uint8_t sm9ListSize(sm9Template_t *list);
ct_sm9_context_t * insertNewCxt(uint8_t index);
uint8_t ct_sm9_init(ct_sm9_context_t* cxt);
uint8_t ct_sm9_enc(uint8_t* rid, uint8_t* plainmsg, uint16_t plainmsgLen, uint8_t* ciphermsg, uint16_t* ciphermsgLen);
uint8_t ct_sm9_dec(uint8_t* ciphermsg, uint16_t ciphermsgLen, uint8_t* plainmsg, uint16_t* plainmsgLen);
uint8_t ct_sm9_sign(uint8_t* msgSign, uint16_t msgSignLen, uint8_t* sign, uint16_t* signLen);
uint8_t ct_sm9_verify(uint8_t* imei, uint8_t* msgSign, uint16_t msgSignLen, uint8_t* sign, uint16_t signLen);
uint16_t ct_sm9_calc_endpoint(char* endpoint, char* imei);
uint8_t ct_sm2_key_gen(uint8_t* pkey, uint8_t* skey);
uint8_t ct_sm2_key_dec(uint8_t* prvkey, uint8_t* pubkey, uint8_t* cipher, uint16_t clen, uint8_t* msg, uint16_t* mlen);




uint8_t MG_file_write_cover_data(ctiot_funcv1_context_t* pTContext,uint8_t *params,uint16_t paramLen);
#endif

