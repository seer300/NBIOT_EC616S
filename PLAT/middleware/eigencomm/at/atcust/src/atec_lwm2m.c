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


#include "atec_lwm2m.h"
#include "at_lwm2m_task.h"
#include "cms_util.h"
#include "netmgr.h"
#include "ps_lib_api.h"
#include "liblwm2m.h"
/*****MG 0826 add******/
#include "mw_config.h"
/*****MG 0826 end******/

extern uint8_t lwm2mSlpHandler;
extern uint8_t lwm2mSendSlpHandler;

extern UINT8 lwm2mTaskStart;
lwm2mCmdContext lwm2mCmdCxt = {LWM2M_CMD_NONE,0,0,0,0,0};



#define _DEFINE_AT_REQ_FUNCTION_LIST_

//kt add
time_t Create_Tv_sec = 0;

/**
  \fn          CmsRetId lwm2mCREATE(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   pAtCmdReq       hh
  \returns     CmsRetId
*/
CmsRetId  lwm2mCREATE(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32 operaType = (UINT32)pAtCmdReq->operaType;
    UINT8 server[MAX_SERVER_LEN+1]={0};
    UINT16 serverLen = 0;
    INT32 port = 0;
    INT32 localPort = 0;
    UINT8 enderpoint[MAX_NAME_LEN+1] = {0};
    UINT16 enderpointLen = 0;
    INT32 lifetime = 0;
    UINT8 pskId[MAX_NAME_LEN+1] = {0};
    UINT16 pskIdLen = 0;
    UINT8 psk[MAX_NAME_LEN+1] = {0};
    UINT16 pskLen = 0;
    lwm2mClientContext* lwm2m = NULL;
    slpManSlpState_t slpState = slpManGetLastSlpState();
    NmAtiGetNetInfoReq  getNetInfoReq;
    
    memset(&getNetInfoReq, 0, sizeof(NmAtiGetNetInfoReq));

    switch (operaType)
    {
        case AT_TEST_REQ:         /* AT+LWM2MCREATE=? */
        {
			if(Get_Enable_M001())
			{rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)"+LWM2MCREATE: \"<server>\",\"<port>\",\"<localPort>\",\"<endpoint>\",(0x1E-0xFFFFFFF),\"<pskId>\",\"<psk>\"");}
			else
            {rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)"+LWM2MCREATE: \"<server>\",\"<port>\",\"<localPort>\",\"<endpoint>\",(0x12C-0xFFFFFFF),\"<pskId>\",\"<psk>\"");}
            break;
        }

        case AT_SET_REQ:      /* AT+LWM2MCREATE= */
        {
            NmAtiSyncRet netStatus;
            NetmgrAtiSyncReq(NM_ATI_SYNC_GET_NET_INFO_REQ, (void *)&getNetInfoReq, &netStatus);
            if(netStatus.body.netInfoRet.netifInfo.netStatus != NM_NETIF_ACTIVATED && netStatus.body.netInfoRet.netifInfo.netStatus != NM_NETIF_ACTIVATED_INFO_CHNAGED)
            {
                ECOMM_TRACE(UNILOG_LWM2M, lwm2mCREATE_0, P_INFO, 0, "net status not activated");
                rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_NO_NETWORK), NULL);
                break;
            }
		
			
            if((ret = atGetStrValue(pAtCmdReq->pParamList, 0, server, MAX_SERVER_LEN, &serverLen , (CHAR *)LWM2MCREATE_0_SERVER_STR_DEF)) != AT_PARA_ERR)
            {
                if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &port, LWM2MCREATE_1_PORT_MIN, LWM2MCREATE_1_PORT_MAX, LWM2MCREATE_1_PORT_DEF)) != AT_PARA_ERR)
                {
                    if((ret = atGetNumValue(pAtCmdReq->pParamList, 2, &localPort, LWM2MCREATE_2_LOCALPORT_MIN, LWM2MCREATE_2_LOCALPORT_MAX, LWM2MCREATE_2_LOCALPORT_DEF)) != AT_PARA_ERR)
                    {
                        if((ret = atGetStrValue(pAtCmdReq->pParamList, 3, enderpoint, MAX_NAME_LEN, &enderpointLen , (CHAR *)LWM2MCREATE_3_ENDPOINT_STR_DEF)) != AT_PARA_ERR)
                        {
                            if((ret = atGetNumValue(pAtCmdReq->pParamList, 4, &lifetime, LWM2MCREATE_4_LIFETIME_MIN, LWM2MCREATE_4_LIFETIME_MAX, LWM2MCREATE_4_LIFETIME_DEF)) != AT_PARA_ERR)
                            {
                                if((ret = atGetStrValue(pAtCmdReq->pParamList, 5, pskId, MAX_NAME_LEN, &pskIdLen , (CHAR *)LWM2MCREATE_5_PSKID_STR_DEF)) != AT_PARA_ERR)
                                {
                                    if((ret = atGetStrValue(pAtCmdReq->pParamList, 6, psk, MAX_NAME_LEN, &pskLen , (CHAR *)LWM2MCREATE_6_PSK_STR_DEF)) != AT_PARA_ERR)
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
                                }
                            }
                        }
                    }
                }
            }
			
			/*********MG 0809 add - hejiaqin***************/	
			//if(strcasecmp((const CHAR*)server,"112.13.96.174")==0)
			if(mwGetLwm2mPlatform() == 0)
			{
				if(cfg_3_0.ModelNumber[0] == 0||cfg_3_0.DeviceType[0] == 0 || CFG_SoftWare[0] ==0)
				{
					rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_CONFIG_ERROR), NULL);
					break;
				}
				if(strcasecmp((const CHAR*)server,"112.13.96.174") != 0)
				{
					 rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
					 break;
				}
			}
			else
			{
				if(strcasecmp((const CHAR*)server,"112.13.96.174") == 0)
				{
					 rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
					 break;
				}
			}
			/*********MG 0809 end - hejiaqin***************/	


            if(ret == AT_PARA_OK)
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
                    if((pskIdLen>0) && (pskLen>0))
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
					ECOMM_TRACE(UNILOG_LWM2M, lwm2mCREATE_0_0, P_SIG, 1, "lwm2mCreate result:%d",result);
                    if(result < 0)
                    {
                        lwm2mRemoveClient(lwm2m->lwm2mclientId);
                        rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_CONFIG_ERROR), NULL);
                        break;
                    }
					
					//kt add
					Create_Tv_sec = lwm2m_gettime();

                    ECOMM_TRACE(UNILOG_LWM2M, lwm2mCREATE_1, P_SIG, 0, "CMD_CREATE disable slp2");
                    ECOMM_TRACE(UNILOG_LWM2M, lwm2mCREATE_2, P_INFO, 0, "create lwm2m mainloop");
                    slpManPlatVoteDisableSleep(lwm2mSlpHandler, SLP_SLP2_STATE);
                    ret = lwm2mCreateMainLoop();
					ECOMM_TRACE(UNILOG_LWM2M, lwm2mCREATE_2_0, P_INFO, 1, "create lwm2m mainloop result:%d",ret);
                    if(ret != LWM2M_ERRID_OK){
                        rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_INTER_ERROR), NULL);
                    }else{
                        result = lwm2mAthandleCreate();
						ECOMM_TRACE(UNILOG_LWM2M, lwm2mCREATE_2_1, P_INFO, 1, "lwm2mAthandleCreate result:%d",result);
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
                    ECOMM_TRACE(UNILOG_LWM2M, lwm2mCREATE_3, P_SIG, 0, "no free client CMD_CREATE enable slp2");
                    slpManPlatVoteEnableSleep(lwm2mSlpHandler, SLP_SLP2_STATE);
                }
            }
            else
            {
                rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
                ECOMM_TRACE(UNILOG_LWM2M, lwm2mCREATE_4, P_SIG, 0, "parameter error CMD_CREATE enable slp2");
                slpManPlatVoteEnableSleep(lwm2mSlpHandler, SLP_SLP2_STATE);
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

extern void lwm2mSaveFile(void);
extern CmsRetId lwm2mClientSend(UINT32 reqHandle, UINT32 id,UINT8 raimode);
/**
  \fn          CmsRetId lwm2mDELETE(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   pAtCmdReq       hh
  \returns     CmsRetId
*/
/*********MG 0809 add - hejiaqin***************/
extern lwm2mClientContext gLwm2mClient[LWM2M_CLIENT_MAX_INSTANCE_NUM];
extern osThreadId_t lwm2m_task_handle;
extern bool needdelete;
/*********MG 0809 end - hejiaqin***************/
CmsRetId  lwm2mDELETE(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    INT32 lwm2mclientId;
    lwm2mClientContext* lwm2m = NULL;
    slpManSlpState_t slpState = slpManGetLastSlpState();

    switch (operaType)
    {
        case AT_TEST_REQ:         /* AT+LWM2MDELETE=? */
        {
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)"+LWM2MDELETE: (0)");
            break;
        }

        case AT_SET_REQ:      /* AT+LWM2MDELETE                                                                                                                                                                             = */
        {
            if((rc = atGetNumValue(pAtCmdReq->pParamList, 0, &lwm2mclientId, LWM2MDELETE_0_CLIENTID_MIN, LWM2MDELETE_0_CLIENTID_MAX, LWM2MDELETE_0_CLIENTID_DEF)) != AT_PARA_ERR)
            {
                lwm2m = lwm2mFindClient(lwm2mclientId);
                if(lwm2m == NULL || lwm2m->context == NULL)
                {
                    ECOMM_TRACE(UNILOG_LWM2M, lwm2mDELETE_1, P_INFO, 0, "no find client");
                    rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_NO_FIND_CLIENT), NULL);
                    break;
                }
				/********MG 20221205 add*******/
				if(lwm2m->context->state > STATE_INITIAL && (lwm2m->context->state < STATE_READY))
				{
					needdelete = 1;
				}
				/********MG 20221205 end*******/
                ECOMM_TRACE(UNILOG_LWM2M, lwm2mDELETE_2, P_SIG, 0, "CMD DELETE disable slp2");
                slpManPlatVoteDisableSleep(lwm2mSlpHandler, SLP_SLP2_STATE);
                lwm2m->reqHandle = reqHandle;
                
                INT32 result = lwm2mClientDelete(reqHandle, lwm2mclientId);
                if(result == CMS_RET_SUCC){
                    rc = CMS_RET_SUCC;
/*********MG 0809 add - hejiaqin***************/
				if(mwGetLwm2mPlatform() == 0)
				{
					lwm2m->context->state = STATE_INITIAL;
					gLwm2mClient[0].isConnected = FALSE;
					lwm2mSaveFile();
				}
				lwm2m_task_handle = NULL;
/*********MG 0809 end - hejiaqin***************/
                }else{
                    rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_INTER_ERROR), NULL);
                }
            }
            else
            {
                rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
                break;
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
  \fn          CmsRetId lwm2mADDOBJ(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   pAtCmdReq       hh
  \returns     CmsRetId
*/
CmsRetId  lwm2mADDOBJ(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    INT32 lwm2mId,objectId,instanceId,resourceCount;
    UINT8 * resourceIds = NULL;
    UINT16 resourceIdsLen;
    lwm2mClientContext* lwm2m = NULL;

    switch (operaType)
    {
        case AT_TEST_REQ:         /* AT+LWM2MADDOBJ=? */
        {
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)"+LWM2MADDOBJ: (0),(0-0xFFFF),(0-0xFFFF),(0-0xFF),\"<resourceIds>\"");
            break;
        }

        case AT_SET_REQ:              /* AT+LWM2MADDOBJ= */
        {
            if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &lwm2mId, LWM2MADDOBJ_0_ID_MIN, LWM2MADDOBJ_0_ID_MAX, LWM2MADDOBJ_0_ID_DEF)) != AT_PARA_ERR)
            {
                lwm2m = lwm2mFindClient(lwm2mId);
                if(lwm2m == NULL || lwm2m->context == NULL)
                {
                    ECOMM_TRACE(UNILOG_LWM2M, lwm2mADDOBJ_1, P_INFO, 0, "no find client");
                    rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_NO_FIND_CLIENT), NULL);
                    break;
                }
                if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &objectId, LWM2MADDOBJ_1_OBJID_MIN, LWM2MADDOBJ_1_OBJID_MAX, LWM2MADDOBJ_1_OBJID_DEF)) != AT_PARA_ERR)
                {
                    if((ret = atGetNumValue(pAtCmdReq->pParamList, 2, &instanceId, LWM2MADDOBJ_2_INSTID_MIN, LWM2MADDOBJ_2_INSTID_MAX, LWM2MADDOBJ_2_INSTID_DEF)) != AT_PARA_ERR)
                    {
                        if((ret = atGetNumValue(pAtCmdReq->pParamList, 3, &resourceCount, LWM2MADDOBJ_3_RESOURCECOUNT_MIN, LWM2MADDOBJ_3_RESOURCECOUNT_MAX, LWM2MADDOBJ_3_RESOURCECOUNT_DEF)) != AT_PARA_ERR)
                        {
                            resourceIds = malloc(resourceCount*5+1);
                            memset(resourceIds, 0, resourceCount*5+1);

                            if((ret = atGetStrValue(pAtCmdReq->pParamList, 4, resourceIds, (resourceCount*6+1), &resourceIdsLen , (CHAR *)LWM2MADDOBJ_4_RESID_STR_DEF)) != AT_PARA_ERR)
                            {
                                ret = AT_PARA_OK;
                            }
                        }
                    }
                }
            }

            if(ret == AT_PARA_OK){
                ECOMM_TRACE(UNILOG_LWM2M, lwm2mADDOBJ_2, P_SIG, 0, "CMD_ADDOBJ disable slp2");
                lwm2m->reqHandle = reqHandle;
                slpManPlatVoteDisableSleep(lwm2mSlpHandler, SLP_SLP2_STATE);
                lwm2mAddobjCmd* pCmd = malloc(sizeof(lwm2mAddobjCmd));
                memset(pCmd,0,sizeof(lwm2mAddobjCmd));
                pCmd->objectid = objectId;
                pCmd->instanceId = instanceId;
                pCmd->resourceIds = resourceIds;
                pCmd->resourceCount = resourceCount;
				//atUartPrint("/r/n/%d/%d/%s resourceCount:%d\r\n",pCmd->objectid,pCmd->instanceId,pCmd->resourceIds,pCmd->resourceCount);
				ECOMM_TRACE(UNILOG_LWM2M, lwm2mADDOBJ_3, P_INFO, 3, "/%d/%d/x resourceCount:%d",pCmd->objectid,pCmd->instanceId,pCmd->resourceCount);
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
CmsRetId  lwm2mDELOBJ(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    INT32 lwm2mclientId, objId;
    lwm2mClientContext* lwm2m = NULL;

    switch (operaType)
    {
        case AT_TEST_REQ:         /* AT+LWM2MDELOBJ=? */
        {
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)"+LWM2MDELOBJ: (0),(0-0xFFFF)");
            break;
        }

        case AT_SET_REQ:      /* AT+LWM2MDELOBJ                                                                                                                                                                             = */
        {
            if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &lwm2mclientId, LWM2MDELOBJ_0_ID_MIN, LWM2MDELOBJ_0_ID_MAX, LWM2MDELOBJ_0_ID_DEF)) != AT_PARA_ERR)
            {
                lwm2m = lwm2mFindClient(lwm2mclientId);
                if(lwm2m == NULL || lwm2m->context == NULL)
                {
                    rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_NO_FIND_CLIENT), NULL);
                    break;
                }
                if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &objId, LWM2MDELOBJ_1_OBJID_MIN, LWM2MDELOBJ_1_OBJID_MAX, LWM2MDELOBJ_1_OBJID_DEF)) != AT_PARA_ERR)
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
CmsRetId  lwm2mREADCONF(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    INT32 lwm2mclientId, objId, instid, resId, valueType, valueLen;
    UINT8 * values = NULL;
    UINT16 valuesLen = 0;
    UINT8 * buffer = NULL;
    lwm2mClientContext* lwm2m = NULL;
    lwm2m_data_t* dataP = NULL;
    BOOL paramInvalid = FALSE;

    switch (operaType)
    {
        case AT_TEST_REQ:         /* AT+LWM2MREADCONF=? */
        {
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)"+LWM2MDELOBJ: (0),(0-0xFFFF),(0-0xFFFF),(0-0xFFFF),(0-4),(1-40),\"<value>\"");
            break;
        }

        case AT_SET_REQ:      /* AT+LWM2MREADCONF                                                                                                                                                                             = */
        {
            if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &lwm2mclientId, LWM2MREADCONF_0_ID_MIN, LWM2MREADCONF_0_ID_MAX, LWM2MREADCONF_0_ID_DEF)) != AT_PARA_ERR)
            {
                lwm2m = lwm2mFindClient(lwm2mclientId);
                if(lwm2m == NULL || lwm2m->context == NULL)
                {
                    rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_NO_FIND_CLIENT), NULL);
                    break;
                }
                if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &objId, LWM2MREADCONF_1_OBJID_MIN, LWM2MREADCONF_1_OBJID_MAX, LWM2MREADCONF_1_OBJID_DEF)) != AT_PARA_ERR)
                {
                    if((ret = atGetNumValue(pAtCmdReq->pParamList, 2, &instid, LWM2MREADCONF_2_INSTID_MIN, LWM2MREADCONF_2_INSTID_MAX, LWM2MREADCONF_2_INSTID_DEF)) != AT_PARA_ERR)
                    {
                        if((ret = atGetNumValue(pAtCmdReq->pParamList, 3, &resId, LWM2MREADCONF_3_RESOURCEID_MIN, LWM2MREADCONF_3_RESOURCEID_MAX, LWM2MREADCONF_3_RESOURCEID_DEF)) != AT_PARA_ERR)
                        {
                            if((ret = atGetNumValue(pAtCmdReq->pParamList, 4, &valueType, LWM2MREADCONF_4_TYPE_MIN, LWM2MREADCONF_4_TYPE_MAX, LWM2MREADCONF_4_TYPE_DEF)) != AT_PARA_ERR)
                            {
                                if((ret = atGetNumValue(pAtCmdReq->pParamList, 5, &valueLen, LWM2MREADCONF_5_LEN_MIN, LWM2MREADCONF_5_LEN_MAX, LWM2MREADCONF_5_LEN_DEF)) != AT_PARA_ERR)
                                {
                                    if(valueType == VALUE_TYPE_OPAQUE && valueLen%2 == 1)
                                    {
                                        rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
                                        break;
                                    }
                                    values = malloc(valueLen+1);
                                    memset(values, 0, valueLen+1);
                                    if((ret = atGetStrValue(pAtCmdReq->pParamList, 6, values, (valueLen+1), &valuesLen , (CHAR *)LWM2MREADCONF_6_VALUE_DEF)) != AT_PARA_ERR)
                                    {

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
			if(lwm2mFindObject(lwm2m->context,objId) == NULL)
			{
				rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_NO_FIND_OBJ), NULL);
                break;
			}

            dataP = lwm2m_data_new(1);
            dataP->id = resId;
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
CmsRetId  lwm2mWRITECONF(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    INT32 lwm2mclientId, result;
    lwm2mClientContext* lwm2m = NULL;

    switch (operaType)
    {
        case AT_TEST_REQ:         /* AT+LWM2MWRITECONF=? */
        {
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)"+LWM2MWRITECONF: (0),(0x44,0x8c,0x84)");
            break;
        }

        case AT_SET_REQ:      /* AT+LWM2MWRITECONF                                                                                                                                                                             = */
        {
            if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &lwm2mclientId, LWM2MWRITECONF_0_ID_MIN, LWM2MWRITECONF_0_ID_MAX, LWM2MWRITECONF_0_ID_DEF)) != AT_PARA_ERR)
            {
                lwm2m = lwm2mFindClient(lwm2mclientId);
                if(lwm2m == NULL || lwm2m->context == NULL)
                {
                    rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_NO_FIND_CLIENT), NULL);
                    break;
                }

                if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &result, LWM2MWRITECONF_1_RET_MIN, LWM2MWRITECONF_1_RET_MAX, LWM2MWRITECONF_1_RET_DEF)) != AT_PARA_ERR)
                {
                    lwm2m->writeResult = result;
                    xSemaphoreGive(lwm2m->readWriteSemph);
                    ret = AT_PARA_OK;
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
CmsRetId  lwm2mEXECUTECONF(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    INT32 lwm2mclientId, result;
    lwm2mClientContext* lwm2m = NULL;

    switch (operaType)
    {
        case AT_TEST_REQ:         /* AT+LWM2MEXECUTECONF=? */
        {
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)"+LWM2MEXECUTECONF: (0),(0x44,0x8c,0x84)");
            break;
        }

        case AT_SET_REQ:      /* AT+LWM2MEXECUTECONF                                                                                                                                                                             = */
        {
            if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &lwm2mclientId, LWM2MEXECUTECONF_0_ID_MIN, LWM2MEXECUTECONF_0_ID_MAX, LWM2MEXECUTECONF_0_ID_DEF)) != AT_PARA_ERR)
            {
                lwm2m = lwm2mFindClient(lwm2mclientId);
                if(lwm2m == NULL || lwm2m->context == NULL)
                {
                    rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_NO_FIND_CLIENT), NULL);
                    break;
                }

                if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &result, LWM2MEXECUTECONF_1_RET_MIN, LWM2MEXECUTECONF_1_RET_MAX, LWM2MEXECUTECONF_1_RET_DEF)) != AT_PARA_ERR)
                {
                    lwm2m->writeResult = result;
                    xSemaphoreGive(lwm2m->readWriteSemph);
                    ret = AT_PARA_OK;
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
CmsRetId  lwm2mNOTIFY(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    INT32 lwm2mclientId, objId, instid, resId, valueType, valueLen;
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
        case AT_TEST_REQ:         /* AT+LWM2MNOTIFY=? */
        {
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)"+LWM2MNOTIFY: (0),(0-0xFF),(0-0xFF),(0-0xFF),(0-4),(0-40),\"<value>\"");
            break;
        }

        case AT_SET_REQ:      /* AT+LWM2MNOTIFY                                                                                                                                                                             = */
        {
            if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &lwm2mclientId, LWM2MNOTIFY_0_ID_MIN, LWM2MNOTIFY_0_ID_MAX, LWM2MNOTIFY_0_ID_DEF)) != AT_PARA_ERR)
            {
                lwm2m = lwm2mFindClient(lwm2mclientId);
                if(lwm2m == NULL || lwm2m->context == NULL)
                {
                    ECOMM_TRACE(UNILOG_LWM2M, lwm2mNOTIFY_0, P_INFO, 0, "no find client");
                    rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_NO_FIND_CLIENT), NULL);
                    break;
                }
                if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &objId, LWM2MNOTIFY_1_OBJID_MIN, LWM2MNOTIFY_1_OBJID_MAX, LWM2MNOTIFY_1_OBJID_DEF)) != AT_PARA_ERR)
                {
                    if((ret = atGetNumValue(pAtCmdReq->pParamList, 2, &instid, LWM2MNOTIFY_2_INSTID_MIN, LWM2MNOTIFY_2_INSTID_MAX, LWM2MNOTIFY_2_INSTID_DEF)) != AT_PARA_ERR)
                    {
                        if((ret = atGetNumValue(pAtCmdReq->pParamList, 3, &resId, LWM2MNOTIFY_3_RESOURCECOUNT_MIN, LWM2MNOTIFY_3_RESOURCECOUNT_MAX, LWM2MNOTIFY_3_RESOURCECOUNT_DEF)) != AT_PARA_ERR)
                        {
                            if((ret = atGetNumValue(pAtCmdReq->pParamList, 4, &valueType, LWM2MNOTIFY_4_TYPE_MIN, LWM2MNOTIFY_4_TYPE_MAX, LWM2MNOTIFY_4_TYPE_DEF)) != AT_PARA_ERR)
                            {
                                if((ret = atGetNumValue(pAtCmdReq->pParamList, 5, &valueLen, LWM2MNOTIFY_5_LEN_MIN, LWM2MNOTIFY_5_LEN_MAX, LWM2MNOTIFY_5_LEN_DEF)) != AT_PARA_ERR)
                                {
                                    if(valueType == VALUE_TYPE_OPAQUE && valueLen%2 == 1)
                                    {
                                        rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
                                        break;
                                    }
                                    values = malloc(valueLen+1);
                                    memset(values, 0, valueLen+1);
                                    if((ret = atGetStrValue(pAtCmdReq->pParamList, 6, values, valueLen+1, &length , (CHAR *)LWM2MNOTIFY_6_VALUE_DEF)) != AT_PARA_ERR)
                                    {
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
			
			//kt add			
			if(lwm2mFindObject(lwm2m->context, objId) == NULL)
			{
				rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_NO_FIND_OBJ), NULL);
				break;
			}

            if(valueLen > 0){
                dataP = lwm2m_data_new(1);
                ECOMM_TRACE(UNILOG_LWM2M, lwm2mNOTIFY_1, P_INFO, 1, "create new dataP=%x",dataP);
                dataP->id = resId;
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
CmsRetId  lwm2mUPDATE(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    INT32 lwm2mclientId, withObj;
    lwm2mClientContext* lwm2m = NULL;

    switch (operaType)
    {
        case AT_TEST_REQ:         /* AT+LWM2MUPDATE=? */
        {
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)"+LWM2MUPDATE: (0),(0,1)");
            break;
        }

        case AT_SET_REQ:      /* AT+LWM2MUPDATE                                                                                                                                                                            = */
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
                    ECOMM_TRACE(UNILOG_LWM2M, lwm2mUPDATE_2, P_SIG, 0, "disable slp2");
                    slpManPlatVoteDisableSleep(lwm2mSlpHandler, SLP_SLP2_STATE);
                }
            }

            if(ret == AT_PARA_ERR)
            {
                rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
                break;
            }
			/*for debug
			lwm2m_context_t* contextP = lwm2m->context;
			lwm2m_object_t* object = contextP->objectList;
			uint8_t count=0;
			while(object)
			{
				ECOMM_TRACE(UNILOG_LWM2M, lwm2mUPDATE_3, P_SIG, 1, "has obj:%d",object->objID);
				atUartPrint("\r\nhas obj:%d",object->objID);
				object = object->next;
				count++;
				if(count > 20)
				{
					break;
				}
				osDelay(100);
			}
			*/
            lwm2m->reqHandle = reqHandle;
            INT32 result = lwm2mClientUpdate(reqHandle,lwm2mclientId,(UINT8)withObj);
            //INT32 result = lwm2mClientUpdate(reqHandle,lwm2mclientId,0);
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


/*********MG 0809 add - hejiaqin***************/

/**
  \fn          CmsRetId lwm2mSEND(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd send function
  \param[in]   pAtCmdReq       hh
  \returns     CmsRetId
*/
/********MG 0823 add -SBT************/
//extern uint8_t Enter_SendTask_Flag;
/********MG 20221115 add*******/
//extern uint16_t SendMid_CON;
//#define     LWM2MSEND_MSG_MAX_NUMB      3
/*
typedef struct
{
    INT32 msgID;
    UINT8 ACK[2];
}Lwm2mSendMsg_1;

extern QueueHandle_t Lwm2mSendHandle;
*/


/********MG 20221115 end*******/
/********MG 0823 end -SBT************/
time_t start_send = 0;
extern UINT32 SendReqHandle;

CmsRetId  lwm2mSEND(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    //INT32 lwm2mclientId, objId, instid, resId, valueType, valueLen;
    INT32 lwm2mclientId, valueLen;
    UINT8 * values = NULL;
    //UINT8 * buffer = NULL;
    lwm2m_data_t* dataP = NULL;
    lwm2mClientContext* lwm2m = NULL;
    lwm2m_context_t* contextP = NULL;
    //lwm2m_uri_t uri = {0};
    UINT16 length = 0;
	INT32 rai_mode=0;

    NmAtiGetNetInfoReq  getNetInfoReq;
    memset(&getNetInfoReq, 0, sizeof(NmAtiGetNetInfoReq));	

	if(mwGetLwm2mPlatform()==1)
	{
		rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_OPERATION_NOT_SUPPORT), NULL);
		return rc;
	}
	
    switch (operaType)
    {
        case AT_TEST_REQ:         /* AT+LWM2MSEND=? */
        {
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)"+LWM2MSEND: (0),(0~1),(0-0x100),<value>");
            break;
        }

        case AT_SET_REQ:      /* AT+LWM2MSEND */
        {
            NmAtiSyncRet netStatus;
            NetmgrAtiSyncReq(NM_ATI_SYNC_GET_NET_INFO_REQ, (void *)&getNetInfoReq, &netStatus);
            if(netStatus.body.netInfoRet.netifInfo.netStatus != NM_NETIF_ACTIVATED && netStatus.body.netInfoRet.netifInfo.netStatus != NM_NETIF_ACTIVATED_INFO_CHNAGED)
            {
                ECOMM_TRACE(UNILOG_LWM2M, lwm2mSEND_0_01, P_INFO, 0, "net status not activated");
                rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_NO_NETWORK), NULL);
                break;
            }
		
        	ECOMM_TRACE(UNILOG_LWM2M, lwm2mSEND_0_0, P_INFO, 0, "send AT+LWM2MSEND");
            if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &lwm2mclientId, LWM2MSEND_0_ID_MIN, LWM2MSEND_0_ID_MAX, LWM2MSEND_0_ID_DEF)) != AT_PARA_ERR)
            {
					lwm2m = lwm2mFindClient(lwm2mclientId);
					if(lwm2m == NULL || lwm2m->context == NULL)
					{
						ECOMM_TRACE(UNILOG_LWM2M, lwm2mSEND_0, P_INFO, 0, "no find client");
						rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_NO_FIND_CLIENT), NULL);
						break;
					}
					if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &rai_mode, LWM2MSEND_1_RAIMODE_MIN, LWM2MSEND_1_RAIMODE_MAX, LWM2MSEND_1_RAIMODE_DEF)) != AT_PARA_ERR)
					{	;}
					else
					{
						rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
						break;
					}
					if((ret = atGetNumValue(pAtCmdReq->pParamList, 2, &valueLen, LWM2MSEND_5_LEN_MIN, LWM2MSEND_5_LEN_MAX, LWM2MSEND_5_LEN_DEF)) != AT_PARA_ERR)
					{
					  values = malloc(valueLen+1);
					  memset(values, 0, valueLen+1);
					  if((ret = atGetJsonStrValue(pAtCmdReq->pParamList, 3, values, valueLen+1, &length , (CHAR *)LWM2MSEND_6_VALUE_DEF)) != AT_PARA_ERR)
					  {
					  }
					} 
            }
            if(ret == AT_PARA_ERR)
            {
                rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
                break;
            }
			
            if(valueLen > 0){
                dataP = lwm2m_data_new(1);   //����һ��lwm2m_data_t���͵Ĵ�С�Ŀռ�
                ECOMM_TRACE(UNILOG_LWM2M, lwm2mSEND_1, P_INFO, 1, "create new dataP=%x",dataP);
				dataP->id = 0;
				dataP->type = LWM2M_TYPE_STRING;
				lwm2m_data_encode_string((CHAR*)values, dataP);
            }

			//һ�в�����������
	        contextP = lwm2m->context;
	        contextP->notifyDataP = dataP;
	        ECOMM_TRACE(UNILOG_LWM2M, lwm2mSEND_2_0, P_INFO, 0, "has prepare sendDataP, disable slp2");
	        slpManPlatVoteDisableSleep(lwm2mSendSlpHandler, SLP_SLP2_STATE);
			//Enter_SendTask_Flag = LWM2M_SENDING;
			//SendMid_CON = 0;//kt add
			rai_mode = rai_mode + LWM2M_SEND_RAI_DONE;

			rc = lwm2mClientSend(reqHandle, lwm2mclientId,(UINT8)rai_mode);
			if(rc == 0)
			{
				/*************MG 0817 add--hejiaqin-SBT***********************/
					//Enter_SendTask_Flag = LWM2M_SENDING;
				/*************MG 0817 end--hejiaqin-SBT***********************/	
				start_send = lwm2m_gettime();
				SendReqHandle = reqHandle;

				#if 0	
				/********MG 20221115 add*******/				
				ECOMM_TRACE(UNILOG_LWM2M, lwm2mSEND_2_2, P_INFO, 0, "AT SEND,create queue");

				if(Lwm2mSendHandle == NULL)//kt add
				Lwm2mSendHandle = xQueueCreate(LWM2MSEND_MSG_MAX_NUMB, sizeof(Lwm2mSendMsg_1)); 
				
				Lwm2mSendMsg_1 RecvMsg = {0};
				memset(&RecvMsg, 0, sizeof(RecvMsg));
				//atUartPrint("\r\n------recv queue...-------");
				ECOMM_TRACE(UNILOG_LWM2M, lwm2mSEND_2_3, P_INFO, 0, "AT SEND,recv queue...");
				xQueueReceive(Lwm2mSendHandle, &RecvMsg, 19*1000+800);
				ECOMM_TRACE(UNILOG_LWM2M, lwm2mSEND_2_4, P_INFO, 2, "AT SEND,recv queue,RID:%d-SID:%d",RecvMsg.msgID,SendMid_CON);
				//atUartPrint("\r\n------recv queue ok-----RID:%d-SID:%d",RecvMsg.msgID,SendMid_CON);
				if(RecvMsg.msgID == SendMid_CON)
				{
					if(RecvMsg.ACK[1] == 0x44)
					{
						rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);	
					}
					else
					{
						rc = atcReply(reqHandle, AT_RC_ERROR, 0, NULL);
					}
				}
				else if(RecvMsg.msgID == -1 && RecvMsg.ACK[1] == 0xff)
				{
					rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_NO_NETWORK), NULL);
				}
				else
				{
					rc = atcReply(reqHandle, AT_RC_ERROR, 0, NULL);
				}
				SendMid_CON = 0;
				vQueueDelete(Lwm2mSendHandle);
				Lwm2mSendHandle = NULL;
				#endif
				//rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, LWM2M_SEND_OK, NULL);
		/********MG 20221115 end*******/
			}
			else
			{
				/********MG 0823 add -SBT************/
				//Enter_SendTask_Flag = LWM2M_SEND_STAT_NONE;
				/********MG 0823 end -SBT************/
				ECOMM_TRACE(UNILOG_LWM2M, lwm2mSEND_3, P_INFO, 0, "Client not ready");
				//slpManPlatVoteEnableSleep(lwm2mSlpHandler, SLP_SLP2_STATE);

				if(dataP != NULL)
	            {
	            	ECOMM_TRACE(UNILOG_LWM2M, lwm2mSEND_5, P_INFO, 0, "free dataP");
	                lwm2m_data_free(1, dataP);
	            }
				contextP->notifyDataP=NULL;
				switch(rc)
				{
					case 1:
						ECOMM_TRACE(UNILOG_LWM2M, lwm2mSEND_6, P_INFO, 0, "create thread fail");
						break;
					case 2:
						ECOMM_TRACE(UNILOG_LWM2M, lwm2mSEND_7, P_INFO, 0, "create client fail");
						break;
					case 3:
						ECOMM_TRACE(UNILOG_LWM2M, lwm2mSEND_8, P_INFO, 0, "no context");
						break;
					case 4:
						ECOMM_TRACE(UNILOG_LWM2M, lwm2mSEND_9, P_INFO, 0, "no network");
						break;	
					default :
						ECOMM_TRACE(UNILOG_LWM2M, lwm2mSEND_10, P_INFO, 1, "errstr:%d",rc);
						break;
				}
				rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_CLIENT_RECOVER_ING), NULL);
				//rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_NO_FIND_CLIENT), NULL);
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

	if(values != NULL)
	{
		ECOMM_TRACE(UNILOG_LWM2M, lwm2mSEND_2_1, P_INFO, 0, "AT OK,free values");
		free(values);
		values = NULL;
	}

	//SendMid_CON = 0;
	//Enter_SendTask_Flag = LWM2M_SEND_END;
	//slpManPlatVoteEnableSleep(lwm2mSendSlpHandler, SLP_SLP2_STATE);
	ECOMM_TRACE(UNILOG_LWM2M, lwm2mSEND_11, P_INFO, 0, "send end,enable slp2");
    return rc;
}


/**
  \fn          CmsRetId lwm2mCFG(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd config function
  \param[in]   pAtCmdReq       hh
  \returns     CmsRetId
*/
CmsRetId  lwm2mCFG(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
	//INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    INT32 parameter=0,platform=0;
	char values[20]={0};
	UINT16 length =0;
	uint8_t buffer[64]={0};
    //lwm2mClientContext* lwm2m = NULL;
    slpManSlpState_t slpState = slpManGetLastSlpState();


    switch (operaType)
    {
        case AT_TEST_REQ:         /* AT+LWM2MCFG=? */
        {
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)"+LWM2MCFG: (0~17),<value>");
            break;
        }

        case AT_SET_REQ:      /* AT+LWM2MCFG*/     
        {
		    if((atGetNumValue(pAtCmdReq->pParamList, 0, &parameter, LWM2MCFG_0_PARAMETER_MIN, LWM2MCFG_0_PARAMETER_MAX, LWM2MCFG_0_PARAMETER_DEF)) == AT_PARA_ERR)
		    {
				rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
				return rc;
			}
		
			switch (parameter)
    		{
    			case 0:
				{
					if((atGetNumValue(pAtCmdReq->pParamList, 1, &platform, LWM2MCFG_1_PLATFORM_MIN, LWM2MCFG_1_PLATFORM_MAX, LWM2MCFG_1_PLATFORM_DEF)) != AT_PARA_ERR)
					{
						lwm2m_task_handle = NULL;
						memset(&cfg_3_0,0,sizeof(cfg_3_0));
						memset(&CFG_SoftWare,0,sizeof(CFG_SoftWare));
						lwm2mRemoveClient(0);
						lwm2mClearFile();
						mwSetLwm2mPlatform((UINT8)platform);
						rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
					}
					else
					{
						rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
					}
					break;
				}
    			case 1:
				{
					if(mwGetLwm2mPlatform()==1)
					{
						rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_OPERATION_NOT_SUPPORT), NULL);
						return rc;
					}
					if((atGetStrValue(pAtCmdReq->pParamList, 1, (UINT8*)values, LWM2MCFG_2_VALUE_MAX, &length , LWM2MCFG_2_VALUE_DEF)) != AT_PARA_ERR)
					{
						strcpy(cfg_3_0.ModelNumber,values);
						rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
					}
					else
					{
						rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
					}
					break;
				}					
				case 2:
				{
					if(mwGetLwm2mPlatform()==1)
					{
						rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_OPERATION_NOT_SUPPORT), NULL);
						return rc;
					}			
					if((atGetStrValue(pAtCmdReq->pParamList, 1, (UINT8*)values, LWM2MCFG_2_VALUE_MAX, &length , LWM2MCFG_2_VALUE_DEF)) != AT_PARA_ERR)
					{
						memset(CFG_SoftWare,0,sizeof(CFG_SoftWare));
						strcpy((char *)CFG_SoftWare,values);
						rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
					}
					else
					{
						rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
					}
					break;
				}
				case 17:
				{
					if(mwGetLwm2mPlatform()==1)
					{
						rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_OPERATION_NOT_SUPPORT), NULL);
						return rc;
					}		
					if((atGetStrValue(pAtCmdReq->pParamList, 1, (UINT8*)values, LWM2MCFG_2_VALUE_MAX, &length , LWM2MCFG_2_VALUE_DEF)) != AT_PARA_ERR)
					{
						strcpy(cfg_3_0.DeviceType,values);
						rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
					}
					else
					{
						rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
					}
					break;
				}
       			 default:
        		{
          		  	rc = atcReply(reqHandle, AT_RC_LWM2M_ERROR, ( LWM2M_PARAM_ERROR), NULL);
            		break;
        		}				
			}

			break;		
        }
		case AT_READ_REQ:
		{
			char tempBuf[32]={0};
			if(mwGetLwm2mPlatform()==0)
			{
				if(Get_Enable_M001())
				{sprintf((char*)buffer,"+LWM2MCFG:0,");}
				else
				{sprintf((char*)buffer,"+LWM2MCFG: 0,");}
				
				strcpy(tempBuf,cfg_3_0.ModelNumber);   ///3/0/1
				strcat(tempBuf,",");
				strcat((char*)buffer,tempBuf);

				memset(tempBuf,0,sizeof(tempBuf));
				strcpy(tempBuf,(char *)CFG_SoftWare);   ///3/0/2
				strcat(tempBuf,",");
				strcat((char*)buffer,tempBuf);

				memset(tempBuf,0,sizeof(tempBuf));
				strcpy(tempBuf,cfg_3_0.DeviceType);   ///3/0/17
				strcat((char*)buffer,tempBuf);
			}
			else
			{
				if(Get_Enable_M001())
				{sprintf((char*)buffer,"+LWM2MCFG:1");}
				else
				{sprintf((char*)buffer,"+LWM2MCFG: 1");}
			}

			rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)buffer);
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




CmsRetId  lwm2mSTATUS(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
	lwm2mClientContext* lwm2m = NULL;
	uint8_t status=0;
	uint8_t buffer[20]={0};
    switch (operaType)
    {
        case AT_TEST_REQ:         /* AT+LWM2MSTATUS=? */
        {
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)"+LWM2MSTATUS: (0~5)");
		
            break;
        }
		case AT_READ_REQ:  /*AT+LWM2MSTATUS?*/
		{
			lwm2m = lwm2mFindClient(0);
            if(lwm2m == NULL || lwm2m->context == NULL)
            {
				status = 0;
			}
			else
			{
				status = lwm2m->context->state;
			}
			 sprintf((char*)buffer,"+LWM2MSTATUS: %d",status);
			 rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)buffer);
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

/*********MG 0809 end - hejiaqin***************/

