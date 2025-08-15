/******************************************************************************

*(C) Copyright 2018 EIGENCOMM International Ltd.

* All Rights Reserved

******************************************************************************
*  Filename: atec_ps.c
*
*  Description: Process packet switched service related AT commands
*
*  History:
*
*  Notes:
*
******************************************************************************/
#include <stdio.h>
#include "cmsis_os2.h"
#include "at_util.h"
#include "cmips.h"
#include "atec_ps.h"
#include "ps_ps_if.h"
#include "atec_ps_cnf_ind.h"

//******kt change bug for bc260y 2022-10-20********start****/				
#ifdef FEATURE_BC260Y_AT_ENABLE
UINT32 cid_vaild[ATC_CGDCONT_0_CID_VAL_MAX+1]={0};
#endif
//******kt change bug for bc260y 2022-10-20********end****/	

extern BOOL psDialGetPsConnStatus(void);

#define _DEFINE_AT_REQ_FUNCTION_LIST_
/**
  \fn          CmsRetId psCGCMOD(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   pParamList
  \param[in]   paramMaxNum
  \param[in]   paramRealNum
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId  psCGCMOD(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;
    INT32 cid;

    switch (operaType)
    {
        case AT_TEST_REQ:    /* AT+CGCMOD=? */
        {
            ret = psCGCMODGetActiveCidList(atHandle);
            break;
        }

        case AT_SET_REQ:      /* AT+CGCMOD= */
        {
            if ((pAtCmdReq->paramRealNum == 1) &&
                (atGetNumValue(pParamList, 0, &cid,
                               ATC_CGCMOD_0_CID_VAL_MIN, ATC_CGCMOD_0_CID_VAL_MAX, ATC_CGCMOD_0_CID_VAL_DEFAULT) == AT_PARA_OK))
            {
                ret = psModBearerCtxReq(atHandle, cid);
            }

            if (ret != CMS_RET_SUCC)
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
            }
            break;
        }

        case AT_READ_REQ:           /* AT+CGCMOD?  */
        default:
        {
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
    }

    return ret;
}


/**
  \fn          CmsRetId psCGATT(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   pParamList
  \param[in]   paramMaxNum
  \param[in]   paramRealNum
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId  psCGATT(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    INT32 cgatt;
    UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;

    switch (operaType)
    {
        case AT_TEST_REQ:    /* AT+CGATT=? */
        {
            ret = atcReply(atHandle, AT_RC_OK, 0, (CHAR *)"+CGATT: (0,1)\r\n");
            break;
        }

        case AT_READ_REQ:    /* AT+CGATT?  */
        {
            ret = psGetAttachState(atHandle);
            break;
        }

        case AT_SET_REQ:   /* AT+CGATT=  */
        {
            if(atGetNumValue(pParamList, 0, &cgatt, ATC_CGATT_0_STATE_VAL_MIN, ATC_CGATT_0_STATE_VAL_MAX, ATC_CGATT_0_STATE_VAL_DEFAULT) != AT_PARA_ERR)
            {
                switch (cgatt)
                {
                    case CMI_PS_ATTACHED:
                    {
                        ret = psSetAttachState(atHandle, TRUE);
                        break;
                    }

                    case CMI_PS_DETACHED:
                    {
                        ret = psSetAttachState(atHandle, FALSE);
                        break;
                    }

                    default:
                    {
                        break;
                    }

                }
            }

            if (ret != CMS_RET_SUCC)
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
            }
            break;
        }

        default:
        {
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
    }

    return ret;
}

/**
  \fn          CmsRetId psCGACT(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   pParamList
  \param[in]   paramMaxNum
  \param[in]   paramRealNum
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId  psCGACT(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    INT32 pdpState;
    INT32 cid;
    UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;

    switch (operaType)
    {
#if 0 // added by LGF 20230611 for N23    
        case AT_TEST_REQ:    /* AT+CGACT=? */
        {
            ret = atcReply(atHandle, AT_RC_OK, 0, (CHAR *)"+CGACT: (0,1)");
            break;
        }
#endif
        case AT_READ_REQ:    /* AT+CGACT?  */
        {
#if 0 // added by LGF 20230611 for N23        
            ret = psGetGPRSContextActivatedList(atHandle);
#else			
//+XIIC:    1,10.107.216.162
//+XIIC:    0,0.0.0.0
//+XIIC:    1,100.75.107.205","2409:8D80:420D:6915::1
			ret = psGetPDPAddr(atHandle, 0, TRUE);
#endif
            break;
        }

        case AT_SET_REQ:      /* AT+CGACT= */
        {
            /* <state> */
            if(atGetNumValue(pParamList, 0, &pdpState, ATC_CGACT_0_STATE_VAL_MIN, ATC_CGACT_0_STATE_VAL_MAX, ATC_CGACT_0_STATE_VAL_DEFAULT) != AT_PARA_ERR)
            {
#if 0// added by LGF 20230611 for N23            
                /* <cid> */
                if(atGetNumValue(pParamList, 1, &cid, ATC_CGACT_1_CID_VAL_MIN, ATC_CGACT_1_CID_VAL_MAX, ATC_CGACT_1_CID_VAL_DEFAULT) != AT_PARA_ERR)
                {
#ifndef FEATURE_BC260Y_AT_ENABLE
                  
                    if(cid == 1)
                   {
                        cid = 0;
                   }
                   else if(cid == 0)
                   {
                        ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
                   }
#endif
#if FEATURE_SLM130F_BC28F_ENABLE
                    if(cid == 1)
                    {
	                    cid = 0;
	                    ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
                    }
                    else if(cid == 0)
                    {
	                    ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
                    }
#endif                    
                    ret = psSetBearerActState(atHandle, cid, pdpState);
                }
#else
				//ret = psSetBearerActState(atHandle, 0, pdpState);
				ret = atcReply(atHandle, AT_RC_OK, CME_SUCC, NULL);
#endif
            }

            if(ret == CMS_RET_SUCC)
            {
                //CGACT cnf will call atcReply
            }
            else
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
            }
            break;
        }

        case AT_EXEC_REQ:   /* AT+CGACT */
        default:
        {
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
    }

    return ret;
}

/**
  \fn          CmsRetId psCGDATA(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   pParamList
  \param[in]   paramMaxNum
  \param[in]   paramRealNum
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId  psCGDATA(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT8   l2pTypeStr[ATC_CGDATA_0_L2P_STR_MAX_LEN] = { 0 };
    UINT16  l2pTypeStrLen = 0;
    INT32   cid = 0;
    UINT32  atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32     operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP    pParamList = pAtCmdReq->pParamList;
    MtErrorResultCode   cmeError = CME_SUCC;

    switch (operaType)
    {
        case AT_TEST_REQ:    /* AT+CGDATA=? */
        {
            /* +CGDATA: (list of supported <L2P>s) */
            ret = atcReply(atHandle, AT_RC_OK, 0, "+CGDATA: (\"M-PT\")");
            break;
        }

        case AT_SET_REQ:      /* AT+CGDATA= */
        {
            /*AT+CGDATA=[<L2P>],<cid>*/
            if (atGetStrValue(pParamList, 0, l2pTypeStr,
                               ATC_CGDATA_0_L2P_STR_MAX_LEN, &l2pTypeStrLen, ATC_CGDATA_0_L2P_STR_DEFAULT) == AT_PARA_ERR)
            {
                ECOMM_TRACE(UNILOG_ATCMD_EXEC, psCGDATA_l2p_1, P_WARNING, 0,
                            "ATCMD: CGDATA, invalid param: <l2p>");
                cmeError = CME_INCORRECT_PARAM;
            }

            if (cmeError == CME_SUCC)
            {
                /*only support "M-PT" type*/
                if ((strlen("M-PT") != l2pTypeStrLen) ||
                    (strncasecmp((CHAR* )(l2pTypeStr), "M-PT", l2pTypeStrLen) != 0))
                {
                    ECOMM_STRING(UNILOG_ATCMD_EXEC, psCGDATA_l2p_2, P_WARNING,
                                 "ATCMD: CGDATA, not support <l2p> : %s", l2pTypeStr);
                    cmeError = CME_INCORRECT_PARAM;
                }
            }

            /*<cid>, is must*/
            if (cmeError == CME_SUCC)
            {
                if (atGetNumValue(pParamList, 1, &cid,
                                  ATC_CGDATA_1_CID_VAL_MIN, ATC_CGDATA_1_CID_VAL_MAX, ATC_CGDATA_1_CID_VAL_DEFAULT) != AT_PARA_OK)
                {
                    ECOMM_TRACE(UNILOG_ATCMD_EXEC, psCGDATA_cid_1, P_WARNING, 0,
                                "ATCMD: CGDATA, invalid param: <cid>");
                    cmeError = CME_INCORRECT_PARAM;
                }
            }

            if (cmeError == CME_SUCC)
            {
                ret = psEnterDataState(atHandle, (UINT8)cid);

                if (ret != CMS_RET_SUCC)
                {
                    cmeError = CME_UNKNOWN;
                }
            }

            if (ret != CMS_RET_SUCC)
            {
                OsaDebugBegin(cmeError != CME_SUCC, cmeError, ret, 0);
                cmeError = CME_UNKNOWN;
                OsaDebugEnd();

                ret = atcReply(atHandle, AT_RC_CME_ERROR, cmeError, PNULL);
            }

            break;
        }

        case AT_READ_REQ:           /* AT+CGDATA?  */
        default:
        {
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
    }

    return ret;
}

/**
  \fn          CmsRetId psCGDCONT(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   pParamList
  \param[in]   paramMaxNum
  \param[in]   paramRealNum
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId  psCGDCONT(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP      pParamList = pAtCmdReq->pParamList;
    DefineBearerCtxInfo pdpCtxInfo = {0};
    INT32   cid     = 0;
    UINT8   paraStr[ATC_CGDCONT_2_APN_STR_MAX_LEN + CMS_NULL_CHAR_LEN] = {0};   //101 bytes
    UINT16  paraStrLen  = 0;
    INT32   intParam    = 0;
    CHAR    tmpAtRspStr[ATEC_IND_RESP_128_STR_LEN] = {0};   //128 bytes

    switch (operaType)
    {
        case AT_TEST_REQ:    /* AT+CGDCONT=? */
        {
            /* +CGDCONT: (range of supported<cid>s),<PDP_type>,,,(list of supported <d_comp>s),
             *           (list of supported <h_comp>s),(list of supported <IPv4AddrAlloc>s),
             *           (list of supported <request_type>s),(list of supported <PCSCF_discovery>s),
             *           (list of supported <IM_CN_Signalling_Flag_Ind>s),(list of supported <NSLPI>s),
             *           (list of supported <securePCO>s),(list of supported <IPv4_MTU_discovery>s),
             *           (list of supported <Local_Addr_Ind>s),(list of supported <NonIP_MTU_discovery>s),
             *           (list of supported <Reliable_Data_Service>s)
             * [<CR><LF>
             * +CGDCONT: (range of supported<cid>s),<PDP_type>,,,(list of supported <d_comp>s),
             *           (list of supported <h_comp>s),(list of supported <IPv4AddrAlloc>s),
             *           (list of supported <request_type>s),(list of supported <PCSCF_discovery>s),
             *           (list of supported <IM_CN_Signalling_Flag_Ind>s),(list of supported <NSLPI>s),
             *           (list of supported <securePCO>s),(list of supported <IPv4_MTU_discovery>s),
             *           (list of supported <Local_Addr_Ind>s),(list of supported <NonIP_MTU_discovery>s),
             *           (list of supported <Reliable_Data_Service>s) [...]]
             *
             * If the MT supports several PDP types, <PDP_type>, the parameter value ranges for each <PDP_type>
             *   are returned on a separate line
             */
             //******kt change bug for bc260y 2022-10-8********start****/
#ifdef FEATURE_BC260Y_AT_ENABLE
            ret = atcReply(atHandle, AT_RC_OK, 0, (CHAR *)"+CGDCONT: (0-10),(\"IP\",\"IPV6\",\"IPV4V6\",\"PPP\",\"Non-IP\"),,,,,(0,1),(0-3),(0-2),(0,1),(0,1),(0,1),(0,1),(0,1),(0,1),(0,1)");      
#elif (FEATURE_SLM130F_BC28F_ENABLE || FEATURE_SLM190_ENABLE)
            ret = atcReply(atHandle, AT_RC_OK, 0, (CHAR *)"+CGDCONT:(0-10),(\"IP\",\"NONIP\",\"IPV6\",\"IPV4V6\"),,,(0),(0,1),,,,,(0,1),(0,1)");//kt_change at 11-21
#else
	 		ret = atcReply(atHandle, AT_RC_OK, 0, (CHAR *)"(0-10),(\"IP\",\"IPV6\",\"IPV4V6\",\"PPP\",\"Non-IP\"),,,,,(0,1),(0-3),(0-2),(0,1),(0,1),(0,1),(0,1),(0,1),(0,1),(0,1)");
#endif
 			//******kt change bug for bc260y 2022-10-8********end****/
			break;
        }

        case AT_READ_REQ:    /* AT+CGDCONT?  */
        {
            ret = psGetCGDCONTCid(atHandle);
            break;
        }

        case AT_SET_REQ:      /* AT+CGDCONT= */
        {
            memset(&pdpCtxInfo, 0, sizeof(pdpCtxInfo));

            /* 0. <cid> */
            if (atGetNumValue(pParamList, 0, &cid, ATC_CGDCONT_0_CID_VAL_MIN, ATC_CGDCONT_0_CID_VAL_MAX, ATC_CGDCONT_0_CID_VAL_DEFAULT) == AT_PARA_ERR)
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, 0);
                break;
            }
            pdpCtxInfo.cid = cid;

            /* AT+CGDCONT=<cid>, causes the values for context number <cid> to become undefined */
            if (pParamList[1].bDefault && pParamList[2].bDefault && pParamList[3].bDefault &&
                pParamList[4].bDefault && pParamList[5].bDefault)
            {
                ret = psDeleteCGDCONTContext(atHandle, cid);
                break;
            }

            /* 1: <pdp_type> */
            if (atGetStrValue(pParamList, 1, paraStr, 10, &paraStrLen, (CHAR *)ATC_CGDCONT_1_PDPTYPE_STR_DEFAULT) != AT_PARA_ERR)
            {
                if (paraStrLen == 0)
                {
                    pdpCtxInfo.pdnType = CMI_PS_PDN_TYPE_IP_V4;
                }
                else
                {
                    if (strcasecmp("IP", (char *)paraStr) == 0)
                    {
                        pdpCtxInfo.pdnType = CMI_PS_PDN_TYPE_IP_V4;
                    }
                    else if(strcasecmp("IPV6", (char *)paraStr) == 0)
                    {
                        pdpCtxInfo.pdnType = CMI_PS_PDN_TYPE_IP_V6;
                    }
                    else if(strcasecmp("IPV4V6", (char *)paraStr) == 0)
                    {
                        pdpCtxInfo.pdnType = CMI_PS_PDN_TYPE_IP_V4V6;
                    }
#if (FEATURE_SLM130F_BC28F_ENABLE || FEATURE_SLM190_ENABLE)
                    else if(strcasecmp("NONIP", (char *)paraStr) == 0)
#else
                    else if(strcasecmp("Non-IP", (char *)paraStr) == 0)
#endif
                    {
                        pdpCtxInfo.pdnType = CMI_PS_PDN_TYPE_NON_IP;
                    }
                    else
                    {
                        ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, 0);
                        break;
                    }
                }
            }
            else
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, 0);
                break;
            }

            /* 2: <APN> */
            memset(paraStr, 0x00, sizeof(paraStr));
            paraStrLen  = 0;
            if (atGetStrValue(pParamList, 2, paraStr, ATC_CGDCONT_2_APN_STR_MAX_LEN, &paraStrLen, ATC_CGDCONT_2_APN_STR_DEFAULT) != AT_PARA_ERR)
            {
                if (paraStrLen != 0)
                {
                    if (atCheckApnName(paraStr, paraStrLen) == FALSE)
                    {
                        ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_ALLOW, 0);
                        break;
                    }
                    pdpCtxInfo.apnLength    = paraStrLen;
                    memcpy(pdpCtxInfo.apnStr, paraStr, paraStrLen);
                }
            }
            else if (pParamList[2].value.pStr == PNULL)
            {
                 //let empty Apn continue.
            }
            else
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, 0);
                break;
            }
			
            /* 3:<PDP address> Extract the PDP Address<3:PDP address> */
            /* "PDP_addr" is ignored with the set command */
            /* 4:<d_comp> Now get the D_COMP, don't use */
            /* 5:<h_comp> Now get the H_COMP, don't use */
            /* "d_comp" & "h_comp" is for 2/3G, don't need */
			
            /* 6: <ipv4 address alloc> IPv4AddrAlloc */
			
            if (atGetNumValue(pParamList, 6, &intParam, ATC_CGDCONT_6_IPV4ADDRALLOC_VAL_MIN, ATC_CGDCONT_6_IPV4ADDRALLOC_VAL_MAX, ATC_CGDCONT_6_IPV4ADDRALLOC_VAL_DEFAULT) != AT_PARA_ERR)
            {
                pdpCtxInfo.ipv4AlloTypePresent = (intParam == ATC_CGDCONT_6_IPV4ADDRALLOC_VAL_DEFAULT ? FALSE:TRUE);
                pdpCtxInfo.ipv4AlloType = intParam;
            }
            else
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, 0);
                break;
            }

            /* 7: <request type> */
            if(atGetNumValue(pParamList, 7, &intParam, ATC_CGDCONT_7_PARA_VAL_MIN, ATC_CGDCONT_7_PARA_VAL_MAX, ATC_CGDCONT_7_PARA_VAL_DEFAULT) != AT_PARA_ERR)
            {
                if (intParam == 1)
                {
                    ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, 0);
                    break;
                }
                pdpCtxInfo.reqTypePresent   = TRUE;
                pdpCtxInfo.reqType          = intParam;
            }
            else
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, 0);
                break;
            }

            /* 8: <P-CSCF address> */
            if (atGetNumValue(pParamList, 8, &intParam, ATC_CGDCONT_8_PARA_VAL_MIN, ATC_CGDCONT_8_PARA_VAL_MAX, ATC_CGDCONT_8_PARA_VAL_DEFAULT) != AT_PARA_ERR)
            {
                pdpCtxInfo.pcscfDisTypePresent  = (intParam == ATC_CGDCONT_8_PARA_VAL_DEFAULT ? FALSE:TRUE);
                pdpCtxInfo.pcscfDisType         = intParam;
            }
            else
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, 0);
                break;
            }

            /* 9: <IM_CN_signalling_Flag_IND> */
            if (atGetNumValue(pParamList, 9, &intParam, ATC_CGDCONT_9_PARA_VAL_MIN, ATC_CGDCONT_9_PARA_VAL_MAX, ATC_CGDCONT_9_PARA_VAL_DEFAULT) != AT_PARA_ERR)
            {
                pdpCtxInfo.imCnSigFlagPresent   = (intParam == ATC_CGDCONT_9_PARA_VAL_DEFAULT ? FALSE:TRUE);
                pdpCtxInfo.imCnSigFlag          = intParam;
            }
            else
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, 0);
                break;
            }

            /* 10: NSLPI */
            if(atGetNumValue(pParamList, 10, &intParam, ATC_CGDCONT_10_PARA_VAL_MIN, ATC_CGDCONT_10_PARA_VAL_MAX, ATC_CGDCONT_10_PARA_VAL_DEFAULT) != AT_PARA_ERR)
            {
                  pdpCtxInfo.NSLPIPresent   = (intParam == ATC_CGDCONT_10_PARA_VAL_DEFAULT ? FALSE:TRUE);
                  pdpCtxInfo.NSLPI          = intParam;
            }
            else
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, 0);
                break;
            }

 
#if (FEATURE_SLM130F_BC28F_ENABLE || FEATURE_SLM190_ENABLE)
            /* null */
#else
            /* 11: <security PCO>, not support */
            /* 12: <ipv4 MTU discovery> */
            if (atGetNumValue(pParamList, 12, &intParam, ATC_CGDCONT_12_PARA_VAL_MIN, ATC_CGDCONT_12_PARA_VAL_MAX, ATC_CGDCONT_12_PARA_VAL_DEFAULT) != AT_PARA_ERR)
            {
                pdpCtxInfo.ipv4MtuDisTypePresent    = (intParam == ATC_CGDCONT_12_PARA_VAL_DEFAULT ? FALSE:TRUE);
                pdpCtxInfo.ipv4MtuDisByNas          = intParam;
            }
            else
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, 0);
                break;
            }

            /* 13: <local address ind>, not support */

            /* 14: <Non-IP MTU size> */
            if (atGetNumValue(pParamList, 14, &intParam, ATC_CGDCONT_14_PARA_VAL_MIN, ATC_CGDCONT_14_PARA_VAL_MAX, ATC_CGDCONT_14_PARA_VAL_DEFAULT) != AT_PARA_ERR)
            {
                pdpCtxInfo.nonIpMtuDisTypePresent   = (intParam == ATC_CGDCONT_14_PARA_VAL_DEFAULT ? FALSE:TRUE);
                pdpCtxInfo.nonIpMtuDisByNas         = intParam;
            }
            else
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, 0);
                break;
            }
			
			/* 15: <reliable_data_service> 
			Note: In the core shifting native instruction, for the+CGDCONT command, the query has 16 parameters, and the last parameter is<relevant_ data_ service>,
			However, the setting command cannot set this parameter. The document is explained as follows:
			Integer; Indicates whether the UE is using reliable data services for PDN
			0 ---- PDN connection does not use reliable data service
			1 --- PDN connection is using reliable data service (not supported) */
#endif
			
//******kt change bug for bc260y 2022-10-20********start****/				
#ifdef FEATURE_BC260Y_AT_ENABLE
			cid_vaild[cid] = CID_SET_VIALD;
#endif
//******kt change bug for bc260y 2022-10-20********end****/ 

            ret = psSetCdgcont(atHandle, &pdpCtxInfo);
            break;
        }

        default:
        {
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
    }

    return ret;
}

/**
  \fn          CmsRetId psCGDSCONT(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   pParamList
  \param[in]   paramMaxNum
  \param[in]   paramRealNum
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId  psCGDSCONT(const AtCmdInputContext *pAtCmdReq)
{
    return CMS_FAIL;
}

/**
  \fn          CmsRetId psCEQOS(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   pParamList
  \param[in]   paramMaxNum
  \param[in]   paramRealNum
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId  psCEQOS(const AtCmdInputContext *pAtCmdReq)
{
    return CMS_FAIL;
}

/**
  \fn          CmsRetId psCGEQOS(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   pParamList
  \param[in]   paramMaxNum
  \param[in]   paramRealNum
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId  psCGEQOS(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId    ret = CMS_FAIL;
    UINT32      atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32      operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;
    INT32   cid = 0;
    INT32   qci = 0;
    INT32   dlgbr = 0;
    INT32   ulgbr = 0;
    INT32   dlmbr = 0;
    INT32   ulmbr = 0;
    CHAR    RspBuf[64]={0};
    CmiPsEpsQosParams params;
    memset(&params,0,sizeof(CmiPsEpsQosParams));

    switch (operaType)
    {
        case AT_TEST_REQ:     /* AT+CGEQOS=? */
            //CMI_PS_GET_EPS_QOS_SETTING_CAPA_REQ
            sprintf((char*)RspBuf, "+CGEQOS: (0-10),(0,1-4,5-9,75,79)");
            ret = atcReply(atHandle, AT_RC_OK, 0, (char*)RspBuf);

            break;
        case AT_READ_REQ:      /* AT+CGEQOS? */
        {
            ret = psGetCGEQOSQualityService(atHandle);
            break;
        }

        case AT_SET_REQ:      /* AT+CGEQOS= */
        {
            /* <cid> */
            if (atGetNumValue(pParamList, 0, &cid, ATC_CGEQOS_0_CID_VAL_MIN, ATC_CGEQOS_0_CID_VAL_MAX, ATC_CGEQOS_0_CID_VAL_DEFAULT) != AT_PARA_ERR)
            {
                if (pParamList[1].bDefault && pParamList[2].bDefault && pParamList[3].bDefault && pParamList[4].bDefault && pParamList[5].bDefault)
                {
                    params.cid = cid;
                    ret = psDeleteCGEQOSQualityService(atHandle, cid);
                }
                else
                {
                    if (atGetNumValue(pParamList, 1, &qci, ATC_CGEQOS_1_QCI_VAL_MIN, ATC_CGEQOS_1_QCI_VAL_MAX, ATC_CGEQOS_1_QCI_VAL_DEFAULT) != AT_PARA_ERR)
                    {
                        if(((qci == 0)||(qci >= 5 && qci <= 9)||(qci == 79))&&(pParamList[2].bDefault && pParamList[3].bDefault && pParamList[4].bDefault && pParamList[5].bDefault))
                        {
                            params.cid = cid;
                            params.qci = qci;
                            params.gbrMbrPresent = FALSE;
                            ret = psSetCGEQOSQualityService(atHandle, &params);
                        }
                        else if((qci > 0 && qci < 5)||(qci == 75))
                        {
                            if(atGetNumValue(pParamList, 2, &dlgbr, ATC_CGEQOS_2_DLGBR_VAL_MIN, ATC_CGEQOS_2_DLGBR_VAL_MAX, ATC_CGEQOS_2_DLGBR_VAL_DEFAULT) != AT_PARA_ERR)
                            {
                                if(atGetNumValue(pParamList, 3, &ulgbr, ATC_CGEQOS_3_ULGBR_VAL_MIN, ATC_CGEQOS_3_ULGBR_VAL_MAX, ATC_CGEQOS_3_ULGBR_VAL_DEFAULT) != AT_PARA_ERR)
                                {
                                    if(atGetNumValue(pParamList, 4, &dlmbr, ATC_CGEQOS_4_DLMBR_VAL_MIN, ATC_CGEQOS_4_DLMBR_VAL_MAX, ATC_CGEQOS_4_DLMBR_VAL_DEFAULT) != AT_PARA_ERR)
                                    {
                                        if(atGetNumValue(pParamList, 5, &ulmbr, ATC_CGEQOS_5_ULMBR_VAL_MIN, ATC_CGEQOS_5_ULMBR_VAL_MAX, ATC_CGEQOS_5_ULMBR_VAL_DEFAULT) != AT_PARA_ERR)
                                        {
                                            params.cid = cid;
                                            params.qci = qci;
                                            params.gbrMbrPresent = TRUE;
                                            params.dlGBR = dlgbr;
                                            params.dlMBR = dlmbr;
                                            params.ulGBR = ulgbr;
                                            params.ulMBR = ulmbr;
                                            ret = psSetCGEQOSQualityService(atHandle, &params);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }

            if(ret == CMS_RET_SUCC)
            {
                //CGEQOS cnf will call atcReply
            }
            else
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
            }
            break;
        }

        default:
        {
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
    }

    return ret;
}

/**
  \fn          CmsRetId psCGEQOSRDP(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   pParamList
  \param[in]   paramMaxNum
  \param[in]   paramRealNum
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId  psCGEQOSRDP(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32  atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;
    UINT8   cid = 0;

    switch (operaType)
    {
        case AT_TEST_REQ:    /* AT+CGEQOSRDP=? */
        {
            ret = psGetCGEQOSRDPCapsQos(atHandle);
            break;
        }

        case AT_SET_REQ:      /* AT+CGEQOSRDP= */
        {
            if (atGetNumValue(pParamList, 0, (INT32*)&cid,
                              ATC_CGEQOSRDP_0_CID_VAL_MIN, ATC_CGEQOSRDP_0_CID_VAL_MAX, ATC_CGEQOSRDP_0_CID_VAL_DEFAULT) == AT_PARA_OK)
            {
                ret = psSetCGEQOSRDPQualityService(atHandle, cid, FALSE);
            }

            if (ret != CMS_RET_SUCC)
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
            }
            break;
        }

        case AT_EXEC_REQ:   /* AT+CGEQOSRDP */
        {
            /*
             * If the parameter <cid> is omitted, the Quality of Service parameters for all secondary and non secondary active PDP
             *  contexts are returned.
            */
            ret = psSetCGEQOSRDPQualityService(atHandle, 0, TRUE);
            break;
        }

        default:
        {
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
    }

    return ret;
}


/**
  \fn          CmsRetId psCGCONTRDP(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   pParamList
  \param[in]   paramMaxNum
  \param[in]   paramRealNum
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId  psCGCONTRDP(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT8 cid;
    UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;

    switch (operaType)
    {
        case AT_TEST_REQ:    /* AT+CGCONTRDP=? */
        {
            ret = psGetCGCONTRDPCaps(atHandle);
            break;
        }

        case AT_SET_REQ:      /* AT+CGCONTRDP= */
        {
            if (pParamList[0].bDefault == FALSE &&
                atGetNumValue(pParamList, 0, (INT32*)&cid, ATC_CGCONTRDP_0_CID_VAL_MIN, ATC_CGCONTRDP_0_CID_VAL_MAX, ATC_CGCONTRDP_0_CID_VAL_DEFAULT) != AT_PARA_ERR)
            {
                ret = psGetCGCONTRDPParam(atHandle, cid);
            }

            if(ret == CMS_RET_SUCC)
            {
                //CGCONTRDP cnf will call atcReply
            }
            else
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
            }
            break;
        }

        case AT_EXEC_REQ:   /* AT+CGCONTRDP */
        {
            ret = psGetAllCGCONTRDPParam(atHandle);
            break;
        }
        default:
        {
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
    }

    return ret;
}

/**
  \fn          CmsRetId psCEREG(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   pParamList
  \param[in]   paramMaxNum
  \param[in]   paramRealNum
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId  psCEREG(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;
    INT32 regParam;

    switch (operaType)
    {
        case AT_TEST_REQ:              /* AT+CEREG=? */
        {
            ret = psQueryERegOption(atHandle);
            break;
        }

        case AT_READ_REQ:              /* AT+CEREG? */
        {
            ret = psGetERegStatus(atHandle);
            break;
        }

        case AT_SET_REQ:              /* AT+CEREG= */
        {
            if (atGetNumValue(pParamList, 0, &regParam, ATC_CEREG_0_VAL_MIN, ATC_CEREG_0_VAL_MAX, ATC_CEREG_0_VAL_DEFAULT) != AT_PARA_ERR)
            {
                mwSetAndSaveAtChanConfigItemValue(pAtCmdReq->chanId, MID_WARE_AT_CHAN_CEREG_RPT_CFG, regParam);

                ret = atcReply(atHandle, AT_RC_OK, 0, NULL);
            }
            else
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
            }
           break;
        }

        case AT_EXEC_REQ:              /* AT+CEREG */
        default:
        {
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
    }

    return ret;
}

/**
  \fn          CmsRetId psCSCON(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   pParamList
  \param[in]   paramMaxNum
  \param[in]   paramRealNum
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId  psCSCON(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;
    INT32   rptMode = 0;

    switch (operaType)
    {
        case AT_TEST_REQ:              /* AT+CSCON=? */
        {
            ret = atcReply(atHandle, AT_RC_OK, 0, "+CSCON: (0,1)");
            break;
        }

        case AT_READ_REQ:              /* AT+CSCON? */
        {
            ret = psGetCSCON(atHandle);
            break;
        }

        case AT_SET_REQ:              /* AT+CSCON= */
        {
            /*AT+CSCON=[<n>]*/
            if (pParamList[0].bDefault == FALSE &&
                atGetNumValue(pParamList, 0, &rptMode,
                              ATC_CSCON_0_STATE_VAL_MIN, ATC_CSCON_0_STATE_VAL_MAX, ATC_CSCON_0_STATE_VAL_DEFAULT) != AT_PARA_ERR)
            {
                if (rptMode <= ATC_CSCON_RPT_MODE)   //only 0 - 1 support now
                {
                    mwSetAndSaveAtChanConfigItemValue(pAtCmdReq->chanId, MID_WARE_AT_CHAN_CSCON_RPT_CFG, rptMode);

                    ret = atcReply(atHandle, AT_RC_OK, 0, NULL);
                }
                else
                {
                    ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
                }
            }
            else
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
            }

            break;
        }

        case AT_EXEC_REQ:              /* AT+CSCON */
        default:
        {
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
    }

    return ret;
}


/****************************************************************************************
*  FUNCTION:  psParseIpAddrAndMaskFromStr
*
*  PARAMETERS:
*
*  DESCRIPTION: "a1.a2.a3.a4.m1.m2.m3.m4" for IPv4
*               "a1.a2.a3.a4.a5.a6.a7.a8.a9.a10.a11.a12.a13.a14.a15.a16.
*                m1.m2.m3.m4.m5.m6.m7.m8.m9.m10.m11.m12.m13.m14.m15.m16", for IPv6.
*
*  RETURNS: CmsRetId
*
****************************************************************************************/
CmsRetId psParseIpAddrAndMaskFromStr(CmiIpAddr *pCmiIp, const UINT8 *pIpStr)
{
    UINT8   addrList[32]    = {0};
    UINT8   addrNum         = 0, maskLen = 0, tmpIdx = 0, startIdx = 0;
    UINT8   intOffset       = 0;
    UINT32  numVal          = 0;
    const UINT8 *pParse     = pIpStr;

    //UINT8   dotNum  = 0;
    if (pCmiIp == PNULL || pIpStr == PNULL)
    {
        OsaDebugBegin(FALSE, pCmiIp, pIpStr, 0);
        OsaDebugEnd();
        return CMS_INVALID_PARAM;
    }
    pCmiIp->addrType    = CMI_INVALID_IP_ADDR;

    while ((*pParse) != '\0')
    {
        if ((*pParse) == '.')
        {
            if (intOffset == 0)  /* two ".." */
            {
                break;
            }
            else
            {
                /* pervious number parsed */
                if (addrNum > 32)
                {
                    break;
                }

                addrList[addrNum]   = (UINT8)numVal;
                addrNum++;
                intOffset           = 0;
                numVal              = 0;
            }
        }
        else if ((*pParse) >= '0' && (*pParse) <= '9')
        {
            numVal  = (numVal)*10 + ((*pParse) - '0');
            if (numVal > 255)
            {
                break;
            }
            intOffset++;
            #if 0
            if (intOffset >= 2 && numVal < 10)  /* 02 - NOK */
            {
                break;
            }
            #endif
        }
        else if ((*pParse) != ' ' && (*pParse) != '\t')
        {
            break;
        }
        pParse++;
    }

    if ((*pParse) != '\0')
    {
        ECOMM_STRING(UNILOG_ATCMD_EXEC, psParseIpAddrAndMaskFromStr_w_1, P_WARNING,
                     "PS IF, can't decode IP addr and mask from str: %s", pIpStr);
        return CMS_INVALID_PARAM;
    }

    if (intOffset > 0 && addrNum < 32)   //last number
    {
        addrList[addrNum]   = (UINT8)numVal;
        addrNum++;
        intOffset           = 0;
    }
    else
    {
        ECOMM_TRACE(UNILOG_CMS_PS_IL, psParseIpAddrAndMaskFromSt_num_w_1, P_WARNING,3,
                    "PS IF, intOffset: %d, addrNum: %d, numVal: %d, can't decode IP addr and mask from str",
                    intOffset, addrNum, numVal);
        return CMS_INVALID_PARAM;
    }

    if (addrNum != 4 && addrNum != 8 && addrNum != 16 && addrNum != 32)
    {
        ECOMM_TRACE(UNILOG_ATCMD_EXEC, psParseIpAddrAndMaskFromStr_addrNum_w_1, P_WARNING, 1,
                    "PS IF, addr num: %d not right, can't decode IP addr and mask", addrNum);
        return CMS_INVALID_PARAM;
    }

    /* check whether mask is right */
    if (addrNum == 8 || addrNum == 32)
    {
        startIdx    = (addrNum == 8) ? 4 : 16;
        for (tmpIdx = 0; tmpIdx < ((addrNum == 8) ? 4 : 16); tmpIdx++)
        {
            if (addrList[startIdx+tmpIdx] == 0xFF)          //0xFF
                maskLen += 8;
            else if (addrList[startIdx+tmpIdx] == 0xFE)     //0xFE
                maskLen += 7;
            else if (addrList[startIdx+tmpIdx] == 0xFC)     //0xFC
                maskLen += 6;
            else if (addrList[startIdx+tmpIdx] == 0xF8)     //0xF8
                maskLen += 5;
            else if (addrList[startIdx+tmpIdx] == 0xF0)     //0xF0
                maskLen += 4;
            else if (addrList[startIdx+tmpIdx] == 0xE0)     //0xE0
                maskLen += 3;
            else if (addrList[startIdx+tmpIdx] == 0xC0)     //0xC0
                maskLen += 2;
            else if (addrList[startIdx+tmpIdx] == 0x80)     //0x80
                maskLen += 1;
            else if (addrList[startIdx+tmpIdx] == 0x00)     //0x00
                maskLen += 0;
            else
            {
                ECOMM_TRACE(UNILOG_ATCMD_EXEC, psParseIpAddrAndMaskFromStr_mask_w_1, P_WARNING, 2,
                            "PS IF, ip mask: %d, not right, idx: %d, can't decode IP addr and mask",
                            addrList[startIdx+tmpIdx], startIdx+tmpIdx);
                return CMS_INVALID_PARAM;
            }
        }
    }

    /* check is done, set return info */
    if (addrNum == 4 || addrNum == 8)
    {
        pCmiIp->addrType        = CMI_IPV4_ADDR;
        pCmiIp->subnetLength    = maskLen;
        memcpy(pCmiIp->addrData, addrList, 4);
    }
    else
    {
        pCmiIp->addrType        = CMI_FULL_IPV6_ADDR;
        pCmiIp->subnetLength    = maskLen;
        memcpy(pCmiIp->addrData, addrList, 16);
    }

    return CMS_RET_SUCC;
}

/****************************************************************************************
*  FUNCTION:  psParsePfPortInfoFromStr
*
*  PARAMETERS:
*
*  DESCRIPTION: "f.t" => example: "31160.31160"
*
*  RETURNS: CmsRetId
*
****************************************************************************************/
CmsRetId psParsePfPortInfoFromStr(CmiPsPfPortInfo *pPfPortInfo, const UINT8 *pStr)
{
    UINT32  minPort     = 0, maxPort = 0;
    BOOL    dotFound    = FALSE;
    const UINT8 *pParse = pStr;
    UINT8   minByteNum  = 0, maxByteNum = 0;

    if (pPfPortInfo == PNULL || pStr == PNULL)
    {
        OsaDebugBegin(FALSE, pPfPortInfo, pStr, 0);
        OsaDebugEnd();
        return CMS_INVALID_PARAM;
    }

    while ((*pParse) != '\0')
    {
        if ((*pParse) == '.')
        {
            if (dotFound)
            {
                break;
            }
            dotFound    = TRUE;
        }
        else if ((*pParse) >= '0' && (*pParse) <= '9')
        {
            if (dotFound)
            {
                maxByteNum++;
                maxPort = maxPort*10 + ((*pParse) - '0');
            }
            else
            {
                minByteNum++;
                minPort = minPort*10 + ((*pParse) - '0');
            }

            if (minPort > 0xFFFF || maxPort > 0xFFFF)
            {
                break;
            }
        }
        else if ((*pParse) != ' ' && (*pParse) != '\t')
        {
            break;
        }

        pParse++;
    }

    if ((*pParse) != '\0' || maxByteNum == 0 || minByteNum == 0 || maxPort < minPort)
    {
        ECOMM_TRACE(UNILOG_ATCMD_EXEC, psParsePfPortInfoFromStr_w_1, P_WARNING, 2,
                    "PS IF, can't parse port range: %d,%d from str", minPort, maxPort);
        return CMS_INVALID_PARAM;
    }

    pPfPortInfo->min    = minPort;
    pPfPortInfo->max    = maxPort;

    return CMS_RET_SUCC;
}

/****************************************************************************************
*  FUNCTION:  psParseTosMaskFromStr
*
*  PARAMETERS:
*
*  DESCRIPTION: The string is given as dot-separated numeric (0-255) parameters on the form "t.m"
*
*  RETURNS: CmsRetId
*
****************************************************************************************/
CmsRetId psParseTosMaskFromStr(UINT8 *pTos, UINT8 *pTosMask, const UINT8 *pStr)
{
    const UINT8 *pDot   = pStr;
    UINT32      intVal  = 0, firstCount = 0;

    if (pTos == PNULL || pTosMask == PNULL || pStr == PNULL)
    {
        OsaDebugBegin(FALSE, pTosMask, pStr, 0);
        OsaDebugEnd();
        return CMS_INVALID_PARAM;
    }

    while ((*pDot) != '\0' && (*pDot) != '.')
    {
        firstCount++;
        pDot++;
    }

    if ((*pDot) == '\0' || firstCount == 0)
    {
        ECOMM_STRING(UNILOG_ATCMD_EXEC, psParseTosMaskFromStr_w_1, P_WARNING,
                     "PS IF, can't parse TOS and mask from str: %s", pStr);
        return CMS_INVALID_PARAM;
    }

    /* TOS */
    if (cmsDecStrToUInt(&intVal, pStr, firstCount))
    {
        if (intVal > 255)
        {
            ECOMM_STRING(UNILOG_ATCMD_EXEC, psParseTosMaskFromStr_w_2, P_WARNING,
                         "PS IF, invalid TOS, str: %s", pStr);
            return CMS_INVALID_PARAM;
        }

        (*pTos)     = (UINT8)intVal;
    }
    else
    {
        ECOMM_STRING(UNILOG_ATCMD_EXEC, psParseTosMaskFromStr_w_3, P_WARNING,
                     "PS IF, can't parse TOS from str: %s", pStr);
        return CMS_INVALID_PARAM;
    }

    /* mask */
    if (cmsDecStrToUInt(&intVal, pDot+1, strlen((CHAR *)(pDot+1))))
    {
        if (intVal > 255)
        {
            ECOMM_STRING(UNILOG_CMS_PS_IL, psParseTosMaskFromStr_w_4, P_WARNING,
                         "PS IF, invalid TOS MASK, str: %s", pStr);
            return CMS_INVALID_PARAM;
        }
        (*pTosMask)     = (UINT8)intVal;
    }
    else
    {
        ECOMM_STRING(UNILOG_ATCMD_EXEC, psParseTosMaskFromStr_w_5, P_WARNING,
                     "PS IF, can't parse TOS MASK from str: %s", pStr);
        return CMS_INVALID_PARAM;
    }

    return CMS_RET_SUCC;
}


/**
  \fn          CmsRetId psCGTFT(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   pParamList
  \param[in]   paramMaxNum
  \param[in]   paramRealNum
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId  psCGTFT(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId    ret         = CMS_FAIL;
    UINT32      atHandle    = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32      operaType   = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP      pParamList  = pAtCmdReq->pParamList;
    CmiPsPacketFilter   pktFiler    = {0};
    UINT8   *pStrParam  = PNULL;        //ATEC_IND_RESP_256_STR_LEN
    UINT16  strParamLen = 0;
    INT32   cid = 0, intParam = 0;
    AtParaRet   paraRet = AT_PARA_OK;

    switch (operaType)
    {
        case AT_TEST_REQ:    /* AT+CGTFT=? */
        {
            ret = atcReply(atHandle,AT_RC_CONTINUE,0,(char *)"+CGTFT:\"IP\",(1-16),(0-255),(\"0.0.0.0.0.0.0.0\"-\"255.255.255.255.255.255.255.255\"),(0-255),(\"0.0\"-\"65535.65535\"),(\"0.0\"-\"65535.65535\"),(0-FFFFFFFF),(\"0.0\"-\"255.255\"),,(0-3)");
            ret = atcReply(atHandle,AT_RC_OK,0,(char *)"+CGTFT:\"IPV6\",(1-16),(0-255),(\"0.0.0.0.0.0.0.0.0.0.0.0.0.0.0.0.0.0.0.0.0.0.0.0.0.0.0.0.0.0.0.0\"-\"255.255.255.255.255.255.255.255.255.255.255.255.255.255.255.255.255.255.255.255.255.255.255.255.255.255.255.255.255.255.255.255\"),(0-255),(\"0.0\"-\"65535.65535\"),(\"0.0\"-\"65535.65535\"),(0-FFFFFFFF),(\"0.0\"-\"255.255\"),(0-FFFFF),(0-3)");
            break;
        }

        case AT_READ_REQ:    /* AT+CGTFT? */
        {
            ret = psGetCGTFT(atHandle);
            break;
        }

        case AT_SET_REQ:      /* AT+CGTFT= */
        {
            /*
             * AT+CGTFT=[<cid>,[<packet filter identifier>,<evaluation precedence index>[,<remote address and subnet mask>
             *          [,<protocol number (ipv4) / next header (ipv6)>[,<local port range>[,<remote port range>
             *          [,<ipsec security parameter index (spi)>[,<type of service (tos) (ipv4) and mask/traffic class (ipv6) and mask>
             *          [,<flow label (ipv6)>[,<direction>[,<local address and subnet mask>[,<QRI>[,<traffic_segregation>]]]]]]]]]]]]]
            */
            if (atGetNumValue(pParamList, 0, &cid,
                              ATC_CGTFT_0_CID_VAL_MIN, ATC_CGTFT_0_CID_VAL_MAX, ATC_CGTFT_0_CID_VAL_DEFAULT) != AT_PARA_OK)
            {
                ECOMM_TRACE(UNILOG_ATCMD_EXEC, psCGTFT_cid_w_1, P_WARNING, 1,
                            "AT CMD CGTFT, cid not right: %d", cid);
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
                break;
            }
            pktFiler.cid    = (UINT8)cid;

            /* all other parameters not input */
            if (pParamList[1].bDefault && pParamList[2].bDefault && pParamList[3].bDefault && pParamList[4].bDefault &&
                pParamList[5].bDefault && pParamList[6].bDefault && pParamList[7].bDefault && pParamList[8].bDefault &&
                pParamList[9].bDefault && pParamList[10].bDefault)
            {
                ret = psDeleteTft(atHandle, cid);

                if (ret != CMS_RET_SUCC)
                {
                    ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
                }
                break;
            }

            /*1 & 2: [<packet filter identifier>,<evaluation precedence index> */
            if (atGetNumValue(pParamList, 1, &intParam,
                              ATC_CGTFT_1_PF_ID_VAL_MIN, ATC_CGTFT_1_PF_ID_VAL_MAX, ATC_CGTFT_1_PF_ID_VAL_DEFAULT) != AT_PARA_OK)
            {
                ECOMM_TRACE(UNILOG_ATCMD_EXEC, psCGTFT_pfid_w_1, P_WARNING, 1,
                              "AT CMD CGTFT, packet filter id not right: %d", intParam);
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
                break;
            }
            pktFiler.pktFilterId    = (UINT8)(intParam - 1);

            if (atGetNumValue(pParamList, 2, &intParam,
                              ATC_CGTFT_2_EP_IDX_VAL_MIN, ATC_CGTFT_2_EP_IDX_VAL_MAX, ATC_CGTFT_2_EP_IDX_VAL_DEFAULT) != AT_PARA_OK)
            {
                ECOMM_TRACE(UNILOG_ATCMD_EXEC, psCGTFT_epid_w_1, P_WARNING, 1,
                            "AT CMD CGTFT, evaluation precedence index not right: %d", intParam);
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
                break;
            }
            pktFiler.epIdx          = (UINT8)intParam;

            /*3: [,<remote address and subnet mask>*/
            pStrParam   = OsaAllocZeroMemory(ATEC_IND_RESP_256_STR_LEN);
            if (pStrParam == PNULL)
            {
                ECOMM_TRACE(UNILOG_ATCMD_EXEC, psCGTFT_buf_w_1, P_WARNING, 1,
                            "AT CMD CGTFT, no mem left for size: %d", ATEC_IND_RESP_256_STR_LEN);
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_MEMORY_FAILURE, NULL);
                break;
            }

            paraRet = atGetStrValue(pParamList, 3, pStrParam, ATEC_IND_RESP_256_STR_LEN, &strParamLen, PNULL);
            if (paraRet == AT_PARA_OK)
            {
                ret = psParseIpAddrAndMaskFromStr(&(pktFiler.remoteAddrAndMask), pStrParam);
                if (ret != CMS_RET_SUCC)
                {
                    ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
                    break;
                }
            }
            else if (paraRet == AT_PARA_DEFAULT || atBeEmptyStrParam(pParamList, 3))
            {
                pktFiler.remoteAddrAndMask.addrType     = CMI_INVALID_IP_ADDR;
            }
            else
            {
                ECOMM_TRACE(UNILOG_ATCMD_EXEC, psCGTFT_remote_w_1, P_WARNING, 0,
                            "AT CMD CGTFT, remote address not right");
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
                break;
            }

            /*4: [,<protocol number (ipv4) / next header (ipv6)>*/
            paraRet = atGetNumValue(pParamList, 4, &intParam,
                                    ATC_CGTFT_4_PROTO_ID_VAL_MIN, ATC_CGTFT_4_PROTO_ID_VAL_MAX, ATC_CGTFT_4_PROTO_ID_VAL_DEFAULT);
            if (paraRet == AT_PARA_OK)
            {
                pktFiler.protIdPresent  = TRUE;
                pktFiler.protId         = (UINT8)intParam;
            }
            else if (paraRet == AT_PARA_DEFAULT)
            {
                pktFiler.protIdPresent  = FALSE;
            }
            else
            {
                ECOMM_TRACE(UNILOG_ATCMD_EXEC, psCGTFT_protId_w_1, P_WARNING, 0,
                            "AT CMD CGTFT, protId not right");
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
                break;
            }

            /*5: [,<local port range>*/
            memset(pStrParam, 0x00, ATEC_IND_RESP_256_STR_LEN);
            strParamLen = 0;
            paraRet = atGetStrValue(pParamList, 5, pStrParam, ATEC_IND_RESP_256_STR_LEN, &strParamLen, PNULL);
            if (paraRet == AT_PARA_OK)  /* "31160.31160" */
            {
                pktFiler.localPortPresent   = TRUE;
                ret = psParsePfPortInfoFromStr(&(pktFiler.localPort), pStrParam);
                if (ret != CMS_RET_SUCC)
                {
                    ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
                    break;
                }
            }
            else if (paraRet == AT_PARA_DEFAULT || atBeEmptyStrParam(pParamList, 5))
            {
                pktFiler.localPortPresent   = FALSE;
            }
            else
            {
                ECOMM_TRACE(UNILOG_ATCMD_EXEC, psCGTFT_port_w_1, P_WARNING, 0,
                            "AT CMD CGTFT, local port range not right");
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
                break;
            }

            /*6: [,<remote port range> */
            memset(pStrParam, 0x00, ATEC_IND_RESP_256_STR_LEN);
            strParamLen = 0;
            paraRet = atGetStrValue(pParamList, 6, pStrParam, ATEC_IND_RESP_256_STR_LEN, &strParamLen, PNULL);
            if (paraRet == AT_PARA_OK)
            {
                pktFiler.remotePortPresent  = TRUE;
                ret = psParsePfPortInfoFromStr(&(pktFiler.remotePort), pStrParam);
                if (ret != CMS_RET_SUCC)
                {
                    ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
                    break;
                }
            }
            else if (paraRet == AT_PARA_DEFAULT || atBeEmptyStrParam(pParamList, 6))
            {
                pktFiler.remotePortPresent  = FALSE;
            }
            else
            {
                ECOMM_TRACE(UNILOG_ATCMD_EXEC, psCGTFT_port_w_2, P_WARNING, 0,
                            "AT CMD CGTFT, remote port range not right");
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
                break;
            }

            /*7: [,<ipsec security parameter index (spi)> */
            /*numeric value in hexadecimal format. The value range is from 00000000 to FFFFFFFF.*/
            memset(pStrParam, 0x00, ATEC_IND_RESP_256_STR_LEN);
            strParamLen = 0;
            paraRet = atGetStrValue(pParamList, 7, pStrParam, ATEC_IND_RESP_256_STR_LEN, &strParamLen, PNULL);
            if (paraRet == AT_PARA_OK)
            {
                if (cmsHexStrToUInt(&(pktFiler.ipSpi), pStrParam, strParamLen))
                {
                    pktFiler.ipSpiPresent   = TRUE;
                }
                else
                {
                    ECOMM_TRACE(UNILOG_ATCMD_EXEC, psCGTFT_ipsec_w_1, P_WARNING, 0,
                                "AT CMD CGTFT, ipsec not right, can't parse");
                    ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
                    break;
                }
            }
            else if (paraRet == AT_PARA_DEFAULT || atBeEmptyStrParam(pParamList, 7))
            {
                pktFiler.ipSpiPresent       = FALSE;
            }
            else
            {
                ECOMM_TRACE(UNILOG_ATCMD_EXEC, psCGTFT_ipsec_w_2, P_WARNING, 0,
                            "AT CMD CGTFT, ipsec not right");
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
                break;
            }

            /*8: [,<type of service (tos) (ipv4) and mask/traffic class (ipv6) and mask> */
            /* The string is given as dot-separated numeric (0-255) parameters on the form "t.m" */
            memset(pStrParam, 0x00, ATEC_IND_RESP_256_STR_LEN);
            strParamLen = 0;
            paraRet = atGetStrValue(pParamList, 8, pStrParam, ATEC_IND_RESP_256_STR_LEN, &strParamLen, PNULL);
            if (paraRet == AT_PARA_OK)
            {
                ret = psParseTosMaskFromStr(&(pktFiler.tosTc), &(pktFiler.tosTcMask), pStrParam);
                if (ret != CMS_RET_SUCC)
                {
                    ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
                    break;
                }
                else
                {
                    pktFiler.tosPresent = TRUE;
                }
            }
            else if (paraRet == AT_PARA_DEFAULT || atBeEmptyStrParam(pParamList, 8))
            {
                pktFiler.tosPresent     = FALSE;
            }
            else
            {
                ECOMM_TRACE(UNILOG_ATCMD_EXEC, psCGTFT_tos_w_2, P_WARNING, 0,
                            "AT CMD CGTFT, tos and mask not right");
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
                break;
            }

            /*9: [,<flow label (ipv6)> */
            /* <flow label (ipv6)>: numeric value in hexadecimal format. The value range is from 00000 to FFFFF. Valid for IPv6 only.*/
            memset(pStrParam, 0x00, ATEC_IND_RESP_256_STR_LEN);
            strParamLen = 0;
            paraRet = atGetStrValue(pParamList, 9, pStrParam, ATEC_IND_RESP_256_STR_LEN, &strParamLen, PNULL);
            if (paraRet == AT_PARA_OK)
            {
                if (cmsHexStrToUInt(&(pktFiler.ipv6FL), pStrParam, strParamLen) &&
                    pktFiler.ipv6FL < 0xFFFFF)
                {
                    pktFiler.ipv6FLPresent  = TRUE;
                }
                else
                {
                    ECOMM_TRACE(UNILOG_ATCMD_EXEC, psCGTFT_ipv6fl_w_1, P_WARNING, 0,
                                "AT CMD CGTFT, can not parse ipv6 fl: %d", pktFiler.ipv6FL);
                    ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
                    break;
                }
            }
            else if (paraRet == AT_PARA_DEFAULT || atBeEmptyStrParam(pParamList, 9))
            {
                pktFiler.ipv6FLPresent      = FALSE;
            }
            else
            {
                ECOMM_TRACE(UNILOG_ATCMD_EXEC, psCGTFT_ipv6fl_w_2, P_WARNING, 0,
                            "AT CMD CGTFT, ipv6 fl not right");
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
                break;
            }

            /*10: [,<direction>,  integer type, [0-3] */
            paraRet = atGetNumValue(pParamList, 10, &intParam,
                                    ATC_CGTFT_10_DIRECTION_VAL_MIN, ATC_CGTFT_10_DIRECTION_VAL_MAX, ATC_CGTFT_10_DIRECTION_VAL_DEFAULT);
            if (paraRet == AT_PARA_OK)
            {
                pktFiler.direction  = intParam;
            }
            else if (paraRet == AT_PARA_DEFAULT)
            {
                pktFiler.direction  = 0;
            }
            else
            {
                ECOMM_TRACE(UNILOG_ATCMD_EXEC, psCGTFT_dir_w_1, P_WARNING, 0,
                            "AT CMD CGTFT, direction not right: %d", intParam);
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
                break;
            }

            /*11: [,<local address and subnet mask>, not support */
            /*12: [,<QRI>, not support */
            /*13: [,<traffic_segregation>], not support */

            /* all parameters parsed */
            ret = psSetTftFilter(atHandle, &pktFiler);

            if (ret != CMS_RET_SUCC)
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
            }
            break;
        }

        case AT_EXEC_REQ:   /* AT+CGTFT */
        default:
        {
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
    }

    if (pStrParam != PNULL)
    {
        OsaFreeMemory(&pStrParam);
    }

    return ret;
}

/**
  \fn          CmsRetId psCSODCP(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   pParamList
  \param[in]   paramMaxNum
  \param[in]   paramRealNum
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId  psCSODCP(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;
    INT32   cid = 0, cpdLen = 0, cpdBufSize = 0, rai = 0, type = 0;
    UINT16  cpDataStrLen = 0;
    UINT8   *strCpdata = PNULL;
    MtErrorResultCode   errCode = CME_SUCC;

    switch (operaType)
    {
        case AT_TEST_REQ:   /* AT+CSODCP=? */
        {
            /*
             * +CSODCP: (range of supported <cid>s),(maximum number of octets of user data indicated by <cpdata_length>),
             *          (list of supported <RAI>s),(list of supported <type_of_user_data>s)
            */
            ret = atcReply(atHandle, AT_RC_OK, CME_SUCC, "+CSODCP: (0-10),(950),(0-2),(0,1)");
            break;
        }

        case AT_SET_REQ:      /* AT+CSODCP= */
        {
            /* +CSODCP=<cid>,<cpdata_length>,<cpdata>[,<RAI>[,<type_of_user_data>]] */
            if (atGetNumValue(pParamList, 0, &cid,
                              ATC_CSODCP_0_CID_VAL_MIN, ATC_CSODCP_0_CID_VAL_MAX, ATC_CSODCP_0_CID_VAL_DEFAULT) != AT_PARA_OK)
            {
                ECOMM_TRACE(UNILOG_ATCMD_EXEC, psCSODCP_cid_1, P_WARNING, 0, "AT CMD: CSODCP, invalid input CID");
                errCode = CME_INCORRECT_PARAM;
            }

            /*<cpdata_length>*/
            if (errCode == CME_SUCC &&
                atGetNumValue(pParamList, 1, &cpdLen,
                              ATC_CSODCP_1_CPD_VAL_MIN, ATC_CSODCP_1_CPD_VAL_MAX, ATC_CSODCP_1_CPD_VAL_DEFAULT) != AT_PARA_OK)
            {
                ECOMM_TRACE(UNILOG_ATCMD_EXEC, psCSODCP_length_1, P_WARNING, 0, "AT CMD: CSODCP, invalid input cpdata_length");
                errCode = CME_INCORRECT_PARAM;
            }

            /*
             * Calc string data buffer size, and alloc memory
             * example: cpdata_length = 2, cpdata = "34A8", so here, data string length = 4;
            */
            cpdBufSize = (cpdLen*2 + 1 + 3)&0xFFFFFFFC;     /*+1, for '\0', and +3 is for 4 bytes aligned*/
            strCpdata = (UINT8 *)OsaAllocMemory(cpdBufSize);

            if (strCpdata == PNULL)
            {
                OsaDebugBegin(FALSE, cpdLen, cid, cpdBufSize);
                OsaDebugEnd();
                errCode = CME_MEMORY_FULL;
            }

            /*<cpdata>*/
            if (errCode == CME_SUCC &&
                atGetStrValue(pParamList, 2, strCpdata,
                               cpdBufSize, &cpDataStrLen, ATC_CSODCP_2_CPDATA_STR_DEFAULT) != AT_PARA_OK)
            {
                ECOMM_TRACE(UNILOG_ATCMD_EXEC, psCSODCP_cpdate_1, P_WARNING, 0, "AT CMD: CSODCP, invalid input cpdata");
                errCode = CME_INCORRECT_PARAM;
            }

            /*check the data length*/
            if (cpDataStrLen != cpdLen*2)
            {
                ECOMM_TRACE(UNILOG_ATCMD_EXEC, psCSODCP_cpdate_2, P_WARNING, 0, "AT CMD: CSODCP, data length mismatched");
                errCode = CME_INCORRECT_PARAM;
            }

            /*
             * +CSODCP=<cid>,<cpdata_length>,<cpdata>[,<RAI>[,<type_of_user_data>]]
             * <RAI>, opt
            */
            if (errCode == CME_SUCC &&
                atGetNumValue(pParamList, 3, &rai,
                              ATC_CSODCP_3_RAI_VAL_MIN, ATC_CSODCP_3_RAI_VAL_MAX, ATC_CSODCP_3_RAI_VAL_DEFAULT) == AT_PARA_ERR)
            {
                ECOMM_TRACE(UNILOG_ATCMD_EXEC, psCSODCP_RAI_1, P_WARNING, 0, "AT CMD: CSODCP, invalid input RAI");
                errCode = CME_INCORRECT_PARAM;
            }

            /*<type_of_user_data>*/
            if (errCode == CME_SUCC &&
                atGetNumValue(pParamList, 4, &type,
                              ATC_CSODCP_4_TYPE_VAL_MIN, ATC_CSODCP_4_TYPE_VAL_MAX, ATC_CSODCP_4_TYPE_VAL_DEFAULT) == AT_PARA_ERR)
            {
                ECOMM_TRACE(UNILOG_ATCMD_EXEC, psCSODCP_type_1, P_WARNING, 0, "AT CMD: CSODCP, invalid input: <type_of_user_data>");
                errCode = CME_INCORRECT_PARAM;
            }

            if (errCode == CME_SUCC)
            {
                ret = psSendUserData(atHandle, cid, cpDataStrLen, strCpdata, rai, type, TRUE);

                if (ret != CMS_RET_SUCC)
                {
                    errCode = CME_MEMORY_FAILURE;   /*?*/
                }
            }

            /* free "strCpdata" */
            if (strCpdata != PNULL)
            {
                OsaFreeMemory(&strCpdata);
            }

            if (ret != CMS_RET_SUCC)
            {
                OsaDebugBegin(errCode != CME_SUCC, errCode, ret, 0);
                errCode = CME_UNKNOWN;
                OsaDebugEnd();

                ret = atcReply(atHandle, AT_RC_CME_ERROR, errCode, PNULL);
            }

            break;
        }

        default:
        {
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
    }

    return ret;
}

/**
  \fn          CmsRetId psECATTBEARER(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   pParamList
  \param[in]   paramMaxNum
  \param[in]   paramRealNum
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId  psECATTBEARER(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;
    INT32   pdnType = 0, eitf = 0, ipv4alloc = 0, nslpi = 0, ipv4mtu = 0, noipmtu = 0, authPro = 0;
    UINT8   apnStr[CMI_PS_MAX_APN_LEN+1] = {0};
    UINT8   authUserName[CMI_PS_MAX_AUTH_STR_LEN+1] ={0};
    UINT8   authPassword[CMI_PS_MAX_AUTH_STR_LEN+1] ={0};
    UINT16  length = 0;
    AttachedBearCtxPreSetParam attBrParam;
    MtErrorResultCode cmeErr = CME_SUCC;

    memset(&attBrParam, 0, sizeof(AttachedBearCtxPreSetParam));

    switch (operaType)
    {
        case AT_READ_REQ:    /* AT+ECATTBEARER? */
        {
            ret = psGetATTBEAR(atHandle);
            break;
        }

        case AT_TEST_REQ:   /* AT+ECATTBEARER=? */
        {
            /*
             * +ECATTBEARER: (list of supported <PDP_type>s),(list of supported <eitf>s),(list of supported <IPv4AddrAlloc>s),
             *               (list of supported <NSLPI>s),(list of supported <IPv4_MTU_discovery>s),(list of supported <NonIP_MTU_discovery>s)
            */
            ret = atcReply(atHandle, AT_RC_OK, CME_SUCC, "+ECATTBEARER: (1,2,3,5),(0,1),(0),(0,1),(0,1),(0,1),(0,1),(""),("")");
            break;
        }

        case AT_SET_REQ:    /* AT+ECATTBEARER= */
        {
            /*
             * AT+ECATTBEARER=<PDP_type>[,<eitf>[,<apn>[,<IPv4AddrAlloc>[,<NSLPI>[,<IPv4_MTU_discovery>[,<NonIP_MTU_discovery>[,PAP,Auth_User_Name,Auth_Password]]]]]]]
            */
            if (atGetNumValue(pParamList, 0, &pdnType,
                              ATC_ECATTBEARER_0_PDN_VAL_MIN, ATC_ECATTBEARER_0_PDN_VAL_MAX, ATC_ECATTBEARER_0_PDN_VAL_DEFAULT) != AT_PARA_OK)
            {
                cmeErr = CME_INCORRECT_PARAM;
            }
            else
            {
                if (pdnType != CMI_PS_PDN_TYPE_IP_V4 && pdnType != CMI_PS_PDN_TYPE_IP_V6 &&
                    pdnType != CMI_PS_PDN_TYPE_IP_V4V6 && pdnType != CMI_PS_PDN_TYPE_NON_IP)
                {
                    OsaDebugBegin(FALSE, pdnType, 0, 0);
                    OsaDebugEnd();

                    cmeErr = CME_INCORRECT_PARAM;
                }
                else
                {
                    attBrParam.pdnType = (UINT8)pdnType;
                }
            }

            /*eitf*/
            if (cmeErr == CME_SUCC)
            {
                if (pParamList[1].bDefault)
                {
                    attBrParam.eitfPresent = FALSE;
                }
                else if (atGetNumValue(pParamList, 1, &eitf,
                                       ATC_ECATTBEARER_1_EITF_VAL_MIN, ATC_ECATTBEARER_1_EITF_VAL_MAX, ATC_ECATTBEARER_1_EITF_VAL_DEFAULT) == AT_PARA_OK)
                {
                    attBrParam.eitfPresent = TRUE;
                    attBrParam.eitf = (UINT8)eitf;
                }
                else
                {
                    cmeErr = CME_INCORRECT_PARAM;
                }
            }

            /*<apn>*/
            if (cmeErr == CME_SUCC)
            {
                if (pParamList[2].bDefault)
                {
                    attBrParam.apnLength = 0;
                }
                else if (atGetStrValue(pParamList, 2, apnStr,
                                        ATC_ECATTBEARER_2_APN_STR_MAX_LEN, &length, ATC_ECATTBEARER_2_APN_STR_DEFAULT) == AT_PARA_OK)
                {
                    attBrParam.apnLength = (length < CMI_PS_MAX_APN_LEN ? length : CMI_PS_MAX_APN_LEN);
                    strncpy((CHAR *)(attBrParam.apnStr), (CHAR *)apnStr, attBrParam.apnLength);
                }
                else
                {
                    cmeErr = CME_INCORRECT_PARAM;
                }

            }

            /*
             * AT+ECATTBEARER=<PDP_type>[,<eitf>[,<apn>[,<IPv4AddrAlloc>[,<NSLPI>[,<IPv4_MTU_discovery>[,<NonIP_MTU_discovery>]]]]]]
             * <IPv4AddrAlloc>
             */
            if (cmeErr == CME_SUCC)
            {
                if (pParamList[3].bDefault)
                {
                    attBrParam.ipv4AlloTypePresent = FALSE;
                }
                else if (atGetNumValue(pParamList, 3, &ipv4alloc,
                                       ATC_ECATTBEARER_3_IPV4ALLOC_VAL_MIN, ATC_ECATTBEARER_3_IPV4ALLOC_VAL_MAX, ATC_ECATTBEARER_3_IPV4ALLOC_VAL_DEFAULT)
                                       == AT_PARA_OK)
                {
                    attBrParam.ipv4AlloTypePresent = TRUE;
                    attBrParam.ipv4AlloType = (UINT8)ipv4alloc;
                }
                else
                {
                    cmeErr = CME_INCORRECT_PARAM;
                }
            }

            /* <NSLPI> */
            if (cmeErr == CME_SUCC)
            {
                if ((pParamList[4].bDefault))
                {
                    attBrParam.NSLPIPresent = FALSE;
                }
                else if (atGetNumValue(pParamList, 4, &nslpi,
                                       ATC_ECATTBEARER_4_NSLPI_VAL_MIN, ATC_ECATTBEARER_4_NSLPI_VAL_MAX, ATC_ECATTBEARER_4_NSLPI_VAL_DEFAULT)
                                       == AT_PARA_OK)
                {
                    attBrParam.NSLPIPresent = TRUE;
                    attBrParam.NSLPI = (UINT8)nslpi;
                }
                else
                {
                    cmeErr = CME_INCORRECT_PARAM;
                }
            }

            /* <IPv4_MTU_discovery> */
            if (cmeErr == CME_SUCC)
            {
                if ((pParamList[5].bDefault))
                {
                    attBrParam.ipv4MtuDisTypePresent = FALSE;
                }
                else if (atGetNumValue(pParamList, 5, &ipv4mtu,
                                       ATC_ECATTBEARER_5_IPV4MTU_VAL_MIN, ATC_ECATTBEARER_5_IPV4MTU_VAL_MAX, ATC_ECATTBEARER_5_IPV4MTU_VAL_DEFAULT)
                                       == AT_PARA_OK)
                {
                    attBrParam.ipv4MtuDisTypePresent = TRUE;
                    attBrParam.ipv4MtuDisByNas = (BOOL)ipv4mtu;
                }
                else
                {
                    cmeErr = CME_INCORRECT_PARAM;
                }
            }

            /*<NonIP_MTU_discovery>*/
            if (cmeErr == CME_SUCC)
            {
                if ((pParamList[6].bDefault))
                {
                    attBrParam.nonIpMtuDisTypePresent = FALSE;
                }
                else if (atGetNumValue(pParamList, 6, &noipmtu,
                                       ATC_ECATTBEARER_6_NOIPMTU_VAL_MIN, ATC_ECATTBEARER_6_NOIPMTU_VAL_MAX, ATC_ECATTBEARER_6_NOIPMTU_VAL_DEFAULT)
                                       == AT_PARA_OK)
                {
                    attBrParam.nonIpMtuDisTypePresent = TRUE;
                    attBrParam.nonIpMtuDisByNas = (BOOL)noipmtu;
                }
                else
                {
                    cmeErr = CME_INCORRECT_PARAM;
                }
            }


            /*<PAP,Auth_User_Name,Auth_Password>*/
            if (cmeErr == CME_SUCC)
            {
                if ((pParamList[7].bDefault))
                {
                    attBrParam.authProPresent = FALSE;
                }
                else if (atGetNumValue(pParamList, 7, &authPro,
                                       ATC_ECATTBEARER_7_AUTH_PROTOCOL_MIN, ATC_ECATTBEARER_7_AUTH_PROTOCOL_MAX, ATC_ECATTBEARER_7_AUTH_PROTOCOL_DEFAULT)
                                       == AT_PARA_OK)
                {
                    if(authPro == 1 && attBrParam.eitf == 0)
                    {
                        /*if PAP is TRUE, eitf must be TRUE */
                        cmeErr = CME_PDP_PAP_AND_EITF_NOT_MATCHED;
                    }
                    else
                    {
                        attBrParam.authProPresent = TRUE;
                        attBrParam.authProtocol = (BOOL)authPro;
                    }
                }
                else
                {
                    cmeErr = CME_INCORRECT_PARAM;
                }



                if(attBrParam.authProtocol == CMI_SECURITY_PROTOCOL_PAP)
                {
                   /*auth user name*/
                    if (atGetStrValue(pParamList, 8, authUserName,
                                            ATC_ECATTBEARER_8_AUTH_USERNAME_MAX_LEN + 1 , &length, ATC_ECATTBEARER_8_AUTH_USERNAME_DEFAULT) == AT_PARA_OK)
                    {
                        attBrParam.authUserNameLength = (length < CMI_PS_MAX_AUTH_STR_LEN ? length : CMI_PS_MAX_AUTH_STR_LEN);
                        strncpy((CHAR *)(attBrParam.authUserName), (CHAR *)authUserName, attBrParam.authUserNameLength);
                    }

                    else
                    {
                        cmeErr = CME_INCORRECT_PARAM;
                    }

                    /*auth password*/
                    if (atGetStrValue(pParamList, 9, authPassword,
                                            ATC_ECATTBEARER_9_AUTH_PASSWORD_MAX_LEN + 1, &length, ATC_ECATTBEARER_9_AUTH_PASSWORD_DEFAULT) == AT_PARA_OK)
                    {
                        attBrParam.authPasswordLength = (length < CMI_PS_MAX_AUTH_STR_LEN ? length : CMI_PS_MAX_AUTH_STR_LEN);
                        strncpy((CHAR *)(attBrParam.authPassword), (CHAR *)authPassword, attBrParam.authPasswordLength);
                    }

                    else
                    {
                        cmeErr = CME_INCORRECT_PARAM;
                    }

                }
            }



            if (cmeErr == CME_SUCC)
            {
                ret = psSetAttBear(atHandle, &attBrParam);

                if (ret != CMS_RET_SUCC)
                {
                    cmeErr = CME_INCORRECT_PARAM;
                }
            }

            if (ret != CMS_RET_SUCC)
            {
                OsaDebugBegin(cmeErr != CME_SUCC, cmeErr, ret, 0);
                cmeErr = CME_UNKNOWN;
                OsaDebugEnd();

                ret = atcReply(atHandle, AT_RC_CME_ERROR, cmeErr, NULL);
            }

            break;
        }

        case AT_EXEC_REQ:
        default:
        {
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
    }

    return ret;
}

/**
  \fn          CmsRetId psCRTDCP(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   pParamList
  \param[in]   paramMaxNum
  \param[in]   paramRealNum
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId  psCRTDCP(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;
    INT32 reporting;

    switch (operaType)
    {
        case AT_TEST_REQ:    /* AT+CRTDCP=? */
            ret = atcReply(atHandle, AT_RC_OK, 0, (CHAR *)"+CRTDCP: (0-1),(0-10),(1600)");
            break;

        case AT_READ_REQ:     /* AT+CRTDCP? */
            ret = psGetCurRTDCP(atHandle);
            break;


        case AT_SET_REQ:      /* AT+CRTDCP= */
        {
            if(atGetNumValue(pParamList, 0, &reporting, 0, 1, 0) != AT_PARA_ERR)
            {
                ret = psSetRTDCP(atHandle, reporting);
            }

            if(ret == CMS_RET_SUCC)
            {
                //CRTDCP cnf will call atcReply
            }
            else
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
            }
            break;
        }

        default:
        {
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
    }

    return ret;
}

/**
  \fn          CmsRetId psCGAUTH(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   pParamList
  \param[in]   paramMaxNum
  \param[in]   paramRealNum
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId  psCGAUTH(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;
    INT32 cid, authProt;
    UINT8 userId[CMI_PS_MAX_AUTH_STR_LEN+1] = {0};
    UINT8 password[CMI_PS_MAX_AUTH_STR_LEN+1] = {0};
    UINT16 length;
    UINT8 userIdlength = 0;
    UINT8 passwordLength = 0;

    switch (operaType)
    {
        case AT_TEST_REQ:    /* AT+CGAUTH=? */
            ret = atcReply(atHandle, AT_RC_OK, 0, (CHAR *)"+CGAUTH: (0-10),(0,1),(0-20),(0-20)\r\n");
            break;

        case AT_READ_REQ:     /* AT+CGAUTH? */
            ret = psGetCGAUTH(atHandle);
            break;

        case AT_SET_REQ:      /* AT+CGAUTH= */
        {
            if(atGetNumValue(pParamList, 0, &cid, ATC_CGAUTH_0_CID_VAL_MIN, ATC_CGAUTH_0_CID_VAL_MAX, ATC_CGAUTH_0_CID_VAL_DEFAULT) != AT_PARA_ERR)
            {
                if(atGetNumValue(pParamList, 1, &authProt, ATC_CGAUTH_1_AUTHPROT_VAL_MIN, ATC_CGAUTH_1_AUTHPROT_VAL_MAX, ATC_CGAUTH_1_AUTHPROT_VAL_DEFAULT) != AT_PARA_ERR)
                {
                    if(authProt == 1)
                    {
                        if(atGetStrValue(pParamList, 2, userId, ATC_CGAUTH_2_USER_STR_MAX_LEN +1, &length, ATC_CGAUTH_2_USER_STR_DEFAULT) != AT_PARA_ERR)
                        {
                            userIdlength = (length < CMI_PS_MAX_AUTH_STR_LEN ? length : CMI_PS_MAX_AUTH_STR_LEN);
                            if(atGetStrValue(pParamList, 3, password, ATC_CGAUTH_3_PASSWD_STR_MAX_LEN +1, &length, ATC_CGAUTH_3_PASSWD_STR_DEFAULT) != AT_PARA_ERR)
                            {
                                passwordLength = (length < CMI_PS_MAX_AUTH_STR_LEN ? length : CMI_PS_MAX_AUTH_STR_LEN);
                                if(userIdlength == 0 || passwordLength == 0)
                                {
                                    ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
                                    break;
                                }
                                ret = psSetCGAUTH(atHandle,cid,authProt,userId,userIdlength,password,passwordLength);
                            }
                        }
                    }
                    else//delete current PAP setting
                    {
                        ret = psSetCGAUTH(atHandle,cid,authProt,userId,userIdlength,password,passwordLength);
                    }
                }
            }

            if(ret == CMS_RET_SUCC)
            {
                //CGAUTH cnf will call atcReply
            }
            else
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
            }
            break;
        }

        default:
        {
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
    }

    return ret;
}

/**
  \fn          CmsRetId psCIPCA(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   pParamList
  \param[in]   paramMaxNum
  \param[in]   paramRealNum
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId  psCIPCA(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;
    INT32 n, attach;

    switch (operaType)
    {
        case AT_TEST_REQ:    /* AT+CIPCA=? */
#if (defined FEATURE_REF_AT_ENABLE) || (defined FEATURE_BC26_AT_ENABLE)
            ret = atcReply(atHandle, AT_RC_OK, 0, (CHAR *)"+CIPCA: (3),(0,1)\r\n");
#else
            ret = atcReply(atHandle, AT_RC_OK, 0, (CHAR *)"+CIPCA: (3),(0-1)\r\n");
#endif
            break;

        case AT_READ_REQ:     /* AT+CIPCA? */
            ret = psGetCIPCA(atHandle);
            break;

        case AT_SET_REQ:      /* AT+CIPCA= */
        {
            if(atGetNumValue(pParamList, 0, &n, ATC_CIPCA_0_VAL_MIN, ATC_CIPCA_0_VAL_MAX, ATC_CIPCA_0_VAL_DEFAULT) != AT_PARA_ERR)
            {
                if(atGetNumValue(pParamList, 1, &attach, ATC_CIPCA_1_ATT_VAL_MIN, ATC_CIPCA_1_ATT_VAL_MAX, ATC_CIPCA_1_ATT_VAL_DEFAULT) != AT_PARA_ERR)
                {
                    ret = psSetCIPCA(atHandle,n,attach);
                }
            }

            if(ret == CMS_RET_SUCC)
            {
                //CIPCA cnf will call atcReply
            }
            else
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
            }
            break;
        }

        default:
        {
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
    }

    return ret;
}

/**
  \fn          CmsRetId psCGAPNRC(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   pParamList
  \param[in]   paramMaxNum
  \param[in]   paramRealNum
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId  psCGAPNRC(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;
    INT32   cid = 0;

    switch (operaType)
    {
        case AT_TEST_REQ:    /* AT+CGAPNRC=? */
        {
            ret = psGetCGAPNRCCid(atHandle);
            break;
        }

        case AT_SET_REQ:      /* AT+CGAPNRC= */
        {
            /* +CGAPNRC[=<cid>] */
            if (atGetNumValue(pParamList, 0, &cid,
                              ATC_CGAPNRC_0_CID_VAL_MIN, ATC_CGAPNRC_0_CID_VAL_MAX, ATC_CGAPNRC_0_CID_VAL_DEFAULT) == AT_PARA_OK)
            {
                ret = psGetCGAPNRC(atHandle, cid, FALSE);
            }

            if (ret != CMS_RET_SUCC)
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
            }
            break;
        }

        case AT_EXEC_REQ:      /* AT+CGAPNRC */
        {
            ret = psGetCGAPNRC(atHandle, 0, TRUE);
            break;
        }

        default:
        {
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
    }

    return ret;
}

/**
  \fn          psCGEREP psCGAPNRC(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   pParamList
  \param[in]   paramMaxNum
  \param[in]   paramRealNum
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId  psCGEREP(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;
    INT32   mode = 0, bfr = 0;
    CHAR    respStr[ATEC_IND_RESP_128_STR_LEN] = {0};

    /*
     * +CGEREP=[<mode>[,<bfr>]]
     * <mode>: integer type
     *   0 buffer unsolicited result codes in the MT; if MT result code buffer is full, the oldest ones can be discarded.
     *     No codes are forwarded to the TE.
     *   1 discard unsolicited result codes when MT-TE link is reserved (e.g. in on-line data mode); otherwise forward
     *     them directly to the TE
     *   2 buffer unsolicited result codes in the MT when MT-TE link is reserved (e.g. in on-line data mode) and flush
     *     them to the TE when MT-TE link becomes available; otherwise forward them directly to the TE; - NOT SUPPORT
     * <bfr>: integer type
     *   0 MT buffer of unsolicited result codes defined within this command is cleared when <mode> 1 or 2 is entered
     *   1 MT buffer of unsolicited result codes defined within this command is flushed to the TE when <mode> 1 or 2
     *     is entered (OK response shall be given before flushing the codes) - NOT SUPPORT
    */
    switch (operaType)
    {
        case AT_TEST_REQ:    /* AT+CGEREP=? */
        {
            ret = atcReply(atHandle, AT_RC_OK, 0, (CHAR *)"+CGEREP: (0,1),(0)\r\n");
            break;
        }

        case AT_SET_REQ:      /* AT+CGEREP= */
        {
            if (atGetNumValue(pParamList, 0, &mode,
                              ATC_CGEREP_0_VAL_MIN, ATC_CGEREP_0_VAL_MAX, ATC_CGEREP_0_VAL_DEFAULT) == AT_PARA_OK)
            {
                /* check the second parameter */
                if (atGetNumValue(pParamList, 1, &bfr,
                                  ATC_CGEREP_1_VAL_MIN, ATC_CGEREP_1_VAL_MAX, ATC_CGEREP_0_VAL_DEFAULT) != AT_PARA_ERR)
                {
                    /* BFR, only support 0, by now */
                    if (mode == ATC_CGEREP_DISCARD_OLD_CGEV ||
                        mode == ATC_CGEREP_FWD_CGEV)
                    {
                        mwSetAndSaveAtChanConfigItemValue(pAtCmdReq->chanId, MID_WARE_AT_CHAN_CGEREP_MODE_CFG, mode);
                        ret = CMS_RET_SUCC;
                    }
                }
            }

            if (ret == CMS_RET_SUCC)
            {
                ret = atcReply(atHandle, AT_RC_OK, 0, PNULL);
            }
            else
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
            }
            break;
        }

        case AT_READ_REQ:      /* AT+CGEREP? */
        {
            /*+CGEREP: <mode>,<bfr>*/
            snprintf(respStr, ATEC_IND_RESP_128_STR_LEN, "+CGEREP: %d,0",
                     mwGetAtChanConfigItemValue(pAtCmdReq->chanId, MID_WARE_AT_CHAN_CGEREP_MODE_CFG));

            ret = atcReply(atHandle, AT_RC_OK, 0, respStr);

            break;
        }

        default:
        {
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
    }

    return ret;
}


/**
  \fn          CmsRetId psECSENDDATA(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   pParamList
  \param[in]   paramMaxNum
  \param[in]   paramRealNum
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId  psECSENDDATA(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;
    INT32   cid = 0, dataLen = 0, dataBufSize = 0, rai = 0, type = 0;
    UINT16  dataStrLen = 0;
    UINT8   *pStrdata = PNULL;
    MtErrorResultCode   errCode = CME_SUCC;

    switch (operaType)
    {
        case AT_TEST_REQ:   /* AT+ECSENDDATA=? */
            /*
             * +ECSENDDATA: (range of supported <cid>s),(maximum number of octets of user data indicated by <data_length>),
             *              (list of supported <RAI>s),(list of supported <type_of_user_data>s)
            */
            ret = atcReply(atHandle, AT_RC_OK, CME_SUCC, "+ECSENDDATA: (0-10),(950),(0-2),(0,1)");
            break;

        case AT_SET_REQ:      /* AT+ECSENDDATA= */
        {
            /* +ECSENDDATA=<cid>,<data_length>,<data>[,<RAI>[,<type_of_user_data>]] */
            if (atGetNumValue(pParamList, 0, &cid,
                              ATC_ECSENDDATA_0_CID_VAL_MIN, ATC_ECSENDDATA_0_CID_VAL_MAX, ATC_ECSENDDATA_0_CID_VAL_DEFAULT) != AT_PARA_OK)
            {
                ECOMM_TRACE(UNILOG_ATCMD_EXEC, psECSENDDATA_cid_1, P_WARNING, 0, "AT CMD: ECSENDDATA, invalid input CID");
                errCode = CME_INCORRECT_PARAM;
            }

            /*<cpdata_length>*/
            if (errCode == CME_SUCC &&
                atGetNumValue(pParamList, 1, &dataLen,
                              ATC_ECSENDDATA_1_DATALEN_VAL_MIN, ATC_ECSENDDATA_1_DATALEN_VAL_MAX, ATC_ECSENDDATA_1_DATALEN_VAL_DEFAULT) != AT_PARA_OK)
            {
                ECOMM_TRACE(UNILOG_ATCMD_EXEC, psECSENDDATA_length_1, P_WARNING, 0, "AT CMD: ECSENDDATA, invalid input data_length");
                errCode = CME_INCORRECT_PARAM;
            }

            /*
             * Calc string data buffer size, and alloc memory
             * example: data_length = 2, data = "34A8", so here, data string length = 4;
            */
            dataBufSize = (dataLen*2 + 1 + 3)&0xFFFFFFFC;     /*+1, for '\0', and +3 is for 4 bytes aligned*/
            pStrdata = (UINT8 *)OsaAllocMemory(dataBufSize);

            if (pStrdata == PNULL)
            {
                OsaDebugBegin(FALSE, dataLen, cid, dataBufSize);
                OsaDebugEnd();
                errCode = CME_MEMORY_FULL;
            }

            /*<data>*/
            if (errCode == CME_SUCC &&
                atGetStrValue(pParamList, 2, pStrdata,
                               dataBufSize, &dataStrLen, ATC_ECSENDDATA_2_DATA_STR_DEFAULT) != AT_PARA_OK)
            {
                ECOMM_TRACE(UNILOG_ATCMD_EXEC, psECSENDDATA_date_1, P_WARNING, 0, "AT CMD: ECSENDDATA, invalid input data");
                errCode = CME_INCORRECT_PARAM;
            }

            /*check the data length*/
            if (dataStrLen != dataLen*2)
            {
                ECOMM_TRACE(UNILOG_ATCMD_EXEC, psECSENDDATA_date_2, P_WARNING, 0, "AT CMD: ECSENDDATA, data length mismatched");
                errCode = CME_INCORRECT_PARAM;
            }

            /*
             * +CSODCP=<cid>,<cpdata_length>,<cpdata>[,<RAI>[,<type_of_user_data>]]
             * <RAI>, opt
            */
            if (errCode == CME_SUCC &&
                atGetNumValue(pParamList, 3, &rai,
                              ATC_ECSENDDATA_3_RAI_VAL_MIN, ATC_ECSENDDATA_3_RAI_VAL_MAX, ATC_ECSENDDATA_3_RAI_VAL_DEFAULT) == AT_PARA_ERR)
            {
                ECOMM_TRACE(UNILOG_ATCMD_EXEC, psECSENDDATA_RAI_1, P_WARNING, 0, "AT CMD: ECSENDDATA, invalid input RAI");
                errCode = CME_INCORRECT_PARAM;
            }

            /*<type_of_user_data>*/
            if (errCode == CME_SUCC &&
                atGetNumValue(pParamList, 4, &type,
                              ATC_ECSENDDATA_4_TYPE_VAL_MIN, ATC_ECSENDDATA_4_TYPE_VAL_MAX, ATC_ECSENDDATA_4_TYPE_VAL_DEFAULT) == AT_PARA_ERR)
            {
                ECOMM_TRACE(UNILOG_ATCMD_EXEC, psECSENDDATA_type_1, P_WARNING, 0, "AT CMD: ECSENDDATA, invalid input: <type_of_user_data>");
                errCode = CME_INCORRECT_PARAM;
            }

            if (errCode == CME_SUCC)
            {
                ret = psSendUserData(atHandle, cid, dataStrLen, pStrdata, rai, type, FALSE);

                if (ret != CMS_RET_SUCC)
                {
                    errCode = CME_MEMORY_FAILURE;
                }
            }

            /* free "strCpdata" */
            if (pStrdata != PNULL)
            {
                OsaFreeMemory(&pStrdata);
            }

            if (ret != CMS_RET_SUCC)
            {
                OsaDebugBegin(errCode != CME_SUCC, errCode, ret, 0);
                errCode = CME_UNKNOWN;
                OsaDebugEnd();

                ret = atcReply(atHandle, AT_RC_CME_ERROR, errCode, PNULL);
            }

            break;
        }

        default:
            ret = atcReply(atHandle, AT_RC_ERROR, CME_OPERATION_NOT_ALLOW, PNULL);
            break;
    }

    return ret;
}

/**
  \fn          CmsRetId psECCIOTPLANE(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   pParamList
  \param[in]   paramMaxNum
  \param[in]   paramRealNum
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId  psECCIOTPLANE(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;
    INT32 plane;

    switch (operaType)
    {
        case AT_SET_REQ:      /* AT+ECCIOTPLANE= */
        {
            if(atGetNumValue(pParamList, 0, &plane, ATC_ECCIOTPLANE_0_PLANE_VAL_MIN, ATC_ECCIOTPLANE_0_PLANE_VAL_MAX, ATC_ECCIOTPLANE_0_PLANE_VAL_DEFAULT) != AT_PARA_ERR)
            {
                ret = psSetECCIOTPLANE(atHandle,plane);
            }

            if(ret == CMS_RET_SUCC)
            {
                //ECCIOTPLANE cnf will call atcReply
            }
            else
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
            }
            break;
        }

        default:
        {
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
    }

    return ret;
}


/**
  \fn          CmsRetId psECNBIOTRAI(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   pParamList
  \param[in]   paramMaxNum
  \param[in]   paramRealNum
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId  psECNBIOTRAI(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;
    INT32   rai = 0;
    UINT16  cpDataStrLen = 2;
    UINT8   *strCpdata = "00";

    switch (operaType)
    {
        case AT_TEST_REQ:    /* AT+ECNBIOTRAI=? */
        {
            ret = atcReply(atHandle, AT_RC_OK, 0, (CHAR *)"+ECNBIOTRAI: (0-1)\r\n");
            break;
        }

        case AT_SET_REQ:      /* AT+ECNBIOTRAI= */
        {
            if(atGetNumValue(pParamList, 0, &rai, ATC_ECNBIOTRAI_0_RAI_VAL_MIN, ATC_ECNBIOTRAI_0_RAI_VAL_MAX, ATC_ECNBIOTRAI_0_RAI_VAL_DEFAULT) != AT_PARA_ERR)
            {
                if (psDialGetPsConnStatus() == TRUE)
                {
                    ret = psSendUserData(atHandle, 0, cpDataStrLen, strCpdata, rai, 0, TRUE);
                }
                else
                {
                    ret = atcReply(atHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
                }
            }

            if(ret == CMS_RET_SUCC)
            {
                //ECNBIOTRAI cnf will call atcReply
            }
            else
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
            }

            break;
        }

        default:
        {
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
    }

    return ret;
}


/**
  \fn          CmsRetId psCGPADDR(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   pParamList
  \param[in]   paramMaxNum
  \param[in]   paramRealNum
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId  psCGPADDR(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    INT32   cid = 0;
    UINT32  atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32     operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP    pParamList = pAtCmdReq->pParamList;

    switch (operaType)
    {
        case AT_TEST_REQ:    /* AT+CGPADDR=? */
        {
            ret = psGetPDPAddrCid(atHandle);
            break;
        }

        case AT_SET_REQ:      /* AT+CGPADDR=<cid> */
        {
            //cgpaddrActCmd = FALSE;
            if (atGetNumValue(pParamList, 0, &cid,
                              ATC_CGPADDR_0_CID_VAL_MIN, ATC_CGPADDR_0_CID_VAL_MAX, ATC_CGPADDR_0_CID_VAL_DEFAULT) == AT_PARA_OK)
            {
#ifndef FEATURE_BC260Y_AT_ENABLE     
#ifndef FEATURE_SLM130F_BC28F_ENABLE
                if(cid == 1)
               {
                    cid = 0;
                }
#endif
#endif                
                ret = psGetPDPAddr(atHandle, cid, FALSE);
            }

            if (ret != CMS_RET_SUCC)
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
            }
            break;
        }
#ifdef FEATURE_BC26_AT_ENABLE
        case AT_READ_REQ:            /* AT+CGPADDR?  */
#endif
        case AT_EXEC_REQ:        /* AT+CGPADDR */
        {
            //cgpaddrActCmd = TRUE;
            ret = psGetPDPAddr(atHandle, 0, TRUE);
            break;
        }

        default:
        {
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
    }

    return ret;
}


/**
  \fn          CmsRetId psCNMPSD(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   pParamList
  \param[in]   paramMaxNum
  \param[in]   paramRealNum
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId  psCNMPSD(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;

    switch (operaType)
    {
        case AT_TEST_REQ:         /* AT+CNMPSD=? */
        {
            ret = atcReply(atHandle, AT_RC_OK, 0, NULL);
            break;
        }

        case AT_EXEC_REQ:         /* AT+CNMPSD */
        {
            ret = psSendNoMorePsDataReq(atHandle);
            break;
        }

        default:         /* AT+CNMPSD?, AT+CNMPSD= */
        {
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
    }

    return ret;
}


/**
  \fn          CmsRetId psCEER(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   *pAtCmdReq
  \returns     CmsRetId
*/
CmsRetId  psCEER(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;

    switch (operaType)
    {
        case AT_TEST_REQ:         /* AT+CEER=? */
        {
            ret = atcReply(atHandle, AT_RC_OK, 0, NULL);
            break;
        }

        case AT_EXEC_REQ:         /* AT+CEER */
        {
            ret = psGetCEER(atHandle);
            break;
        }

        default:         /* AT+CEER? AT+CEER= */
        {
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
    }

    return ret;
}

/**
  \fn          CmsRetId psECESMEMM(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   pParamList
  \param[in]   paramMaxNum
  \param[in]   paramRealNum
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId psECESMEMM(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId        ret = CMS_FAIL;
    UINT32          atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32          operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;
    INT32           rptMode = 0;

    switch (operaType)
    {
        case AT_TEST_REQ:              /* AT+ECESMEMM=? */
        {
            ret = atcReply(atHandle, AT_RC_OK, 0, "+ECESMEMM: (0,1)");
            break;
        }

        case AT_READ_REQ:              /* AT+ECESMEMM? */
        {
            ret = psGetECESMEMM(atHandle);
            break;
        }

        case AT_SET_REQ:              /* AT+ECESMEMM= */
        {
            /*AT+ECESMEMM=[<n>]*/
            if (pParamList[0].bDefault == FALSE &&
                atGetNumValue(pParamList, 0, &rptMode,
                              ATC_ECESMEMM_0_STATE_VAL_MIN, ATC_ECESMEMM_0_STATE_VAL_MAX, ATC_ECESMEMM_0_STATE_VAL_DEFAULT) != AT_PARA_ERR)
            {
                if (rptMode <= ATC_ECESMEMM_ENABLE)
                {
                    mwSetAndSaveAtChanConfigItemValue(pAtCmdReq->chanId, MID_WARE_AT_CHAN_ECESMEMM_RPT_CFG, rptMode);

                    ret = atcReply(atHandle, AT_RC_OK, 0, NULL);
                }
                else
                {
                    ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
                }
            }
            else
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
            }

            break;
        }

        case AT_EXEC_REQ:              /* AT+ECESMEMM */
        default:
        {
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
    }

    return ret;
}



