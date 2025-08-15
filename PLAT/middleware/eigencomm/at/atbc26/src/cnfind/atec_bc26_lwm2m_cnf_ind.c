/******************************************************************************

*(C) Copyright 2018 EIGENCOMM International Ltd.

* All Rights Reserved

******************************************************************************
*  Filename: atec_lwm2m_cnf_ind_api.c
*
*  Description:
*
*  History:
*
*  Notes:
*
******************************************************************************/
#include "atec_bc26_lwm2m_cnf_ind.h"
#include "at_lwm2m_task.h"
#include "at_util.h"


#define _DEFINE_AT_CNF_IND_INTERFACE_

extern uint8_t lwm2mSlpHandler;

static CmsRetId lwm2mBc26RegCnf(UINT16 reqHandle, UINT16 rc, void *paras)
{
    CmsRetId ret = CMS_FAIL;
    CHAR RspBuf[16];
    ECOMM_TRACE(UNILOG_LWM2M, lwm2mQREG_0, P_INFO, 1, "rc : %d", rc);

    lwm2m_cnf_msg     *pConf = (lwm2m_cnf_msg *)paras;
    
    if(rc == APPL_RET_SUCC)
    {
        sprintf(RspBuf, "+QLAREG: %d",pConf->id);
        ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)RspBuf);
    }
    else
    {
        //lwm2mRemoveClient(pConf->id);
        ret = atcReply(reqHandle, AT_RC_LWM2M_ERROR, pConf->ret, NULL);
    }
    slpManPlatVoteEnableSleep(lwm2mSlpHandler, SLP_SLP2_STATE);
    return ret;
}

static CmsRetId lwm2mBc26AddObjCnf(UINT16 reqHandle, UINT16 rc, void *paras)
{
    CmsRetId ret = CMS_FAIL;
    ECOMM_TRACE(UNILOG_LWM2M, lwm2mQLAAddObjCnf_0, P_INFO, 1, "rc : %d", rc);

    lwm2m_cnf_msg     *pConf = (lwm2m_cnf_msg *)paras;
    
    if(rc == APPL_RET_SUCC)
    {
        ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+QLAADDOBJ: 0");
    }
    else
    {
        ECOMM_TRACE(UNILOG_LWM2M, lwm2mAddObjCnf_1, P_INFO, 1, "pConf->ret : %d", pConf->ret);
        ret = atcReply(reqHandle, AT_RC_LWM2M_ERROR, pConf->ret, NULL);
    }
    slpManPlatVoteEnableSleep(lwm2mSlpHandler, SLP_SLP2_STATE);
    return ret;
}

static CmsRetId lwm2mBc26DelObjCnf(UINT16 reqHandle, UINT16 rc, void *paras)
{
    CmsRetId ret = CMS_FAIL;
    ECOMM_TRACE(UNILOG_LWM2M, lwm2mDelObjCnf_0, P_INFO, 1, "rc : %d", rc);

    lwm2m_cnf_msg     *pConf = (lwm2m_cnf_msg *)paras;
    
    if(rc == APPL_RET_SUCC)
    {
        ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+QLADDELOBJ: 0");
    }
    else
    {
        ret = atcReply(reqHandle, AT_RC_LWM2M_ERROR, pConf->ret, NULL);
    }
    slpManPlatVoteEnableSleep(lwm2mSlpHandler, SLP_SLP2_STATE);
    return ret;
}

static CmsRetId lwm2mBc26NotifyCnf(UINT16 reqHandle, UINT16 rc, void *paras)
{
    CmsRetId ret = CMS_FAIL;
    ECOMM_TRACE(UNILOG_LWM2M, lwm2mNotfyCnf_0, P_INFO, 1, "rc : %d", rc);

    lwm2m_cnf_msg     *pConf = (lwm2m_cnf_msg *)paras;
    
    if(rc == APPL_RET_SUCC)
    {
        ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
    }
    else
    {
        ret = atcReply(reqHandle, AT_RC_LWM2M_ERROR, pConf->ret, NULL);
    }
    //slpManPlatVoteEnableSleep(lwm2mSlpHandler, SLP_SLP2_STATE);
    return ret;
}

static CmsRetId lwm2mBc26UpdateCnf(UINT16 reqHandle, UINT16 rc, void *paras)
{
    CmsRetId ret = CMS_FAIL;
    ECOMM_TRACE(UNILOG_LWM2M, lwm2mUpdateCnf_0, P_INFO, 1, "rc : %d", rc);

    lwm2m_cnf_msg     *pConf = (lwm2m_cnf_msg *)paras;
    
    if(rc == APPL_RET_SUCC)
    {
        ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
    }
    else
    {
        ret = atcReply(reqHandle, AT_RC_LWM2M_ERROR, pConf->ret, NULL);
    }
    slpManPlatVoteEnableSleep(lwm2mSlpHandler, SLP_SLP2_STATE);
    return ret;
}

static CmsRetId lwm2mBc26DelCnf(UINT16 reqHandle, UINT16 rc, void *paras)
{
    CmsRetId ret = CMS_FAIL;
    ECOMM_TRACE(UNILOG_LWM2M, lwm2mDelCnf_0, P_INFO, 1, "rc : %d", rc);
    
    lwm2m_cnf_msg     *pConf = (lwm2m_cnf_msg *)paras;

    if(rc == APPL_RET_SUCC)
    {
        //lwm2mRemoveClient(pConf->id);
        //lwm2mClearFile();
        ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+QLADEREG: 0");
    }
    else
    {
        ret = atcReply(reqHandle, AT_RC_LWM2M_ERROR, pConf->ret, NULL);
    }
    slpManPlatVoteEnableSleep(lwm2mSlpHandler, SLP_SLP2_STATE);
    return ret;
}

static CmsRetId lwm2mBc26Ind(UINT16 reqhandler, void *paras)
{
    CmsRetId ret = CMS_FAIL;
    ECOMM_TRACE(UNILOG_LWM2M, lwm2mRECVInd_1, P_INFO, 0, "recv indication");

    if(paras == NULL)
    {
       ECOMM_TRACE(UNILOG_LWM2M, lwm2mRECVInd_2, P_ERROR, 0, "invalid paras");
       return ret;
    }
    UINT32 chanId = AT_GET_HANDLER_CHAN_ID(reqhandler);

    ret = atcURC(chanId, (CHAR*)paras);
    return ret;
}


/******************************************************************************
 * lwm2mCmsCnfHdrList
 * const table, should store in FLASH memory
******************************************************************************/
static const ApplCnfFuncMapList lwm2mCmsCnfHdrList[] =
{
    {APPL_LWM2M_CREATE_CNF,                lwm2mBc26RegCnf},
    {APPL_LWM2M_ADDOBJ_CNF,                lwm2mBc26AddObjCnf},
    {APPL_LWM2M_DELOBJ_CNF,                lwm2mBc26DelObjCnf},
    {APPL_LWM2M_NOTIFY_CNF,                lwm2mBc26NotifyCnf},
    {APPL_LWM2M_UPDATE_CNF,                lwm2mBc26UpdateCnf},
    {APPL_LWM2M_DEL_CNF,                   lwm2mBc26DelCnf},

    {APPL_LWM2M_PRIM_ID_END, PNULL} /* this should be the last */
};

/******************************************************************************
 * lwm2mCmsIndHdrList
 * const table, should store in FLASH memory
******************************************************************************/
static const ApplIndFuncMapList lwm2mCmsIndHdrList[] =
{
    {APPL_LWM2M_IND, lwm2mBc26Ind},
    {APPL_LWM2M_PRIM_ID_END, PNULL} /* this should be the last */
};

void atBc26ApplLwm2mProcCmsCnf(CmsApplCnf *pCmsCnf)
{
    UINT8 hdrIndex = 0;
    ApplCnfHandler applCnfHdr = PNULL;
    UINT16 primId = 0;

    OsaDebugBegin(pCmsCnf != NULL, 0, 0, 0);
    return;
    OsaDebugEnd();

    primId  = AT_GET_CMI_PRIM_ID(pCmsCnf->header.primId);

    while (lwm2mCmsCnfHdrList[hdrIndex].primId != 0)
    {
        if (lwm2mCmsCnfHdrList[hdrIndex].primId == primId)
        {
            applCnfHdr = lwm2mCmsCnfHdrList[hdrIndex].applCnfHdr;
            break;
        }
        hdrIndex++;
    }

    if (applCnfHdr != PNULL)
    {
        (*applCnfHdr)(pCmsCnf->header.srcHandler, pCmsCnf->header.rc, pCmsCnf->body);
    }
    else
    {
        OsaDebugBegin(applCnfHdr != NULL, 0, 0, 0);
        OsaDebugEnd();
    }

    return;
}

void atBc26ApplLwm2mProcCmsInd(CmsApplInd *pCmsInd)
{
    UINT8 hdrIndex = 0;
    ApplIndHandler applIndHdr = PNULL;
    UINT16 primId = 0;

    OsaDebugBegin(pCmsInd != NULL, 0, 0, 0);
    return;
    OsaDebugEnd();

    primId  = AT_GET_CMI_PRIM_ID(pCmsInd->header.primId);

    while (lwm2mCmsIndHdrList[hdrIndex].primId != 0)
    {
        if (lwm2mCmsIndHdrList[hdrIndex].primId == primId)
        {
            applIndHdr = lwm2mCmsIndHdrList[hdrIndex].applIndHdr;
            break;
        }
        hdrIndex++;
    }

    if (applIndHdr != PNULL)
    {
        (*applIndHdr)(pCmsInd->header.reqHandler, pCmsInd->body);
    }
    else
    {
        OsaDebugBegin(applIndHdr != NULL, 0, 0, 0);
        OsaDebugEnd();
    }

    return;
}



