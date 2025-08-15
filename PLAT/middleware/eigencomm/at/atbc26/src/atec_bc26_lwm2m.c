/******************************************************************************

*(C) Copyright 2018 EIGENCOMM International Ltd.

* All Rights Reserved

******************************************************************************
*  Filename: atec_http.c
*
*  Description: Process http(s) client related AT commands
*
*  History:
*
*  Notes:
*
******************************************************************************/


#include "atec_bc26_lwm2m.h"
#include "at_lwm2m_task.h"
#include "cms_util.h"
#include "netmgr.h"
#include "ps_lib_api.h"
#include "liblwm2m.h"

extern uint8_t lwm2mSlpHandler;
extern UINT8 lwm2mTaskStart;
//lwm2mCmdContext lwm2mCmdCxt = {LWM2M_CMD_NONE,0,0,0,0,0};
uint8_t platformMode=0; 

INT32 boot_flag = 0;
UINT8 server[MAX_SERVER_LEN+1]={0};
UINT16 serverLen = 0;
INT32 port = 0;
INT32 localPort = 56830;
UINT8 enderpoint[MAX_NAME_LEN*2+1] = {0};
UINT16 enderpointLen = 0;
INT32 lifetime = 0;
INT32 securityMode = 3;
UINT8 pskId[MAX_NAME_LEN+1] = {0};
UINT16 pskIdLen = 0;
UINT8 psk[MAX_NAME_LEN+1] = {0};
UINT16 pskLen = 0;


#define _DEFINE_AT_REQ_FUNCTION_LIST_


/**
  \fn          CmsRetId lwm2mCREATE(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   pAtCmdReq       hh
  \returns     CmsRetId
*/
CmsRetId  lwm2mQCFG(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32 operaType = (UINT32)pAtCmdReq->operaType;
    
    CHAR rsp[32] = {0};
    UINT8 info[LWM2MQCFG_0_STR_MAX_LEN]={0}; 
    UINT16 len=0;
    UINT32 mode=0;
    
    switch (operaType)
    {
        case AT_TEST_REQ:         /* AT+QLACFG=? */
        {
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)"+QLACFG: \"platform\",(0-1)");
            break;
        }

        case AT_SET_REQ:      /* AT+QLACFG= */
        {
          if((ret = atGetStrValue(pAtCmdReq->pParamList, 0, info, LWM2MQCFG_0_STR_MAX_LEN, &len , (CHAR *)LWM2MQCFG_0_STR_DEF)) != AT_PARA_ERR)
            {

                if(strcmp((CHAR*)info, "platform") != 0)
                {
                    ret = atcReply(reqHandle, AT_RC_CME_ERROR, CME_BC26_INVALID_INPUT_VALUE, NULL);  
                    break;
                }
                if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &mode, LWM2MQCFG_1_MODE_MIN, LWM2MQCFG_1_MODE_MAX, LWM2MQCFG_1_MODE_DEFAULT)) == AT_PARA_ERR)                    

                    {
                        ret = atcReply(reqHandle, AT_RC_CME_ERROR, CME_BC26_INVALID_INPUT_VALUE, NULL);  
                        break;
                    }
                platformMode = mode;
                ret = rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE,NULL);
            }
            else            
            {
                 ret = atcReply(reqHandle, AT_RC_CME_ERROR, CME_BC26_OPERATION_NOT_ALLOWED, NULL);
            }
            break;
        }

        case AT_READ_REQ:
            {
                sprintf(rsp,"+QLACFG: \"platform\",%d",platformMode);
                 rc = atcReply(reqHandle, AT_RC_OK, 0,rsp);
             break;
        }
        default:
        {
            rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_OPERATION_NOT_SUPPORT), NULL);
            break;
        }
    }

    return rc;
}

/**
  \fn          CmsRetId lwm2mCREATE(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   pAtCmdReq       hh
  \returns     CmsRetId
*/
CmsRetId  lwm2mQCONFIG(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32 operaType = (UINT32)pAtCmdReq->operaType;   
    CHAR rsp[128] = {0};    

    switch (operaType)
    {
        case AT_TEST_REQ:         /* AT+QLACONFIG=? */
        {
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)"+QLACONFIG: \"<boot_flag>\",(0),\"<server>\",\"<port>\",\"<endpoint>\",(0xF-0xFFFFFFF),\"<security_mode>\",(0,3),\"<pskId>\",\"<psk>\"");
            break;
        }

        case AT_SET_REQ:      /* AT+QLACONFIG= */
        {            
          if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &boot_flag, LWM2MCONFIG_0_BOOT_MIN, LWM2MCONFIG_0_BOOT_MIN, LWM2MCONFIG_0_BOOT_DEF)) != AT_PARA_ERR)
          {
              if((ret = atGetStrValue(pAtCmdReq->pParamList, 1, server, LWM2MCONFIG_1_SERVER_STR_MAX_LEN, &serverLen , (CHAR *)LWM2MCONFIG_1_SERVER_STR_DEF)) != AT_PARA_ERR)
                {
                    if((ret = atGetNumValue(pAtCmdReq->pParamList, 2, &port, LWM2MCONFIG_2_PORT_MIN, LWM2MCONFIG_2_PORT_MAX, LWM2MCONFIG_2_PORT_DEF)) != AT_PARA_ERR)
                    {                       
                            if((ret = atGetStrValue(pAtCmdReq->pParamList, 3, enderpoint, MAX_NAME_LEN*2, &enderpointLen , (CHAR *)LWM2MCONFIG_3_ENDPOINT_STR_DEF)) != AT_PARA_ERR)
                            {
                                if((ret = atGetNumValue(pAtCmdReq->pParamList, 4, &lifetime, LWM2MCONFIG_4_LIFETIME_MIN, LWM2MCONFIG_4_LIFETIME_MAX, LWM2MCONFIG_4_LIFETIME_DEF)) != AT_PARA_ERR)
                                {
                                     if((ret = atGetNumValue(pAtCmdReq->pParamList, 5, &securityMode, LWM2MCONFIG_5_SECURITY_MIN, LWM2MCONFIG_5_SECURITY_MAX, LWM2MCONFIG_5_SECURITY_DEF)) != AT_PARA_ERR)
                                     {
                                            if((ret = atGetStrValue(pAtCmdReq->pParamList, 6, pskId, MAX_NAME_LEN, &pskIdLen , (CHAR *)LWM2MCONFIG_6_PSKID_STR_DEF)) != AT_PARA_ERR)
                                            {
                                                if((ret = atGetStrValue(pAtCmdReq->pParamList, 7, psk, MAX_NAME_LEN, &pskLen , (CHAR *)LWM2MCONFIG_7_PSK_STR_DEF)) != AT_PARA_ERR)
                                                {
                                                    if(securityMode == 0)
                                                    {
                                                        if(((pskIdLen==0) && (pskLen>0)) || ((pskIdLen>0) && (pskLen==0)))
                                                        {
                                                            ret = AT_PARA_ERR;
                                                        }
                                                        else
                                                        {
                                                            ret = AT_PARA_OK;
                                                        }
                                                    }
                                                    else
                                                   {
                                                          ret = AT_PARA_OK;                                                 
                                                    }
                                                }
                                            }
                                         }
                            }
                        }
                    }
                }
            }
            
            if(ret == AT_PARA_ERR)
            {
                rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
                ECOMM_TRACE(UNILOG_LWM2M, lwm2mCONFIG_1, P_SIG, 0, "parameter error CMD_CONFIG enable slp2");                
            }
            else
           {
                 rc = atcReply(reqHandle, AT_RC_OK, 0,NULL);
            }
            break;
        }

        case AT_READ_REQ:
            {
                if(serverLen == 0)
               {
                    rc = atcReply(reqHandle, AT_RC_OK, 0,NULL);
               }
                else
               {
                    if(pskIdLen == 0)
                    {
                        sprintf(rsp,"+QLACONFIG: 0,%s,%d,%s,%d,%d",server,port,enderpoint,lifetime,securityMode);
                    }
                    else
                    {
                         sprintf(rsp,"+QLACONFIG: 0,%s,%d,%s,%d,%d,%s,%s",server,port,enderpoint,lifetime,securityMode,pskId,psk);

                    }
					
               }
             break;
        }
        case AT_EXEC_REQ:
        default:
        {
            rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_OPERATION_NOT_SUPPORT), NULL);
            break;
        }
    }

    return rc;
}

/**
  \fn          CmsRetId lwm2mCREATE(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   pAtCmdReq       hh
  \returns     CmsRetId
*/
CmsRetId  BC260Y_lwm2mQCONFIG(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32 operaType = (UINT32)pAtCmdReq->operaType;   
    CHAR rsp[128] = {0};    

    switch (operaType)
    {

        case AT_SET_REQ:      /* AT+QLACONFIG= */
        {            
          if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &boot_flag, LWM2MCONFIG_0_BOOT_MIN, LWM2MCONFIG_0_BOOT_MIN, LWM2MCONFIG_0_BOOT_DEF)) != AT_PARA_ERR)
          {
              if((ret = atGetStrValue(pAtCmdReq->pParamList, 1, server, LWM2MCONFIG_1_SERVER_STR_MAX_LEN, &serverLen , (CHAR *)LWM2MCONFIG_1_SERVER_STR_DEF)) != AT_PARA_ERR)
                {
                    if((ret = atGetNumValue(pAtCmdReq->pParamList, 2, &port, LWM2MCONFIG_2_PORT_MIN, LWM2MCONFIG_2_PORT_MAX, LWM2MCONFIG_2_PORT_DEF)) != AT_PARA_ERR)
                    {                       
                            if((ret = atGetStrValue(pAtCmdReq->pParamList, 3, enderpoint, MAX_NAME_LEN*2, &enderpointLen , (CHAR *)LWM2MCONFIG_3_ENDPOINT_STR_DEF)) != AT_PARA_ERR)
                            {
                                if((ret = atGetNumValue(pAtCmdReq->pParamList, 4, &lifetime, LWM2MCONFIG_4_LIFETIME_MIN, LWM2MCONFIG_4_LIFETIME_MAX, LWM2MCONFIG_4_LIFETIME_DEF)) != AT_PARA_ERR)
                                {
                                     if((ret = atGetNumValue(pAtCmdReq->pParamList, 5, &securityMode, LWM2MCONFIG_5_SECURITY_MIN, LWM2MCONFIG_5_SECURITY_MAX, LWM2MCONFIG_5_SECURITY_DEF)) != AT_PARA_ERR)
                                     {
                                            if((ret = atGetStrValue(pAtCmdReq->pParamList, 6, pskId, MAX_NAME_LEN, &pskIdLen , (CHAR *)LWM2MCONFIG_6_PSKID_STR_DEF)) != AT_PARA_ERR)
                                            {
                                                if((ret = atGetStrValue(pAtCmdReq->pParamList, 7, psk, MAX_NAME_LEN, &pskLen , (CHAR *)LWM2MCONFIG_7_PSK_STR_DEF)) != AT_PARA_ERR)
                                                {
                                                    if(securityMode == 0)
                                                    {
                                                        if(((pskIdLen==0) && (pskLen>0)) || ((pskIdLen>0) && (pskLen==0)))
                                                        {
                                                            ret = AT_PARA_ERR;
                                                        }
                                                        else
                                                        {
                                                            ret = AT_PARA_OK;
                                                        }
                                                    }
                                                    else
                                                   {
                                                          ret = AT_PARA_OK;                                                 
                                                    }
                                                }
                                            }
                                         }
                            }
                        }
                    }
                }
            }
            
            if(ret == AT_PARA_ERR)
            {
                rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
                ECOMM_TRACE(UNILOG_LWM2M, lwm2mCONFIG_1, P_SIG, 0, "parameter error CMD_CONFIG enable slp2");                
            }
            else
           {
                 rc = atcReply(reqHandle, AT_RC_OK, 0,NULL);
           }
            break;
        }

        case AT_READ_REQ:
        {
               if(serverLen == 0)
               {
                  rc = atcReply(reqHandle, AT_RC_OK, 0,NULL);
               }
               else
               {
                  if(pskIdLen == 0)
                  {
                     sprintf(rsp,"+QLACONFIG: 0,%s,%d,%s,%d,%d",server,port,enderpoint,lifetime,securityMode);
                  }
                  else
                  {
                     sprintf(rsp,"+QLACONFIG: 0,%s,%d,%s,%d,%d,%s,%s",server,port,enderpoint,lifetime,securityMode,pskId,psk);

                  }
				  rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE,rsp);	 
               }
             	break;
       	}
        case AT_EXEC_REQ:
        default:
        {
            rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_OPERATION_NOT_SUPPORT), NULL);
            break;
        }
    }

    return rc;
}


/**
  \fn          CmsRetId lwm2mCREATE(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   pAtCmdReq       hh
  \returns     CmsRetId
*/
CmsRetId  lwm2mQLAREG(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32 operaType = (UINT32)pAtCmdReq->operaType;
    
    lwm2mClientContext* lwm2m = NULL;
    slpManSlpState_t slpState = slpManGetLastSlpState();
    NmAtiGetNetInfoReq  getNetInfoReq;
    
    memset(&getNetInfoReq, 0, sizeof(NmAtiGetNetInfoReq));

    switch (operaType)
    {       
       
        case AT_EXEC_REQ:        
        {
            NmAtiSyncRet netStatus;
            NetmgrAtiSyncReq(NM_ATI_SYNC_GET_NET_INFO_REQ, (void *)&getNetInfoReq, &netStatus);
            if(netStatus.body.netInfoRet.netifInfo.netStatus != NM_NETIF_ACTIVATED)
            {
                ECOMM_TRACE(UNILOG_LWM2M, lwm2mCREATE_0, P_INFO, 0, "net status not activated");
                rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_NO_NETWORK), NULL);
                break;
            }           

            if((serverLen != 0)&&(enderpointLen != 0))
            {
                lwm2m = lwm2mGetFreeClient();
                if(lwm2m != NULL)
                {
                    lwm2m->server = malloc(serverLen+1);
                    memset(lwm2m->server, 0, serverLen+1);
                    memcpy(lwm2m->server, server, serverLen);

                    lwm2m->serverPort = port;
                    lwm2m->localPort = localPort;

                    lwm2m->enderpoint = malloc(enderpointLen+1);
                    memset(lwm2m->enderpoint, 0, enderpointLen+1);
                    memcpy(lwm2m->enderpoint, enderpoint, enderpointLen);

                    if(lifetime > 0)
                    {
                        lwm2m->lifetime = lifetime;
                    }
                    else
                    {
                        lwm2m->lifetime = DEFAULT_LIFE_TIME;
                    }
                    lwm2m->clientData = malloc(sizeof(lwm2mClientData));
                    if((pskIdLen>0) && (pskLen>0) && (securityMode == 0))
                    {
                        lwm2m->pskId = malloc(pskIdLen+1);
                        memset(lwm2m->pskId, 0, pskIdLen+1);
                        memcpy(lwm2m->pskId, pskId, pskIdLen);

                        lwm2m->psk = malloc(pskLen/2+1);
                        lwm2m->pskLen = pskLen/2;
                        memset(lwm2m->psk, 0, pskLen/2+1);
                        //getStrFromHex((UINT8*)lwm2m->psk, (CHAR*)psk, pskLen/2);
                        cmsHexStrToHex((UINT8*)lwm2m->psk, pskLen/2, (CHAR *)psk, pskLen);
                    }
                    else
                    {
                        lwm2m->pskId = 0;
                        lwm2m->psk = 0;
                    }
                    lwm2m->addressFamily = AF_INET;
                    lwm2m->readWriteSemph = xSemaphoreCreateBinary();
                    if(lwm2m->readWriteSemph == NULL)
                    {
                        lwm2mRemoveClient(lwm2m->lwm2mclientId);
                        rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_SEMPH_ERROR), NULL);
                        break;
                    }
                    lwm2m->reqHandle = reqHandle;
                    INT8 result = lwm2mCreate(lwm2m);
                    if(result < 0)
                    {
                        lwm2mRemoveClient(lwm2m->lwm2mclientId);
                        rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_CONFIG_ERROR), NULL);
                        break;
                    }
                    ECOMM_TRACE(UNILOG_LWM2M, lwm2mQREG_1, P_SIG, 0, "CMD_QREG disable slp2");
                    ECOMM_TRACE(UNILOG_LWM2M, lwm2mQREG_2, P_INFO, 0, "create lwm2m mainloop");
                    slpManPlatVoteDisableSleep(lwm2mSlpHandler, SLP_SLP2_STATE);
                    ret = lwm2mCreateMainLoop();
                    if(ret != LWM2M_ERRID_OK){
                        rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_INTER_ERROR), NULL);
                    }else{
                        result = lwm2mAthandleCreate();
                        if(result != LWM2M_ERRID_OK){
                            rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_INTER_ERROR), NULL);
                        }else{
                            rc = CMS_RET_SUCC;
                        }
                    }
                }
                else
                {
                    rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_NO_FREE_CLIENT), NULL);
                    ECOMM_TRACE(UNILOG_LWM2M, lwm2mQREG_3, P_SIG, 0, "no free client CMD_QREG enable slp2");
                    slpManPlatVoteEnableSleep(lwm2mSlpHandler, SLP_SLP2_STATE);
                }
            }
            else
            {
                rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
                ECOMM_TRACE(UNILOG_LWM2M, lwm2mQREG_4, P_SIG, 0, "parameter error CMD_QREG enable slp2");
                slpManPlatVoteEnableSleep(lwm2mSlpHandler, SLP_SLP2_STATE);
            }
            break;
        }

        case AT_READ_REQ:
        case AT_TEST_REQ:         
        default:
        {
            rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_OPERATION_NOT_SUPPORT), NULL);
            break;
        }
    }

    return rc;
}

/**
  \fn          CmsRetId lwm2mDELETE(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   pAtCmdReq       hh
  \returns     CmsRetId
*/
CmsRetId  lwm2mQLADELETE(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    INT32 lwm2mclientId = 0;
    lwm2mClientContext* lwm2m = NULL;
    slpManSlpState_t slpState = slpManGetLastSlpState();

    switch (operaType)
    {                
        case AT_EXEC_REQ: 
        {            
                lwm2m = lwm2mFindClient(lwm2mclientId);
                if(lwm2m == NULL || lwm2m->context == NULL)
                {
                    ECOMM_TRACE(UNILOG_LWM2M, lwm2mQLADEREG_1, P_INFO, 0, "no find client");
                    rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_NO_FIND_CLIENT), NULL);
                    break;
                }
                ECOMM_TRACE(UNILOG_LWM2M, lwm2mQLADEREG_2, P_SIG, 0, "CMD DELETE disable slp2");
                slpManPlatVoteDisableSleep(lwm2mSlpHandler, SLP_SLP2_STATE);
                lwm2m->reqHandle = reqHandle;
                
                INT32 result = lwm2mClientDelete(reqHandle, lwm2mclientId);
                if(result == CMS_RET_SUCC){
                    rc = CMS_RET_SUCC;
                }else{
                    rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_INTER_ERROR), NULL);
                }
           
            break;
        }

        case AT_TEST_REQ: 
        case AT_READ_REQ: 
        case AT_SET_REQ: 
        default:
        {
            rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_OPERATION_NOT_SUPPORT), NULL);
            break;
        }
    }

    return rc;
}

/**
  \fn          CmsRetId lwm2mADDOBJ(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   pAtCmdReq       hh
  \returns     CmsRetId
*/
CmsRetId  lwm2mQLAADDOBJ(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    INT32 lwm2mId,objectId,instanceId,resourceCount;
    UINT8 * resourceIds = NULL;
    UINT16 resourceIdsLen;
    lwm2mClientContext* lwm2m = NULL;

    switch (operaType)
    {
        case AT_TEST_REQ:         /* AT+LWM2MADDOBJ=? */
        {
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)"+QLAADDOBJ: (0-0xFFFF),(0-0xFFFF),(0-0xFF),\"<resourceIds>\"");
            break;
        }

        case AT_SET_REQ:              /* AT+LWM2MADDOBJ= */
        {
           // if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &lwm2mId, LWM2MADDOBJ_0_ID_MIN, LWM2MADDOBJ_0_ID_MAX, LWM2MADDOBJ_0_ID_DEF)) != AT_PARA_ERR)
           lwm2mId = 0;          
            {
                lwm2m = lwm2mFindClient(lwm2mId);
                if(lwm2m == NULL || lwm2m->context == NULL)
                {
                    ECOMM_TRACE(UNILOG_LWM2M, lwm2mQLAADDOBJ_1, P_INFO, 0, "no find client");
                    rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_NO_FIND_CLIENT), NULL);
                    break;
                }
                if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &objectId, LWM2MADDOBJ_1_OBJID_MIN, LWM2MADDOBJ_1_OBJID_MAX, LWM2MADDOBJ_1_OBJID_DEF)) != AT_PARA_ERR)
                {
                    if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &instanceId, LWM2MADDOBJ_2_INSTID_MIN, LWM2MADDOBJ_2_INSTID_MAX, LWM2MADDOBJ_2_INSTID_DEF)) != AT_PARA_ERR)
                    {
                        if((ret = atGetNumValue(pAtCmdReq->pParamList, 2, &resourceCount, LWM2MADDOBJ_3_RESOURCECOUNT_MIN, LWM2MADDOBJ_3_RESOURCECOUNT_MAX, LWM2MADDOBJ_3_RESOURCECOUNT_DEF)) != AT_PARA_ERR)
                        {
                            resourceIds = malloc(resourceCount*5+1);
                            memset(resourceIds, 0, resourceCount*5+1);

                            if((ret = atGetStrValue(pAtCmdReq->pParamList, 3, resourceIds, (resourceCount*6+1), &resourceIdsLen , (CHAR *)LWM2MADDOBJ_4_RESID_STR_DEF)) != AT_PARA_ERR)
                            {
                                ret = AT_PARA_OK;
                            }
                        }
                    }
                }
            }

            if(ret == AT_PARA_OK){
                ECOMM_TRACE(UNILOG_LWM2M, lwm2mQLAADDOBJ_2, P_SIG, 0, "CMD_ADDOBJ disable slp2");
                lwm2m->reqHandle = reqHandle;
                slpManPlatVoteDisableSleep(lwm2mSlpHandler, SLP_SLP2_STATE);
                lwm2mAddobjCmd* pCmd = malloc(sizeof(lwm2mAddobjCmd));
                memset(pCmd,0,sizeof(lwm2mAddobjCmd));
                pCmd->objectid = objectId;
                pCmd->instanceId = instanceId;
                pCmd->resourceIds = resourceIds;
                pCmd->resourceCount = resourceCount;
                rc = lwm2mClientAddobj(reqHandle, lwm2mId, pCmd);
            }
            break;
        }
        default:
        {
            rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_OPERATION_NOT_SUPPORT), NULL);
            break;
        }
    }

    return rc;
}


/**
  \fn          CmsRetId lwm2mADDOBJ(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   pAtCmdReq       hh
  \returns     CmsRetId
*/
lwm2mAddobjCmd BC260Y_Cmd={0};
CmsRetId  BC260Y_lwm2mQLAADDOBJ(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    INT32 lwm2mId,objectId,instanceId,resourceCount;
    UINT8 * resourceIds = NULL;
    UINT16 resourceIdsLen;
    lwm2mClientContext* lwm2m = NULL;


    switch (operaType)
    {
//        case AT_TEST_REQ:         /* AT+LWM2MADDOBJ=? */
//        {
//            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)"+QLAADDOBJ: (0-0xFFFF),(0-0xFFFF),(0-0xFF),\"<resourceIds>\"");
//            break;
//        }

		case AT_READ_REQ:  /* AT+LWM2MADDOBJ? */
		{
			if(BC260Y_Cmd.resourceCount != 0)
			{
				char buf[128]={0};
				sprintf(buf,"+QLAADDOBJ:%d,%d,%d,0\r\n",BC260Y_Cmd.objectid,BC260Y_Cmd.instanceId,BC260Y_Cmd.resourceCount);
				rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE,buf);
			}
			else
			{
				rc = atcReply(reqHandle,AT_RC_OK,ATC_SUCC_CODE,(CHAR*)"+QLAADDOBJ: , , , \r\n");
			}
			break;
		}
        case AT_SET_REQ:              /* AT+LWM2MADDOBJ= */
        {
           // if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &lwm2mId, LWM2MADDOBJ_0_ID_MIN, LWM2MADDOBJ_0_ID_MAX, LWM2MADDOBJ_0_ID_DEF)) != AT_PARA_ERR)
           lwm2mId = 0;          
            {
                lwm2m = lwm2mFindClient(lwm2mId);
                if(lwm2m == NULL || lwm2m->context == NULL)
                {
                    ECOMM_TRACE(UNILOG_LWM2M, lwm2mQLAADDOBJ_1, P_INFO, 0, "no find client");
                    rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_NO_FIND_CLIENT), NULL);
                    break;
                }
                if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &objectId, LWM2MADDOBJ_1_OBJID_MIN, LWM2MADDOBJ_1_OBJID_MAX, LWM2MADDOBJ_1_OBJID_DEF)) != AT_PARA_ERR)
                {
                    if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &instanceId, LWM2MADDOBJ_2_INSTID_MIN, LWM2MADDOBJ_2_INSTID_MAX, LWM2MADDOBJ_2_INSTID_DEF)) != AT_PARA_ERR)
                    {
                        if((ret = atGetNumValue(pAtCmdReq->pParamList, 2, &resourceCount, LWM2MADDOBJ_3_RESOURCECOUNT_MIN, LWM2MADDOBJ_3_RESOURCECOUNT_MAX, LWM2MADDOBJ_3_RESOURCECOUNT_DEF)) != AT_PARA_ERR)
                        {
                            resourceIds = malloc(resourceCount*5+1);
                            memset(resourceIds, 0, resourceCount*5+1);

                            if((ret = atGetStrValue(pAtCmdReq->pParamList, 3, resourceIds, (resourceCount*6+1), &resourceIdsLen , (CHAR *)LWM2MADDOBJ_4_RESID_STR_DEF)) != AT_PARA_ERR)
                            {
                                ret = AT_PARA_OK;
                            }
                        }
                    }
                }
            }

            if(ret == AT_PARA_OK){
                ECOMM_TRACE(UNILOG_LWM2M, lwm2mQLAADDOBJ_2, P_SIG, 0, "CMD_ADDOBJ disable slp2");
                lwm2m->reqHandle = reqHandle;
                slpManPlatVoteDisableSleep(lwm2mSlpHandler, SLP_SLP2_STATE);
                lwm2mAddobjCmd* pCmd = malloc(sizeof(lwm2mAddobjCmd));
                memset(pCmd,0,sizeof(lwm2mAddobjCmd));
                pCmd->objectid = objectId;
                pCmd->instanceId = instanceId;
                pCmd->resourceIds = resourceIds;
                pCmd->resourceCount = resourceCount;
				memset(&BC260Y_Cmd,0,sizeof(lwm2mAddobjCmd));
				BC260Y_Cmd.objectid=objectId;
				BC260Y_Cmd.instanceId=instanceId;
				//BC260Y_Cmd.resourceIds=resourceIds;
				//strcpy(BC260Y_Cmd.resourceIds,resourceIds);
				BC260Y_Cmd.resourceCount=resourceCount;
                rc = lwm2mClientAddobj(reqHandle, lwm2mId, pCmd);
            }
            break;
        }
        default:
        {
            rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_OPERATION_NOT_SUPPORT), NULL);
            break;
        }
    }

    return rc;
}

/**
  \fn          CmsRetId lwm2mDELOBJ(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   pAtCmdReq       hh
  \returns     CmsRetId
*/
CmsRetId  lwm2mQLADELOBJ(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    INT32 lwm2mclientId, objId;
    lwm2mClientContext* lwm2m = NULL;

    switch (operaType)
    {
       #ifndef  FEATURE_BC260Y_AT_ENABLE
        case AT_TEST_REQ:         /* AT+QLADELOBJ=? */
        {
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)"+QLADELOBJ: (0-0xFFFF)");
            break;
        }
       #endif
        case AT_SET_REQ:      /* AT+QLADELOBJ                                                                                                                                                                             = */
        {
            lwm2mclientId = 0;
            if(1)
            {
                lwm2m = lwm2mFindClient(lwm2mclientId);
                if(lwm2m == NULL || lwm2m->context == NULL)
                {
                    rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_NO_FIND_CLIENT), NULL);
                    break;
                }
                if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &objId, LWM2MDELOBJ_1_OBJID_MIN, LWM2MDELOBJ_1_OBJID_MAX, LWM2MDELOBJ_1_OBJID_DEF)) != AT_PARA_ERR)
                {
                    if(objId == 0 || objId == 1 || objId == 3)
                    {
                        rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_OPERATION_NOT_SUPPORT), NULL);
                        break;
                    }
                    lwm2m->reqHandle = reqHandle;
                    slpManPlatVoteDisableSleep(lwm2mSlpHandler, SLP_SLP2_STATE);
                    rc = lwm2mClientDelobj(reqHandle, lwm2mclientId, objId);
                }
            }

            if(ret == AT_PARA_ERR)
            {
                rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
            }

            break;
        }
		#ifdef FEATURE_BC260Y_AT_ENABLE
		 case AT_TEST_REQ:         /* AT+QLADELOBJ=? */
		#endif
        case AT_READ_REQ:
        case AT_EXEC_REQ:
        default:
        {
            rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_OPERATION_NOT_SUPPORT), NULL);
            break;
        }
    }

    return rc;
}

/**
  \fn          CmsRetId lwm2mREADCONF(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   pAtCmdReq       hh
  \returns     CmsRetId
*/
CmsRetId  lwm2mQLARDRSP(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    INT32 lwm2mclientId, result,objId, instid, resId, valueType, valueLen,index;
    UINT8 * values = NULL;
    UINT16 valuesLen = 0;
    UINT8 * buffer = NULL;
    lwm2mClientContext* lwm2m = NULL;
    lwm2m_data_t* dataP = NULL;
    BOOL paramInvalid = FALSE;

    switch (operaType)
    {
    	#ifndef FEATURE_BC260Y_AT_ENABLE
        case AT_TEST_REQ:         /* AT+QLARDRSP=? */
        {
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)"+QLARDRSP: (0),(1,11,12,14,14,15),(0-0xFFFF),(0-0xFFFF),(0-0xFFFF),(1-5),(1-40),\"<value>\",(0)");
            break;
        }
		#endif
		
        case AT_SET_REQ:      /* AT+QLARDRSP                                                                                                                                                                             = */
        {
            if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &lwm2mclientId, LWM2MRDRSP_0_ID_MIN, LWM2MRDRSP_0_ID_MAX, LWM2MRDRSP_0_ID_DEF)) != AT_PARA_ERR)
            {
                lwm2m = lwm2mFindClient(lwm2mclientId);
                if(lwm2m == NULL || lwm2m->context == NULL)
                {
                    rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_NO_FIND_CLIENT), NULL);
                    break;
                }

                if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &result, LWM2MRDRSP_1_RESULT_MIN, LWM2MRDRSP_1_RESULT_MAX, LWM2MRDRSP_1_RESULT_DEF)) != AT_PARA_ERR)
                {
                       if((result != 1) && (result != 11)&& (result != 12)&& (result != 13)&& (result != 14)&& (result != 15))
                        {
                            rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
                            break;
                        }
                    if((ret = atGetNumValue(pAtCmdReq->pParamList, 2, &objId, LWM2MRDRSP_2_OBJID_MIN, LWM2MRDRSP_2_OBJID_MAX, LWM2MRDRSP_2_OBJID_DEF)) != AT_PARA_ERR)
                    {
                        if((ret = atGetNumValue(pAtCmdReq->pParamList, 3, &instid, LWM2MRDRSP_3_INSTID_MIN, LWM2MRDRSP_3_INSTID_MAX, LWM2MRDRSP_3_INSTID_DEF)) != AT_PARA_ERR)
                        {
                            if((ret = atGetNumValue(pAtCmdReq->pParamList, 4, &resId, LWM2MRDRSP_4_RESOURCEID_MIN, LWM2MRDRSP_4_RESOURCEID_MAX, LWM2MRDRSP_4_RESOURCEID_DEF)) != AT_PARA_ERR)
                            {
                                if((ret = atGetNumValue(pAtCmdReq->pParamList, 5, &valueType, LWM2MRDRSP_5_TYPE_MIN, LWM2MRDRSP_5_TYPE_MAX, LWM2MRDRSP_5_TYPE_DEF)) != AT_PARA_ERR)
                                {
                                    if((ret = atGetNumValue(pAtCmdReq->pParamList, 6, &valueLen, LWM2MRDRSP_6_LEN_MIN, LWM2MRDRSP_6_LEN_MAX, LWM2MRDRSP_6_LEN_DEF)) != AT_PARA_ERR)
                                    {
                                        if(valueType == VALUE_TYPE_OPAQUE && valueLen%2 == 1)
                                        {
                                            rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
                                            break;
                                        }
                                        values = malloc(valueLen+1);
                                        memset(values, 0, valueLen+1);
                                        if((ret = atGetStrValue(pAtCmdReq->pParamList, 7, values, (valueLen+1), &valuesLen , (CHAR *)LWM2MRDRSP_7_VALUE_DEF)) != AT_PARA_ERR)
                                        {
                                            rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
                                            break;
                                        }
                                        if((ret = atGetNumValue(pAtCmdReq->pParamList, 8, &valueLen, LWM2MRDRSP_8_INDEX_MIN, LWM2MRDRSP_8_INDEX_MAX, LWM2MRDRSP_8_INDEX_DEF)) != AT_PARA_ERR)
                                        {
                                            rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
                                            break;
                                         }
                                    }
                                }
                            }
                        }
                    }
                }
             }
            if(ret == AT_PARA_ERR)
            {
                rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
                break;
            }

            dataP = lwm2m_data_new(1);
            dataP->id = resId;
            /*valuetype start 0*/
            valueType -=1;
            switch (valueType) {
                case VALUE_TYPE_STRING:
                    lwm2m_data_encode_string((CHAR*)values, dataP);
                    break;
                case VALUE_TYPE_OPAQUE:
                    buffer = malloc(valueLen / 2);
                    //getStrFromHex(buffer, (CHAR*)value, valueLen / 2);
                    cmsHexStrToHex(buffer, valueLen/2, (CHAR *)values, valueLen);
                    lwm2m_data_encode_opaque(buffer, valueLen / 2, dataP);
                    free(buffer);
                    break;
                case VALUE_TYPE_INTEGER:
                    if(cmsBePureIntStr((CHAR*)values))
                    {
                        lwm2m_data_encode_int(atoi((CHAR*)values), dataP);
                    }
                    else
                    {
                        paramInvalid = TRUE;
                    }
                    break;
                case VALUE_TYPE_FLOAT:
                    lwm2m_data_encode_float(atof((CHAR*)values), dataP);
                    break;
                case VALUE_TYPE_BOOL:
                    lwm2m_data_encode_bool((atoi((CHAR*)values) == 0) ? FALSE : TRUE, dataP);
                    break;
                default:
                    dataP->type = LWM2M_TYPE_UNDEFINED;
                    break;
            }

            if(paramInvalid == FALSE)
            {
                if(lwm2m->readResultList != NULL)
                {
                    lwm2m_data_free(lwm2m->readResultCount, lwm2m->readResultList);
                }

                lwm2m->readResultList = dataP;
                lwm2m->readResultCount = 1;
                rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
            }
            else
            {
                if(dataP)
                {
                    lwm2m_data_free(1, dataP);
                    lwm2m->readResultCount = 0;
                    lwm2m->readResultList = NULL;
                }
                rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
            }

            xSemaphoreGive(lwm2m->readWriteSemph);
            slpManPlatVoteEnableSleep(lwm2mSlpHandler, SLP_SLP2_STATE);
            break;
        }

		#ifdef FEATURE_BC260Y_AT_ENABLE
			 case AT_TEST_REQ:         /* AT+QLARDRSP=? */
		#endif
        case AT_READ_REQ:
        case AT_EXEC_REQ:
        default:
        {
            rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_OPERATION_NOT_SUPPORT), NULL);
            break;
        }
    }
    if(values)
        free(values);
    return rc;
}

/**
  \fn          CmsRetId lwm2mWRITECONF(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   pAtCmdReq       hh
  \returns     CmsRetId
*/
CmsRetId  lwm2mQLAWRRSP(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    INT32 lwm2mclientId, result;
    lwm2mClientContext* lwm2m = NULL;

    switch (operaType)
    {
    	#ifndef FEATURE_WAKAAMA_ENABLE
        case AT_TEST_REQ:         /* AT+QLAWRRSP=? */
        {
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)"+QLAWRRSP: (0),(0-0xFF)");
            break;
        }
		#endif 
		
        case AT_SET_REQ:      /* AT+QLAWRRSP                                                                                                                                                                             = */
        {
            if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &lwm2mclientId, LWM2MWRRSP_0_ID_MIN, LWM2MWRRSP_0_ID_MAX, LWM2MWRRSP_0_ID_DEF)) != AT_PARA_ERR)
            {
                lwm2m = lwm2mFindClient(lwm2mclientId);
                if(lwm2m == NULL || lwm2m->context == NULL)
                {
                    rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_NO_FIND_CLIENT), NULL);
                    break;
                }

                if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &result, LWM2MWRRSP_1_RET_MIN, LWM2MWRRSP_1_RET_MAX, LWM2MWRRSP_1_RET_DEF)) != AT_PARA_ERR)
                {
                    if((result == 2) || (result == 11) ||(result == 12) ||(result == 13) ||(result == 14))
                    {
                        if(result == 2)
                       {
                            result = 68;
                       }
                        else   if(result == 13)
                       {
                             result = 132;
                        }
                        else
                       {
                             result = 140;
                        }
                        lwm2m->writeResult = result;
                        xSemaphoreGive(lwm2m->readWriteSemph);
                        ret = AT_PARA_OK;
                        }
                }
            }

            if(ret == AT_PARA_OK)
            {
                rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
            }
            else
            {
                rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
            }

            break;
        }

		#ifdef FEATURE_WAKAAMA_ENABLE
		 case AT_TEST_REQ:         /* AT+QLAWRRSP=? */
		#endif
        case AT_READ_REQ:
        case AT_EXEC_REQ:
        default:
        {
            rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_OPERATION_NOT_SUPPORT), NULL);
            break;
        }
    }
    return rc;
}

/**
  \fn          CmsRetId lwm2mEXECUTECONF(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   pAtCmdReq       hh
  \returns     CmsRetId
*/
CmsRetId  lwm2mQLAEXERSP(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    INT32 lwm2mclientId, result;
    lwm2mClientContext* lwm2m = NULL;

    switch (operaType)
    {
    	#ifndef FEATURE_BC260Y_AT_ENABLE
        case AT_TEST_REQ:         /* AT+QLAEXERSP=? */
        {
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)"+QLAEXERSP: (0),(0-0xFF)");
            break;
        }
		#endif 

        case AT_SET_REQ:      /* AT+QLAEXERSP                                                                                                                                                                             = */
        {
            if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &lwm2mclientId, LWM2MEXERSP_0_ID_MIN, LWM2MEXERSP_0_ID_MAX, LWM2MEXERSP_0_ID_DEF)) != AT_PARA_ERR)
            {
                lwm2m = lwm2mFindClient(lwm2mclientId);
                if(lwm2m == NULL || lwm2m->context == NULL)
                {
                    rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_NO_FIND_CLIENT), NULL);
                    break;
                }

                if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &result, LWM2MEXERSP_1_RET_MIN, LWM2MEXERSP_1_RET_MAX, LWM2MEXERSP_1_RET_DEF)) != AT_PARA_ERR)
                {
                    if((result == 2) || (result == 11) ||(result == 12) ||(result == 13) ||(result == 14))
                    {
                        if(result == 2)
                       {
                            result = 68;
                       }
                        else   if(result == 13)
                       {
                             result = 132;
                        }
                        else
                       {
                             result = 140;
                        }
                     
                        lwm2m->writeResult = result;
                        xSemaphoreGive(lwm2m->readWriteSemph);
                        ret = AT_PARA_OK;
                  }
                }
            }

            if(ret == AT_PARA_OK)
            {
                rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
            }
            else
            {
                rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
            }

            break;
        }
		#ifdef FEATURE_BC260Y_AT_ENABLE
			case AT_TEST_REQ:         /* AT+QLAEXERSP=? */
		#endif
        case AT_READ_REQ:
        case AT_EXEC_REQ:
        default:
        {
            rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_OPERATION_NOT_SUPPORT), NULL);
            break;
        }
    }
    return rc;
}

/**
  \fn          CmsRetId lwm2mNOTIFY(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   pAtCmdReq       hh
  \returns     CmsRetId
*/
CmsRetId  lwm2mQLANOTIFY(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    INT32 lwm2mclientId, objId, instid, resId, valueType, valueLen,index,ack;
    UINT8 * values = NULL;
    UINT8 * buffer = NULL;
    BOOL paramInvalid = FALSE;
    lwm2m_data_t* dataP = NULL;
    lwm2mClientContext* lwm2m = NULL;
    lwm2m_context_t* contextP = NULL;
    lwm2m_uri_t uri = {0};
    UINT16 length = 0;

    switch (operaType)
    {
    #ifndef FEATURE_BC260Y_AT_ENABLE
        case AT_TEST_REQ:         /* AT+QLANOTIFY=? */
        {
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)"+QLANOTIFY: (0-0xFF),(0-0xFF),(0-0xFF),(1-5),(0-40),\"<value>\",(0),[0-1]");
            break;
        }
	#endif
        case AT_SET_REQ:      /* AT+QLANOTIFY                                                                                                                                                                             = */
        {
            lwm2mclientId = 0;
            
                lwm2m = lwm2mFindClient(lwm2mclientId);
                if(lwm2m == NULL || lwm2m->context == NULL)
                {
                    ECOMM_TRACE(UNILOG_LWM2M, lwm2mNOTIFY_0, P_INFO, 0, "no find client");
                    rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_NO_FIND_CLIENT), NULL);
                    break;
                }
                if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &objId, LWM2MNOTIFY_0_OBJID_MIN, LWM2MNOTIFY_0_OBJID_MAX, LWM2MNOTIFY_0_OBJID_DEF)) != AT_PARA_ERR)
                {
                    if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &instid, LWM2MNOTIFY_1_INSTID_MIN, LWM2MNOTIFY_1_INSTID_MAX, LWM2MNOTIFY_1_INSTID_DEF)) != AT_PARA_ERR)
                    {
                        if((ret = atGetNumValue(pAtCmdReq->pParamList, 2, &resId, LWM2MNOTIFY_2_RESOURCECOUNT_MIN, LWM2MNOTIFY_2_RESOURCECOUNT_MAX, LWM2MNOTIFY_2_RESOURCECOUNT_DEF)) != AT_PARA_ERR)
                        {
                            if((ret = atGetNumValue(pAtCmdReq->pParamList, 3, &valueType, LWM2MNOTIFY_3_TYPE_MIN, LWM2MNOTIFY_3_TYPE_MAX, LWM2MNOTIFY_3_TYPE_DEF)) != AT_PARA_ERR)
                            {
                                if((ret = atGetNumValue(pAtCmdReq->pParamList, 4, &valueLen, LWM2MNOTIFY_4_LEN_MIN, LWM2MNOTIFY_4_LEN_MAX, LWM2MNOTIFY_4_LEN_DEF)) != AT_PARA_ERR)
                                {
                                    if(valueType == VALUE_TYPE_OPAQUE && valueLen%2 == 1)
                                    {
                                        rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
                                        break;
                                    }
                                    values = malloc(valueLen+1);
                                    memset(values, 0, valueLen+1);
                                    if((ret = atGetStrValue(pAtCmdReq->pParamList, 5, values, valueLen+1, &length , (CHAR *)LWM2MNOTIFY_5_VALUE_DEF)) == AT_PARA_ERR)
                                    {
                                         rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
                                        break;
                                    }
                                    if((ret = atGetNumValue(pAtCmdReq->pParamList, 6, &index, LWM2MNOTIFY_6_INDEX_MIN, LWM2MNOTIFY_6_INDEX_MAX, LWM2MNOTIFY_6_INDEX_DEF)) == AT_PARA_ERR)
                                    {
                                         rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
                                        break;
                                     }

                                    if((ret = atGetNumValue(pAtCmdReq->pParamList, 7, &ack, LWM2MNOTIFY_7_ACK_MIN, LWM2MNOTIFY_7_ACK_MAX, LWM2MNOTIFY_7_ACK_DEF)) == AT_PARA_ERR)
                                    {
                                         rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
                                        break;
                                     }
                                    
                                }
                            }
                        }
                    }
                }
            

            if(ret == AT_PARA_ERR)
            {
                rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
                break;
            }

            if(valueLen > 0){
                dataP = lwm2m_data_new(1);
                ECOMM_TRACE(UNILOG_LWM2M, lwm2mNOTIFY_1, P_INFO, 1, "create new dataP=%x",dataP);
                dataP->id = resId;
                /*valuetype start 0*/
                valueType -=1;
                switch (valueType) {
                    case VALUE_TYPE_STRING:
                        lwm2m_data_encode_string((CHAR*)values, dataP);
                        break;
                    case VALUE_TYPE_OPAQUE:
                        buffer = malloc(valueLen / 2);
                        //getStrFromHex(buffer, (CHAR*)value, valueLen / 2);
                        cmsHexStrToHex(buffer, valueLen/2, (CHAR *)values, valueLen);
                        lwm2m_data_encode_opaque(buffer, valueLen / 2, dataP);
                        free(buffer);
                        break;
                    case VALUE_TYPE_INTEGER:
                        if(cmsBePureIntStr((CHAR*)values))
                        {
                            lwm2m_data_encode_int(atoi((CHAR*)values), dataP);
                        }
                        else
                        {
                            paramInvalid = TRUE;
                        }
                        break;
                    case VALUE_TYPE_FLOAT:
                        lwm2m_data_encode_float(atof((CHAR*)values), dataP);
                        break;
                    case VALUE_TYPE_BOOL:
                        lwm2m_data_encode_bool((atoi((CHAR*)values) == 0) ? FALSE : TRUE, dataP);
                        break;
                    default:
                        dataP->type = LWM2M_TYPE_UNDEFINED;
                        break;
                }
            }

            if(paramInvalid == FALSE)
            {
                contextP = lwm2m->context;
                uri.objectId = objId;
                uri.flag = LWM2M_URI_FLAG_OBJECT_ID;
                if(instid != -1)
                {
                    uri.instanceId = instid;
                    uri.flag = LWM2M_URI_FLAG_INSTANCE_ID;
                }
                if(resId != -1)
                {
                    uri.resourceId = resId;
                    uri.flag = LWM2M_URI_FLAG_RESOURCE_ID;
                }
                contextP->notifyDataP = dataP;
                ECOMM_TRACE(UNILOG_LWM2M, lwm2mNOTIFY_2, P_INFO, 0, "has prepare notifyDataP, disable slp2");
                slpManPlatVoteDisableSleep(lwm2mSlpHandler, SLP_SLP2_STATE);
                rc = lwm2mClientNotify(reqHandle, lwm2mclientId, &uri);
            }
            else
            {
                if(dataP)
                {
                    lwm2m_data_free(1, dataP);
                }
                rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
                break;
            }

            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
            break;
        }
        case AT_READ_REQ:
        case AT_EXEC_REQ:
        default:
        {
            rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_OPERATION_NOT_SUPPORT), NULL);
            break;
        }
    }
    if(values)
        free(values);
    return rc;
}

/**
  \fn          CmsRetId lwm2mUPDATE(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   pAtCmdReq       hh
  \returns     CmsRetId
*/
CmsRetId  lwm2mQLAUPDATE(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    INT32 lwm2mclientId, withObj;
    lwm2mClientContext* lwm2m = NULL;

    switch (operaType)
    {
        case AT_TEST_REQ:         /* AT+QLAUPDATE=? */
        {
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)"+QLAUPDATE: (0)");
            break;
        }

        case AT_SET_REQ:      /* AT+QLAUPDATE                                                                                                                                                                            = */
        {
            if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &lwm2mclientId, LWM2MUPDATE_0_ID_MIN, LWM2MUPDATE_0_ID_MAX, LWM2MUPDATE_0_ID_DEF)) != AT_PARA_ERR)
            {
                lwm2m = lwm2mFindClient(lwm2mclientId);
                if(lwm2m == NULL || lwm2m->context == NULL)
                {
                    rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_NO_FIND_CLIENT), NULL);
                    break;
                }
                if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &withObj, LWM2MUPDATE_1_WITHOBJ_MIN, LWM2MUPDATE_1_WITHOBJ_MAX, LWM2MUPDATE_1_WITHOBJ_DEF)) != AT_PARA_ERR)
                {
                    ECOMM_TRACE(UNILOG_LWM2M, lwm2mQLAUPDATE_2, P_SIG, 0, "disable slp2");
                    slpManPlatVoteDisableSleep(lwm2mSlpHandler, SLP_SLP2_STATE);
                }
            }

            if(ret == AT_PARA_ERR)
            {
                rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
                break;
            }
            lwm2m->reqHandle = reqHandle;
            INT32 result = lwm2mClientUpdate(reqHandle,lwm2mclientId,(UINT8)withObj);
            if(result == CMS_RET_SUCC){
                rc = CMS_RET_SUCC;
            }else{
                rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_INTER_ERROR), NULL);
            }
            break;
        }
        case AT_READ_REQ:
        case AT_EXEC_REQ:
        default:
        {
            rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_OPERATION_NOT_SUPPORT), NULL);
            break;
        }
    }
    return rc;
}


/**
  \fn          CmsRetId lwm2mUPDATE(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   pAtCmdReq       hh
  \returns     CmsRetId
*/
CmsRetId  BC260Y_lwm2mQLAUPDATE(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    INT32 lwm2mclientId, withObj;
    lwm2mClientContext* lwm2m = NULL;

    switch (operaType)
    {
        case AT_SET_REQ:      /* AT+QLAUPDATE                                                                                                                                                                            = */
        {
            if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &lwm2mclientId, LWM2MUPDATE_0_ID_MIN, LWM2MUPDATE_0_ID_MAX, LWM2MUPDATE_0_ID_DEF)) != AT_PARA_ERR)
            {
                lwm2m = lwm2mFindClient(lwm2mclientId);
                if(lwm2m == NULL || lwm2m->context == NULL)
                {
                    rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_NO_FIND_CLIENT), NULL);
                    break;
                }
                if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &withObj, LWM2MUPDATE_1_WITHOBJ_MIN, LWM2MUPDATE_1_WITHOBJ_MAX, LWM2MUPDATE_1_WITHOBJ_DEF)) != AT_PARA_ERR)
                {
                    ECOMM_TRACE(UNILOG_LWM2M, lwm2mQLAUPDATE_2, P_SIG, 0, "disable slp2");
                    slpManPlatVoteDisableSleep(lwm2mSlpHandler, SLP_SLP2_STATE);
                }
            }

            if(ret == AT_PARA_ERR)
            {
                rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
                break;
            }
            lwm2m->reqHandle = reqHandle;
            INT32 result = lwm2mClientUpdate(reqHandle,lwm2mclientId,(UINT8)withObj);
            if(result == CMS_RET_SUCC){
                rc = CMS_RET_SUCC;
            }else{
                rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_INTER_ERROR), NULL);
            }
            break;
        }
		
		case AT_TEST_REQ:         /* AT+QLAUPDATE=? */
        case AT_READ_REQ:
        case AT_EXEC_REQ:
        default:
        {
            rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_OPERATION_NOT_SUPPORT), NULL);
            break;
        }
    }
    return rc;
}



CmsRetId  lwm2mQLAOBSRRSP(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    INT32 lwm2mclientId, result,objId, instid, resId, valueType, valueLen,index;
    UINT8 * values = NULL;
    UINT16 valuesLen = 0;
    UINT8 * buffer = NULL;
    lwm2mClientContext* lwm2m = NULL;
    lwm2m_data_t* dataP = NULL;
    BOOL paramInvalid = FALSE;
    lwm2m_context_t* contextP = NULL;
    lwm2m_uri_t uri = {0};

    switch (operaType)
    {
    	#ifndef FEATURE_BC260Y_AT_ENABLE
        case AT_TEST_REQ:         /* AT+QLAOBSRSP=? */
        {
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)"+QLAOBSRSP: (0),(1,11,12,14,14,15),(0-0xFFFF),(0-0xFFFF),(0-0xFFFF),(1-5),(1-40),\"<value>\",(0)");
            break;
        }
		#endif
		
        case AT_SET_REQ:      /* AT+QLAOBSRSP                                                                                                                                                                             = */
        {
            if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &lwm2mclientId, LWM2MRDRSP_0_ID_MIN, LWM2MRDRSP_0_ID_MAX, LWM2MRDRSP_0_ID_DEF)) != AT_PARA_ERR)
            {
                lwm2m = lwm2mFindClient(lwm2mclientId);
                if(lwm2m == NULL || lwm2m->context == NULL)
                {
                    rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_NO_FIND_CLIENT), NULL);
                    break;
                }

                if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &result, LWM2MRDRSP_1_RESULT_MIN, LWM2MRDRSP_1_RESULT_MAX, LWM2MRDRSP_1_RESULT_DEF)) != AT_PARA_ERR)
                {
                       if((result != 1) && (result != 11)&& (result != 12)&& (result != 13)&& (result != 14)&& (result != 15))
                        {
                            rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
                            break;
                        }
                    if((ret = atGetNumValue(pAtCmdReq->pParamList, 2, &objId, LWM2MRDRSP_2_OBJID_MIN, LWM2MRDRSP_2_OBJID_MAX, LWM2MRDRSP_2_OBJID_DEF)) != AT_PARA_ERR)
                    {
                        if((ret = atGetNumValue(pAtCmdReq->pParamList, 3, &instid, LWM2MRDRSP_3_INSTID_MIN, LWM2MRDRSP_3_INSTID_MAX, LWM2MRDRSP_3_INSTID_DEF)) != AT_PARA_ERR)
                        {
                            if((ret = atGetNumValue(pAtCmdReq->pParamList, 4, &resId, LWM2MRDRSP_4_RESOURCEID_MIN, LWM2MRDRSP_4_RESOURCEID_MAX, LWM2MRDRSP_4_RESOURCEID_DEF)) != AT_PARA_ERR)
                            {
                                if((ret = atGetNumValue(pAtCmdReq->pParamList, 5, &valueType, LWM2MRDRSP_5_TYPE_MIN, LWM2MRDRSP_5_TYPE_MAX, LWM2MRDRSP_5_TYPE_DEF)) != AT_PARA_ERR)
                                {
                                    if((ret = atGetNumValue(pAtCmdReq->pParamList, 6, &valueLen, LWM2MRDRSP_6_LEN_MIN, LWM2MRDRSP_6_LEN_MAX, LWM2MRDRSP_6_LEN_DEF)) != AT_PARA_ERR)
                                    {
                                        if(valueType == VALUE_TYPE_OPAQUE && valueLen%2 == 1)
                                        {
                                            rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
                                            break;
                                        }
                                        values = malloc(valueLen+1);
                                        memset(values, 0, valueLen+1);
                                        if((ret = atGetStrValue(pAtCmdReq->pParamList, 7, values, (valueLen+1), &valuesLen , (CHAR *)LWM2MRDRSP_7_VALUE_DEF)) != AT_PARA_ERR)
                                        {
                                            rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
                                            break;
                                        }
                                        if((ret = atGetNumValue(pAtCmdReq->pParamList, 8, &valueLen, LWM2MRDRSP_8_INDEX_MIN, LWM2MRDRSP_8_INDEX_MAX, LWM2MRDRSP_8_INDEX_DEF)) != AT_PARA_ERR)
                                        {
                                            rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
                                            break;
                                         }
                                    }
                                }
                            }
                        }
                    }
                }
             }
            if(ret == AT_PARA_ERR)
            {
                rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
                break;
            }

            dataP = lwm2m_data_new(1);
            dataP->id = resId;
            /*valuetype start 0*/
            valueType -=1;
            switch (valueType) {
                case VALUE_TYPE_STRING:
                    lwm2m_data_encode_string((CHAR*)values, dataP);
                    break;
                case VALUE_TYPE_OPAQUE:
                    buffer = malloc(valueLen / 2);
                    //getStrFromHex(buffer, (CHAR*)value, valueLen / 2);
                    cmsHexStrToHex(buffer, valueLen/2, (CHAR *)values, valueLen);
                    lwm2m_data_encode_opaque(buffer, valueLen / 2, dataP);
                    free(buffer);
                    break;
                case VALUE_TYPE_INTEGER:
                    if(cmsBePureIntStr((CHAR*)values))
                    {
                        lwm2m_data_encode_int(atoi((CHAR*)values), dataP);
                    }
                    else
                    {
                        paramInvalid = TRUE;
                    }
                    break;
                case VALUE_TYPE_FLOAT:
                    lwm2m_data_encode_float(atof((CHAR*)values), dataP);
                    break;
                case VALUE_TYPE_BOOL:
                    lwm2m_data_encode_bool((atoi((CHAR*)values) == 0) ? FALSE : TRUE, dataP);
                    break;
                default:
                    dataP->type = LWM2M_TYPE_UNDEFINED;
                    break;
            }

            if(paramInvalid == FALSE)
            {
                contextP = lwm2m->context;
                uri.objectId = objId;
                uri.flag = LWM2M_URI_FLAG_OBJECT_ID;
                if(instid != -1)
                {
                    uri.instanceId = instid;
                    uri.flag = LWM2M_URI_FLAG_INSTANCE_ID;
                }
                if(resId != -1)
                {
                    uri.resourceId = resId;
                    uri.flag = LWM2M_URI_FLAG_RESOURCE_ID;
                }
                contextP->notifyDataP = dataP;
                ECOMM_TRACE(UNILOG_LWM2M, lwm2mOBSRSP_2, P_INFO, 0, "has prepare notifyDataP, disable slp2");
                slpManPlatVoteDisableSleep(lwm2mSlpHandler, SLP_SLP2_STATE);
                rc = lwm2mClientNotify(reqHandle, lwm2mclientId, &uri);
            }
            else
            {
                if(dataP)
                {
                    lwm2m_data_free(1, dataP);
                }
                rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
            }
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
            break;
        }

		#ifdef FEATURE_BC260Y_AT_ENABLE
        case AT_TEST_REQ:         /* AT+QLAOBSRSP=? */
		#endif
        case AT_READ_REQ:
        case AT_EXEC_REQ:
        default:
        {
            rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_OPERATION_NOT_SUPPORT), NULL);
            break;
        }
    }
    if(values)
        free(values);
    return rc;
}



CmsRetId  lwm2mQLASTATUS(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    
    lwm2mClientContext* lwm2m = NULL;
   

    switch (operaType)
    {
        case AT_TEST_REQ:         /* AT+QLASTATUS=? */
        {
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)"+QLASTATUS: (0,2,4)");
            break;
        }
         case AT_EXEC_REQ:
            {                                        
                 lwm2m = lwm2mFindClient(0);
                 if(lwm2m == NULL || lwm2m->context == NULL)
                 {                     
                     rc = atcReply(reqHandle, AT_RC_OK, 0, (CHAR*)"+QLASTATUS:0");
                     break;    
                 }
                 else 
                 {
                    if(lwm2m->isConnected)
                   {
                        rc = atcReply(reqHandle, AT_RC_OK, 0, (CHAR*)"+QLASTATUS:2");
                        break;
                    }
                    if(lwm2m->isQuit == 1)
                   {
                        rc = atcReply(reqHandle, AT_RC_OK, 0, (CHAR*)"+QLASTATUS:4");
                        break;
                    }
                  }
                 
                 
            break;
            }                    
        case AT_READ_REQ:        
        case AT_SET_REQ:
        default:
        {
            rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_OPERATION_NOT_SUPPORT), NULL);
            break;
        }
    }
    
    return rc;
}


CmsRetId  BC260Y_lwm2mQLASTATUS(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    
    lwm2mClientContext* lwm2m = NULL;
   

    switch (operaType)
    {
         case AT_READ_REQ:
            {                                        
                 lwm2m = lwm2mFindClient(0);
                 if(lwm2m == NULL || lwm2m->context == NULL)
                 {                     
                     rc = atcReply(reqHandle, AT_RC_OK, 0, (CHAR*)"+QLASTATUS:0");
                     break;    
                 }
                 else 
                 {
                    if(lwm2m->isConnected)
                   {
                        rc = atcReply(reqHandle, AT_RC_OK, 0, (CHAR*)"+QLASTATUS:2");
                        break;
                    }
                    if(lwm2m->isQuit == 1)
                   {
                        rc = atcReply(reqHandle, AT_RC_OK, 0, (CHAR*)"+QLASTATUS:4");
                        break;
                    }
                  }
                 
                 
            break;
            }  
		 
		case AT_TEST_REQ:         /* AT+QLASTATUS=? */
        case AT_EXEC_REQ:       
        case AT_SET_REQ:
        default:
        {
            rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_OPERATION_NOT_SUPPORT), NULL);
            break;
        }
    }
    
    return rc;
}


