/******************************************************************************

*(C) Copyright 2018 EIGENCOMM International Ltd.

* All Rights Reserved

******************************************************************************
*  Filename: atec_sms.c
*
*  Description: Process SMS related AT commands
*
*  History:
*
*  Notes:
*
******************************************************************************/
#include <stdio.h>
#include "cmsis_os2.h"
#include "at_util.h"
#include "cmisms.h"
#include "atec_sms.h"
#include "atec_sms_cnf_ind.h"
#include "ps_sms_if.h"
#include "mw_config.h"

/******************************************************************************
 ******************************************************************************
 * GLOBAL VARIABLES
 ******************************************************************************
******************************************************************************/
#define __DEFINE_GLOBAL_VARIABLES__ //just for easy to find this position in SS


/******************************************************************************
 ******************************************************************************
 * INERNAL/STATIC FUNCTION
 ******************************************************************************
******************************************************************************/
#define __DEFINE_STATIC_FUNCTION__ //just for easy to find this position in SS


/****************************************************************************************
*
*  FUNCTION:  smsNewMsgAck
*
*  PARAMETERS: UINT32 reqHandle, UINT32 reply
*
*  DESCRIPTION: Interface to do new message acknowledgement, implementation of
*               AT+CNMA (txt mode) or *CNMA=<n> (PDU mode)
*
*  RETURNS: CmsRetId
****************************************************************************************/
CmsRetId smsNewMsgAck(UINT32 reqHandle, UINT32 reply)
{
    CmiSmsNewMsgRsp newMsgRsp;
    CmsRetId ret = CMS_FAIL;

    memset(&newMsgRsp, 0, sizeof(CmiSmsNewMsgRsp));

    if (reply == 0 )
    {
        newMsgRsp.bRPAck = TRUE;
    }
    else if ( reply == 1 )
    {
        newMsgRsp.bRPAck = FALSE;
    }

    newMsgRsp.smsId = 0;
    CacCmiRequest((UINT16)reqHandle, CAC_SMS, CMI_SMS_NEW_MSG_RSP, sizeof(CmiSmsNewMsgRsp), (UINT8 *)&newMsgRsp);

    ret = atcReply(reqHandle, AT_RC_OK, 0, NULL);

    return ret;
}

/****************************************************************************************
*
*  FUNCTION:  smsCMGSCnf
*
*  PARAMETERS: UINT16 reqHandle, UINT16 rc, void *paras
*
*  DESCRIPTION: Process CMI cnf msg of AT+CMGS
*
*  RETURNS: CmsRetId
****************************************************************************************/
CmsRetId smsCMGSCnf(UINT16 reqHandle, UINT16 rc, void *paras)
{
    CmsRetId            ret = CMS_FAIL;
    CHAR                RspBuf[16];
    CmiSmsSendMsgCnf    *sendSmsConf = (CmiSmsSendMsgCnf *)paras;

    memset(RspBuf, 0, sizeof(RspBuf));

    if (rc == CMS_SMS_SUCC)
    {
        sprintf((char*)RspBuf, "+CMGS: %d", sendSmsConf->msgReference);
        ret = atcReply(reqHandle, AT_RC_OK, 0, (char*)RspBuf);
    }
    else
    {
        UINT16  Error;

        Error = errorCauseofSendSms(rc, sendSmsConf->rpCause, sendSmsConf->tpCause);
        ret = atcReply(reqHandle, AT_RC_CMS_ERROR, Error, NULL);
    }

    return ret;
}

/****************************************************************************************
*
*  FUNCTION:  smsCSCAGetCnf
*
*  PARAMETERS: UINT16 reqHandle, UINT16 rc, void *paras
*
*  DESCRIPTION: Process CMI cnf msg of AT+CSCA?
*
*  RETURNS: CmsRetId
****************************************************************************************/
CmsRetId smsCSCAGetCnf(UINT16 reqHandle, UINT16 rc, void *paras)
{
    CmsRetId                    ret = CMS_FAIL;
    CHAR                        AtRspBuf[64], tempBuf[48];
    CmiSmsGetScAddressConfirm   *getSmsCenterAddrCnf = (CmiSmsGetScAddressConfirm*)paras;

    memset(AtRspBuf, 0, sizeof(AtRspBuf));
    memset(tempBuf, 0, sizeof(tempBuf));

    if (rc == CMS_SMS_SUCC)
    {
        const char *plus = NULL;

        if (getSmsCenterAddrCnf->smscAddress.addressType.typeOfNumber == CMI_SMS_TYPE_OF_NUM_INTERNATIONAL)
        {
            plus = "+";
        }
        else
        {
            plus = "";
        }

        memcpy(tempBuf, getSmsCenterAddrCnf->smscAddress.addressDigits, getSmsCenterAddrCnf->smscAddress.addressLength);
        tempBuf[getSmsCenterAddrCnf->smscAddress.addressLength] = '\0';

        sprintf((char*)AtRspBuf, "+CSCA: \"%s%s\",%d", plus, tempBuf,
                ((0x80 | ((getSmsCenterAddrCnf->smscAddress.addressType.typeOfNumber) << 4)) | (getSmsCenterAddrCnf->smscAddress.addressType.numberPlanId)));

        ret = atcReply(reqHandle, AT_RC_OK, 0, (char*)AtRspBuf);
    }
    else
    {
        ret = atcReply(reqHandle, AT_RC_CMS_ERROR, rc, NULL);
    }

    return ret;
}

/****************************************************************************************
*
*  FUNCTION:  smsCSCASetCnf
*
*  PARAMETERS: UINT16 reqHandle, UINT16 rc, void *paras
*
*  DESCRIPTION: Process CMI cnf msg of AT+CSCA
*
*  RETURNS: CmsRetId
****************************************************************************************/
CmsRetId smsCSCASetCnf(UINT16 reqHandle, UINT16 rc, void *paras)
{
    CmsRetId    ret = CMS_FAIL;

    if (rc == CMS_SMS_SUCC)
    {
        ret = atcReply(reqHandle, AT_RC_OK, 0, NULL);
    }
    else
    {
        ret = atcReply(reqHandle, AT_RC_CMS_ERROR, rc, NULL);
    }

    return ret;
}

/******************************************************************************
 * atSmsCSMSSetCnf
 * Description: Process CMI cnf msg of AT+CSMS
 * input: UINT16 reqHandle;   //req handler
          UINT16 rc;  //
 *        void *paras;
 * output: void
 * Comment:
******************************************************************************/
CmsRetId smsCSMSSetCnf(UINT16 reqHandle, UINT16 rc, void *paras)
{
    CmsRetId ret = CMS_FAIL;

    if (rc == CMS_SMS_SUCC)
    {
        ret = atcReply(reqHandle, AT_RC_OK, 0, NULL);
    }
    else
    {
        ret = atcReply(reqHandle, AT_RC_CMS_ERROR, rc, NULL);
    }

    return ret;
}

/****************************************************************************************
*
*  FUNCTION:  smsCSMSCurrentGetCnf
*
*  PARAMETERS: UINT16 reqHandle, UINT16 rc, void *paras
*
*  DESCRIPTION: Process CMI cnf msg of AT+CSMS?
*
*  RETURNS: CmsRetId
****************************************************************************************/
CmsRetId smsCSMSCurrentGetCnf(UINT16 reqHandle, UINT16 rc, void *paras)
{
    CmsRetId                        ret = CMS_FAIL;
    CHAR                            AtRspBuf[64];
    CmiSmsGetCurrentSmsServiceCnf   *getCurrentSmsServiceCnf = (CmiSmsGetCurrentSmsServiceCnf*)paras;

    memset(AtRspBuf, 0, sizeof(AtRspBuf));

    if (rc == CMS_SMS_SUCC)
    {
        sprintf((char*)AtRspBuf, "+CSMS: %d,%d,%d,%d", getCurrentSmsServiceCnf->smsMsgService,
                getCurrentSmsServiceCnf->typeOfMessage.mtTypeSupported,
                getCurrentSmsServiceCnf->typeOfMessage.moTypeSupported,
                getCurrentSmsServiceCnf->typeOfMessage.bmTypeSupported);

        ret = atcReply(reqHandle, AT_RC_OK, 0, (char*)AtRspBuf);
    }
    else
    {
        ret = atcReply(reqHandle, AT_RC_CMS_ERROR, rc, NULL);
    }

    return ret;
}

/****************************************************************************************
*
*  FUNCTION:  smsCSMSSupportedGetCnf
*
*  PARAMETERS: UINT16 reqHandle, UINT16 rc, void *paras
*
*  DESCRIPTION: Process CMI cnf msg of AT+CSMS=?
*
*  RETURNS: CmsRetId
****************************************************************************************/
CmsRetId smsCSMSSupportedGetCnf(UINT16 reqHandle, UINT16 rc, void *paras)
{
    CmsRetId    ret = CMS_FAIL;
    CHAR        AtRspBuf[100], tempBuf[30];
    UINT8       i;

    CmiSmsGetSupportedSmsServiceCnf *getSupportedSmsServiceCnf = (CmiSmsGetSupportedSmsServiceCnf*)paras;

    memset(AtRspBuf, 0, sizeof(AtRspBuf));

    if (rc == CMS_SMS_SUCC)
    {
    
    #ifdef FEATURE_SLM130F_BC28F_ENABLE 
        sprintf((char*)AtRspBuf, "+CSMS: (%d,%d", getSupportedSmsServiceCnf->serviceList[0],1);
	#else
		sprintf((char*)AtRspBuf, "+CSMS: (%d", getSupportedSmsServiceCnf->serviceList[0]);
	#endif
		
        for (i = 1; i < getSupportedSmsServiceCnf->length; i++ )
        {
            sprintf((CHAR *)tempBuf, ",%d", getSupportedSmsServiceCnf->serviceList[i]);
            strcat((CHAR *)AtRspBuf, (CHAR *)tempBuf);
        }

        strcat((CHAR *)AtRspBuf, (CHAR *)")");
        ret = atcReply(reqHandle, AT_RC_OK, 0, (char*)AtRspBuf);
    }
    else
    {
        ret = atcReply(reqHandle, AT_RC_CMS_ERROR, rc, NULL);
    }

    return ret;
}

/****************************************************************************************
*
*  FUNCTION:  smsCMMSSetCnf
*
*  PARAMETERS: UINT16 reqHandle, UINT16 rc, void *paras
*
*  DESCRIPTION: Process CMI cnf msg of AT+CMMS=<mode>
*
*  RETURNS: CmsRetId
****************************************************************************************/
CmsRetId smsCMMSSetCnf(UINT16 reqHandle, UINT16 rc, void *paras)
{
    CmsRetId ret = CMS_FAIL;

    if (rc == CMS_SMS_SUCC)
    {
        ret = atcReply(reqHandle, AT_RC_OK, 0, NULL);
    }
    else
    {
        ret = atcReply(reqHandle, AT_RC_CMS_ERROR, rc, NULL);
    }

    return ret;
}

/****************************************************************************************
*
*  FUNCTION:  smsCMMSGetCnf
*
*  PARAMETERS: UINT16 reqHandle, UINT16 rc, void *paras
*
*  DESCRIPTION: Process CMI cnf msg of AT+CMMS?
*
*  RETURNS: CmsRetId
****************************************************************************************/
CmsRetId smsCMMSGetCnf(UINT16 reqHandle, UINT16 rc, void *paras)
{
    CmsRetId                        ret = CMS_FAIL;
    CHAR                            AtRspBuf[64];
    CmiSmsGetMoreMessageModeCnf     *getSmsMoreMsgModeCnf = (CmiSmsGetMoreMessageModeCnf*)paras;

    memset(AtRspBuf, 0, sizeof(AtRspBuf));

    if (rc == CMS_SMS_SUCC)
    {
        sprintf((char*)AtRspBuf, "+CMMS: %d", getSmsMoreMsgModeCnf->smsMoreMsgMode);
        ret = atcReply(reqHandle, AT_RC_OK, 0, (char*)AtRspBuf);
    }
    else
    {
        ret = atcReply(reqHandle, AT_RC_CMS_ERROR, rc, NULL);
    }
    return ret;
}

/****************************************************************************************
*
*  FUNCTION:  SmsDeliverPduToText
*
*  PARAMETERS: CHAR *pRspStr, UINT16 rspBufSize, CmiSmsPdu *pPdu
*
*  DESCRIPTION: SMS-SUBMIT PDU convert to Text mode.
*
*  RETURNS: BOOL
****************************************************************************************/
static BOOL SmsDeliverPduToText(CHAR *pRspStr, UINT16 rspBufSize, CmiSmsPdu *pPdu)
{
    UINT8                   offset = 0;
    AtecMtDeliverSmsInfo    *pDeliverInfo = PNULL;
    CHAR                    tmpStr[ATEC_IND_RESP_256_STR_LEN] = {0};
    UINT32                  rspLen = strlen(pRspStr);
    BOOL                    hdrPresent = FALSE;

    OsaDebugBegin((pRspStr != PNULL && rspLen < rspBufSize && pPdu != PNULL), pRspStr, rspBufSize, pPdu);
    return FALSE;
    OsaDebugEnd();

    pDeliverInfo = (AtecMtDeliverSmsInfo *)OsaAllocZeroMemory(sizeof(AtecMtDeliverSmsInfo));

    OsaDebugBegin(pDeliverInfo != PNULL, sizeof(AtecMtDeliverSmsInfo), 0, 0);
    return FALSE;
    OsaDebugEnd();

    pDeliverInfo->firstOctet = pPdu->pduData[offset];

    /* TS-23.040 9.2.3.2 The TP-More-Messages-to-Send is a 1-bit field, located within bit no 2 of the first octet of SMS-DELIVER and SMS-STATUS-REPORT */
    if (!(pPdu->pduData[offset] & 0x04))
    {
        pDeliverInfo->firstOctet |= 0x01;
    }

    /* TS-23.040 9.2.3.4 The TP-Status-Report-Indication is a 1-bit field, located within bit no. 5 of the first octet of SMS-DELIVER */
    if (pPdu->pduData[offset]  & 0x20)
    {
        pDeliverInfo->firstOctet |= 0x02;
    }

    /* TS-23.040 9.2.3.23 The TP-User-Data-Header-Indicator is a 1 bit field within bit 6 of the first octet */
    if (pPdu->pduData[offset]  & 0x40)
    {
        pDeliverInfo->firstOctet |= 0x04;
        hdrPresent = TRUE;
    }

    /* TS-23.040 9.2.3.17 The TP-Reply-Path is a 1-bit field, located within bit no 7 of the first octet of both SMS-DELIVER and SMS-SUBMIT */
    if (pPdu->pduData[offset]  & 0x80)
    {
        pDeliverInfo->firstOctet |= 0x08;
    }

    /* TS-23.040 9.2.3.7 TP-Originating-Address */
    offset++;
    smsPduDecodeAddress(pPdu->pduData, &offset, pDeliverInfo->srcAddr, PSIL_MSG_MAX_ADDR_LEN+1);

    OsaDebugBegin(offset < pPdu->pduLength, offset, pPdu->pduLength, 0);
        OsaFreeMemory(&pDeliverInfo);
        return FALSE;
    OsaDebugEnd();

    /* Get protocol ID */
    pDeliverInfo->protocolId = pPdu->pduData[offset];
    offset++;

    OsaDebugBegin(offset < pPdu->pduLength, offset, pPdu->pduLength, pDeliverInfo->protocolId);
        OsaFreeMemory(&pDeliverInfo);
        return FALSE;
    OsaDebugEnd();

    /* Get DCS TS-23.040 9.2.3.10 TP-DCS(Data-Coding-Scheme) */
    smsPduDecodeDcs(pPdu->pduData, &offset, &pDeliverInfo->dcsInfo);

    OsaDebugBegin(offset < pPdu->pduLength, offset, pPdu->pduLength, 2);
        OsaFreeMemory(&pDeliverInfo);
        return FALSE;
    OsaDebugEnd();

    /* Get timestamp TS-23.040 9.2.3.11 TP-SCTS(Service-Centr-Time-Stamp) */
    smsPduDecodeTimeStamp(pPdu->pduData, &offset, &pDeliverInfo->timeStamp);

    OsaDebugBegin(offset < pPdu->pduLength, offset, pPdu->pduLength, 2);
        OsaFreeMemory(&pDeliverInfo);
        return FALSE;
    OsaDebugEnd();

    /* PRINT Time info */
    snprintf(tmpStr, ATEC_IND_RESP_256_STR_LEN, "\"%s\",,\"%02d/%02d/%02d,%02d:%02d:%02d %c%d\"\r\n",
             pDeliverInfo->srcAddr, pDeliverInfo->timeStamp.year,
             pDeliverInfo->timeStamp.month, pDeliverInfo->timeStamp.day,
             pDeliverInfo->timeStamp.hour, pDeliverInfo->timeStamp.minute, pDeliverInfo->timeStamp.second,
             pDeliverInfo->timeStamp.tzSign, pDeliverInfo->timeStamp.tz);

    strncat(pRspStr, tmpStr, rspBufSize - rspLen - 1);

    /*
     * decode PDU data
    */
    smsPduDecodeUserData(pPdu->pduData + offset,
                         (pPdu->pduLength - offset - 1),
                         (PsilMsgCodingType)pDeliverInfo->dcsInfo.alphabet,
                         hdrPresent,
                         pDeliverInfo->smsBuffer,
                         (UINT8 *)&(pDeliverInfo->smsLength),
                         0xFF);

    if (pDeliverInfo->smsLength > 0)
    {
        rspLen = strlen(pRspStr);

        if (rspBufSize > rspLen + 1) // 1 for '\0'
        {
            strncat(pRspStr, (CHAR *)pDeliverInfo->smsBuffer, (rspBufSize - rspLen - 1));
        }
        else
        {
            OsaDebugBegin(FALSE, rspBufSize, rspLen, 0);
            OsaDebugEnd();
        }

        OsaFreeMemory(&pDeliverInfo);
        return TRUE;
    }

    OsaDebugBegin(FALSE, pDeliverInfo->smsLength, strlen(pRspStr), rspBufSize);
    OsaDebugEnd();

    OsaFreeMemory(&pDeliverInfo);
    return FALSE;
}

/****************************************************************************************
*
*  FUNCTION:  smsNewSMSInd
*
*  PARAMETERS: void *paras
*
*  DESCRIPTION: Process new message indication
*
*  RETURNS: BOOL
****************************************************************************************/
CmsRetId smsNewSMSInd(void *paras)
{
    CmsRetId ret = CMS_FAIL;
    CmiSmsNewMsgInd *pCmiMsgInd = (CmiSmsNewMsgInd*)paras;

    UINT16 atRspBufMaxlen = pCmiMsgInd->pdu.pduLength * 2 + 30 + PSIL_MSG_MAX_ADDR_LEN * 2 + CMS_NULL_CHAR_LEN;
    CHAR *pAtRspBuf = PNULL, *pPduBuf = PNULL;
    CHAR    smscBuf[PSIL_MSG_MAX_ADDR_LEN * 2 + CMS_NULL_CHAR_LEN];
    UINT16  smscLen = 0;
    PsilSmsFormatMode messageFormat = PSIL_SMS_FORMAT_PDU_MODE;

    /*
     * check the MSG input
    */
    OsaDebugBegin(pCmiMsgInd->pdu.pduLength > 0 && pCmiMsgInd->pdu.pduLength <= CMI_SMS_MAX_PDU_SIZE,
                  pCmiMsgInd->pdu.pduLength, CMI_SMS_MAX_PDU_SIZE, 0);
    return CMS_FAIL;
    OsaDebugEnd();

    pAtRspBuf = (CHAR *)OsaAllocZeroMemory(atRspBufMaxlen);

    if (pAtRspBuf == PNULL)
    {
        OsaDebugBegin(FALSE, atRspBufMaxlen, pCmiMsgInd->pdu.pduLength, 0);
        OsaDebugEnd();

        return CMS_FAIL;
    }

    pPduBuf = (CHAR *)OsaAllocZeroMemory(pCmiMsgInd->pdu.pduLength * 2 + 10);

    if (pPduBuf == PNULL)
    {
        OsaDebugBegin(FALSE, pCmiMsgInd->pdu.pduLength * 2 + 10, 0, 0);
        OsaDebugEnd();

        OsaFreeMemory(&pAtRspBuf);
        return CMS_FAIL;
    }

    messageFormat = (PsilSmsFormatMode)mwGetAtChanConfigItemValue(CMS_CHAN_DEFAULT, MID_WARE_AT_CHAN_SMS_MODE_CFG);

    /* PDU format */
    if (messageFormat == PSIL_SMS_FORMAT_PDU_MODE)
    {
        memset(smscBuf, 0x00, sizeof(smscBuf));

        /* store the smsc address in smscBuf */
        smsSmscToHexStrPdu(&(pCmiMsgInd->smscAddress), smscBuf, &smscLen);

        /* TPDU, hex -> hexstring */
        if (cmsHexToHexStr(pPduBuf, pCmiMsgInd->pdu.pduLength * 2 + 10, pCmiMsgInd->pdu.pduData, pCmiMsgInd->pdu.pduLength) > 0)
        {
            switch (pCmiMsgInd->smsType)
            {
                case CMI_SMS_TYPE_STATUS_REPORT:
                case CMI_SMS_TYPE_DELIVER_REPORT:
                {
                    /* Status report */
                    snprintf(pAtRspBuf, atRspBufMaxlen, "+CDS: %d\r\n", pCmiMsgInd->pdu.pduLength);

                    /* SMSC address */
                    strcat(pAtRspBuf, smscBuf);

                    /* TPDU */
                    strcat(pAtRspBuf, pPduBuf);

                    /* print to UART by default */
                    ret = atcURC(AT_CHAN_DEFAULT, pAtRspBuf);
                    break;
                }

                case CMI_SMS_TYPE_DELIVER:
                default:
                {
                    /* SCA add TPDU from CP msg composite sms*/
                    snprintf(pAtRspBuf, atRspBufMaxlen, "+CMT:,%d\r\n", pCmiMsgInd->pdu.pduLength);

                    /* SMSC address */
                    strcat(pAtRspBuf, smscBuf);

                    /* TPDU */
                    strcat(pAtRspBuf, pPduBuf);

                    ret = atcURC(AT_CHAN_DEFAULT, pAtRspBuf);
                    break;
                }
            }
        }
    }
    else if (messageFormat == PSIL_SMS_FORMAT_TXT_MODE)    //TXT format
    {
        /* Only MT SMS need to reply */
        if ((pCmiMsgInd->pdu.pduData[0] & ATEC_MT_SMS_TYPE_MASK)  == ATEC_MT_DELIVER_SMS)
        {
            snprintf(pAtRspBuf, atRspBufMaxlen, "+CMT: ");

            if (SmsDeliverPduToText(pAtRspBuf, atRspBufMaxlen, &(pCmiMsgInd->pdu)))
            {
                ret = atcURC(AT_CHAN_DEFAULT, pAtRspBuf);
            }
            else
            {
                OsaDebugBegin(FALSE, pCmiMsgInd->pdu.pduData[0], pCmiMsgInd->pdu.pduData[1], pCmiMsgInd->pdu.pduData[2]);
                OsaDebugEnd();
            }
        }
        else
        {
            OsaDebugBegin(FALSE, pCmiMsgInd->pdu.pduData[0], ATEC_MT_DELIVER_SMS, 0);
            OsaDebugEnd();
        }
    }

    OsaFreeMemory(&pAtRspBuf);
    OsaFreeMemory(&pPduBuf);

    return ret;
}



/******************************************************************************
 ******************************************************************************
 * Staic func table
 ******************************************************************************
******************************************************************************/
#define __DEFINE_STATIC_VARIABLE__ //just for easy to find this position in SS


/****************************************************************************
*smsCmiCnfHdrList
* const table
****************************************************************************/
static const CmiCnfFuncMapList smsCmiCnfHdrList[] =
{
    {CMI_SMS_SEND_MSG_CNF,                  smsCMGSCnf},
    {CMI_SMS_GET_SMSC_ADDR_CNF,             smsCSCAGetCnf},
    {CMI_SMS_SET_SMSC_ADDR_CNF,             smsCSCASetCnf},
    {CMI_SMS_SELECT_MESSAGE_SERVICE_CNF,    smsCSMSSetCnf},
    {CMI_SMS_GET_CURRENT_SMS_SERVICE_CNF,   smsCSMSCurrentGetCnf},
    {CMI_SMS_GET_SUPPORTED_SMS_SERVICE_CNF, smsCSMSSupportedGetCnf},
    {CMI_SMS_SET_MORE_MESSAGE_MODE_CNF,     smsCMMSSetCnf},
    {CMI_SMS_GET_MORE_MESSAGE_MODE_CNF,     smsCMMSGetCnf},
    {CMI_SMS_PRIM_BASE,                     PNULL}  /* this should be the last */
};

/******************************************************************************
 ******************************************************************************
 * EXTERNAL/GLOBAL FUNCTION
 ******************************************************************************
******************************************************************************/
#define __DEFINE_GLOBAL_FUNCTION__ //just for easy to find this position in SS


/******************************************************************************
 * atSmsProcCmiCnf
 * Description: Process CMI cnf msg for SMS sub-module
 * input: CacCmiCnf *pCmiCnf;  //ptr of cmi cnf
 * output: void
 * Comment:
******************************************************************************/
void atSmsProcCmiCnf(CacCmiCnf *pCmiCnf)
{
    UINT8 hdrIndex = 0;
    CmiCnfHandler cmiCnfHdr = PNULL;
    UINT16 primId = 0;

    OsaDebugBegin(pCmiCnf != NULL, 0, 0, 0);
    return;
    OsaDebugEnd();

    primId  = AT_GET_CMI_PRIM_ID(pCmiCnf->header.cnfId);

    while (smsCmiCnfHdrList[hdrIndex].primId != CMI_SMS_PRIM_BASE &&
           smsCmiCnfHdrList[hdrIndex].primId != CMI_SMS_PRIM_END)
    {
        if (smsCmiCnfHdrList[hdrIndex].primId == primId)
        {
            cmiCnfHdr = smsCmiCnfHdrList[hdrIndex].cmiCnfHdr;
            break;
        }
        hdrIndex++;
    }

    if (cmiCnfHdr != PNULL)
    {
        (*cmiCnfHdr)(pCmiCnf->header.srcHandler, pCmiCnf->header.rc, pCmiCnf->body);
    }

    return;
}

/******************************************************************************
 * atSmsProcCmiInd
 * Description: Process CMI Ind msg for SMS sub-module
 * input: CacCmiInd *pCmiInd;  //ptr of cmi Ind
 * output: void
 * Comment:
******************************************************************************/
void atSmsProcCmiInd(CacCmiInd *pCmiInd)
{
    UINT16 primId = 0;

    OsaDebugBegin(pCmiInd != NULL, 0, 0, 0);
    return;
    OsaDebugEnd();

    primId  = AT_GET_CMI_PRIM_ID(pCmiInd->header.indId);

    switch(primId)
    {
        case CMI_SMS_NEW_MSG_IND:
            smsNewSMSInd(pCmiInd->body);
            break;

        default:
            break;
    }

}



