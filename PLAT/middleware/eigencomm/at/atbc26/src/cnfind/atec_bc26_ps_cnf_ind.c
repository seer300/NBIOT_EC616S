/******************************************************************************

*(C) Copyright 2018 EIGENCOMM International Ltd.

* All Rights Reserved

******************************************************************************
*  Filename:
*
*  Description:
*
*  History:
*
*  Notes:
*
******************************************************************************/

#if 1
#include <stdio.h>
#include "cmsis_os2.h"
#include "at_util.h"
#include "atec_bc26_ps_cnf_ind.h"
#include "cmidev.h"
#include "cmimm.h"
#include "cmips.h"
#include "cmisim.h"
#include "cmisms.h"
#include "atec_bc26_ps.h"

#include "mm_debug.h"//add for memory leak debug


#include "at_adc_task.h"
#include "atec_adc_cnf_ind.h"
#include "ec_adc_api.h"

#include "app_user_atcmd.h"
//#include "atec_ref_ps.h"

/******kt change bug for bc260y 2022-10-14********start****/
#ifdef FEATURE_BC260Y_AT_ENABLE
#include "bsp.h"
#endif
/******kt change bug for bc260y 2022-10-14********end****/

/******************************************************************************
 ******************************************************************************
 * GLOBAL VARIABLES
 ******************************************************************************
******************************************************************************/
#define __DEFINE_GLOBAL_VARIABLES__ //just for easy to find this position in SS

#ifdef HEAP_MEM_DEBUG
extern size_t memDebugAllocated;
extern size_t memDebugFree;
extern size_t memDebugMaxFree;
extern size_t memDebugNumAllocs;
extern size_t memDebugNumFrees;
#endif


static const ApplCnfFuncMapList bc26adcCmsCnfHdrList[] =
{
    {APPL_ADC_CNF, CBCCnf},
    {APPL_ADC_PRIM_ID_END, PNULL}   /* this should be the last */
};



/******************************************************************************
 ******************************************************************************
 * INERNAL/STATIC FUNCTION
 ******************************************************************************
******************************************************************************/
#define __DEFINE_STATIC_FUNCTION__ //just for easy to find this position in SS


/******************************************************************************
 * refPsNBANDSetCnf
 * Description: Process CMI cnf msg of AT+NBAND=
 * input: UINT16 primId;  //prim ID
 *        UINT16 reqHandle;   //req handler
          UINT16 rc;  //
 *        void *paras;
 * output: void
 * Comment:
******************************************************************************/
CmsRetId Bc26PsNBANDSetCnf(UINT16 reqHandle, UINT16 rc, void *paras)
{
    CmsRetId ret = CMS_FAIL;

    if(rc == CME_SUCC)
    {
        ret = atcReply(reqHandle, AT_RC_OK, 0, NULL);
    }
    else
    {
        ret = atcReply(reqHandle, AT_RC_CME_ERROR, rc, NULL);
    }
    return ret;
}


/******************************************************************************
 * refPsNBANDGetCnf
 * Description: Process CMI cnf msg of AT+NBAND?
 * input: UINT16 primId;  //prim ID
 *        UINT16 reqHandle;   //req handler
          UINT16 rc;  //
 *        void *paras;
 * output: void
 * Comment:
******************************************************************************/
CmsRetId bc26PsNBANDGetCnf(UINT16 reqHandle, UINT16 rc, void *paras)
{
    CmsRetId ret = CMS_FAIL;
    CHAR    pRspStr[ATEC_IND_RESP_128_STR_LEN] = {0}, tmpStrBuf[16] = {0};
    CmiDevGetCiotBandCnf *pCmiCnf = (CmiDevGetCiotBandCnf *)paras;
    UINT8   tmpIdx = 0;
    UINT16  rspStrLen = 0;
	bool 	band_flag = false;
	
    if (rc == CME_SUCC)
    {
        /*
         * +NBAND: (<band>s)
        */
        snprintf(pRspStr, ATEC_IND_RESP_128_STR_LEN, "+QBAND: ");
        for (tmpIdx = 0; tmpIdx < pCmiCnf->bandNum && tmpIdx < CMI_DEV_SUPPORT_MAX_BAND_NUM; tmpIdx++)
        {
/******kt change bug for bc260y 2023-1-31********start****/
#ifdef FEATURE_BC260Y_AT_ENABLE
			if(strcasecmp("EC616L", (char *)BOARD_TYPE) == 0 && pCmiCnf->orderedBand[tmpIdx] == 3)
	        {				
				if (tmpIdx == 0)
				{
					band_flag == true;
				}
			}
			else
			{
	            if (tmpIdx == 0 || band_flag == true)
	            {
	                snprintf(tmpStrBuf, 16, "%d", pCmiCnf->orderedBand[tmpIdx]);
					band_flag = false;
	            }
	            else
	            {
	                snprintf(tmpStrBuf, 16, ",%d", pCmiCnf->orderedBand[tmpIdx]);
	            }
        	
		        rspStrLen = strlen(pRspStr);
		        OsaCheck(rspStrLen < ATEC_IND_RESP_128_STR_LEN, rspStrLen, ATEC_IND_RESP_128_STR_LEN, 0);
		        strncat(pRspStr, tmpStrBuf, ATEC_IND_RESP_128_STR_LEN-rspStrLen-1);
        	}

#else
			if (tmpIdx == 0)
	        {
	            snprintf(tmpStrBuf, 16, "%d", pCmiCnf->orderedBand[tmpIdx]);
	        }
	        else
	        {
	            snprintf(tmpStrBuf, 16, ",%d", pCmiCnf->orderedBand[tmpIdx]);
	        }
		
	        rspStrLen = strlen(pRspStr);
	        OsaCheck(rspStrLen < ATEC_IND_RESP_128_STR_LEN, rspStrLen, ATEC_IND_RESP_128_STR_LEN, 0);
	        strncat(pRspStr, tmpStrBuf, ATEC_IND_RESP_128_STR_LEN-rspStrLen-1);	
#endif
/******kt change bug for bc260y 2023-1-31********end****/
        	
			
        }

        ret = atcReply(reqHandle, AT_RC_OK, 0, (char*)pRspStr);
    }
    else
    {
        ret = atcReply(reqHandle, AT_RC_CME_ERROR, rc, NULL);
    }

    return ret;
}


/******************************************************************************
 * refPsNBANDGetCapaCnf
 * Description: Process CMI cnf msg of AT+NBAND=?
 * input: UINT16 primId;  //prim ID
 *        UINT16 reqHandle;   //req handler
          UINT16 rc;  //
 *        void *paras;
 * output: void
 * Comment:
******************************************************************************/
CmsRetId bc26PsNBANDGetCapaCnf(UINT16 reqHandle, UINT16 rc, void *paras)
{
    CmsRetId ret = CMS_FAIL;
    CHAR    pRspStr[ATEC_IND_RESP_128_STR_LEN] = {0}, tmpStrBuf[16] = {0};
    CmiDevGetCiotBandCapaCnf *getDevCbandConf = (CmiDevGetCiotBandCapaCnf *)paras;
    UINT8   tmpIdx = 0;
    UINT16  rspStrLen = 0;

    if (rc == CME_SUCC)
    {
        /*
         * +ECBAND: (<modes>),(<band>s)
        */
        
/******kt change bug for bc260y 2023-1-31********start****/
#ifdef FEATURE_BC260Y_AT_ENABLE
        if(strcasecmp("EC616L", (char *)BOARD_TYPE) == 0)
        {		
			snprintf(pRspStr, ATEC_IND_RESP_128_STR_LEN, "+QBAND: (0-2),(5,8)");
			ret = atcReply(reqHandle, AT_RC_OK, 0, (char*)pRspStr);
    		return ret;
		}
#endif
/******kt change bug for bc260y 2023-1-31********end****/	

        snprintf(pRspStr, ATEC_IND_RESP_128_STR_LEN, "+QBAND: (%d-%d)", getDevCbandConf->nwMode,getDevCbandConf->bandNum);

	        for (tmpIdx = 0; tmpIdx < getDevCbandConf->bandNum && tmpIdx < CMI_DEV_SUPPORT_MAX_BAND_NUM; tmpIdx++)
	        {
	            if (tmpIdx == 0)
	            {
	                snprintf(tmpStrBuf, 16, ",(%d", getDevCbandConf->supportBand[tmpIdx]);
	            }
	            else
	            {
	                snprintf(tmpStrBuf, 16, ",%d", getDevCbandConf->supportBand[tmpIdx]);
	            }

	            rspStrLen = strlen(pRspStr);
	            OsaCheck(rspStrLen < ATEC_IND_RESP_128_STR_LEN, rspStrLen, ATEC_IND_RESP_128_STR_LEN, 0);
	            strncat(pRspStr, tmpStrBuf, ATEC_IND_RESP_128_STR_LEN-rspStrLen-1);
	        }

        if (tmpIdx > 0)
        {
            rspStrLen = strlen(pRspStr);
            OsaCheck(rspStrLen < ATEC_IND_RESP_128_STR_LEN, rspStrLen, ATEC_IND_RESP_128_STR_LEN, 0);
            strncat(pRspStr, ")", ATEC_IND_RESP_128_STR_LEN-rspStrLen-1);
        }

        ret = atcReply(reqHandle, AT_RC_OK, 0, (char*)pRspStr);
    }
    else
    {
        ret = atcReply(reqHandle, AT_RC_CME_ERROR, rc, NULL);
    }

    return ret;

}


CmsRetId bc26QENG0GetCnf(UINT16 reqHandle, UINT16 rc, void *paras)
{
  	CmsRetId ret = CMS_FAIL;
    CmiDevGetBasicCellListInfoCnf   *pCmiCnf = (CmiDevGetBasicCellListInfoCnf *)paras;
    CHAR    rspStr[ATEC_IND_RESP_128_STR_LEN] = {0};
    UINT8   idx = 0;

    if (rc != CME_SUCC)
    {
        ret = atcReply(reqHandle, AT_RC_CME_ERROR, rc, NULL);
        return ret;
    }

    /*
     * AT+QENG
     * +QENG: earfcn,pci,rsrp,rsrq,"sc_mcc","sc_mnc","sc_cellid","sc_tac"
     * +QENG: earfcn,pci,rsrp,rsrq[,"nc_mcc","nc_mnc","nc_cellid","nc_tac"]
     * ...
     * OK
    */
    if (pCmiCnf->sCellPresent == FALSE)
    {
        /* maybe ASYN mode, remove debug error print */
        //OsaDebugBegin(FALSE, pCmiCnf->sCellPresent, pCmiCnf->nCellNum, 0);
        //OsaDebugEnd();

        ret = atcReply(reqHandle, AT_RC_OK, CME_SUCC, NULL);
        return ret;
    }

    if (CAC_IS_2_DIGIT_MNC(pCmiCnf->sCellInfo.plmn.mncWithAddInfo))
    {
    /*
        snprintf(rspStr, ATEC_IND_RESP_128_STR_LEN, "+QENG: %d,%d,%d,%d,\"%03x\",\"%02x\",\"%08X\",\"%04X\"",
                 pCmiCnf->sCellInfo.earfcn, pCmiCnf->sCellInfo.phyCellId,
                 pCmiCnf->sCellInfo.rsrp, pCmiCnf->sCellInfo.rsrq,
                 pCmiCnf->sCellInfo.plmn.mcc, CAC_GET_PURE_MNC(pCmiCnf->sCellInfo.plmn.mncWithAddInfo),
                 pCmiCnf->sCellInfo.cellId,
                 pCmiCnf->sCellInfo.tac);
*/
        snprintf(rspStr, ATEC_IND_RESP_128_STR_LEN, "+QENG: %d,%d,,%d,\"%08X\",%d,%d,,,,\"%04X\",",idx,
                 pCmiCnf->sCellInfo.earfcn, pCmiCnf->sCellInfo.phyCellId,pCmiCnf->sCellInfo.cellId,
                 pCmiCnf->sCellInfo.rsrp, pCmiCnf->sCellInfo.rsrq,
                 pCmiCnf->sCellInfo.tac);		
    }
    else
    {	
    /*
        snprintf(rspStr, ATEC_IND_RESP_128_STR_LEN, "+QENG: %d,%d,%d,%d,\"%03x\",\"%03x\",\"%08X\",\"%04X\"",
                 pCmiCnf->sCellInfo.earfcn, pCmiCnf->sCellInfo.phyCellId,
                 pCmiCnf->sCellInfo.rsrp, pCmiCnf->sCellInfo.rsrq,
                 pCmiCnf->sCellInfo.plmn.mcc, CAC_GET_PURE_MNC(pCmiCnf->sCellInfo.plmn.mncWithAddInfo),
                 pCmiCnf->sCellInfo.cellId,
                 pCmiCnf->sCellInfo.tac);
*/
        snprintf(rspStr, ATEC_IND_RESP_128_STR_LEN, "+QENG: %d,%d,,%d,\"%08X\",%d,%d,,,,\"%04X\",",idx,
                 pCmiCnf->sCellInfo.earfcn, pCmiCnf->sCellInfo.phyCellId,pCmiCnf->sCellInfo.cellId,
                 pCmiCnf->sCellInfo.rsrp, pCmiCnf->sCellInfo.rsrq,
                 pCmiCnf->sCellInfo.tac);		
    }

    for (idx = 0; idx < pCmiCnf->nCellNum && idx < CMI_DEV_NCELL_INFO_CELL_NUM; idx++)
    {
        /*As following +ECBCINFONC need to output, here using: AT_RC_CONTINUE*/
        ret = atcReply(reqHandle, AT_RC_CONTINUE, CME_SUCC, rspStr);

        memset(rspStr, 0x00, ATEC_IND_RESP_128_STR_LEN);

        if (pCmiCnf->nCellList[idx].cellInfoValid == TRUE)
        {
            /*+ECBCINFONC: earfcn,pci,rsrp,rsrq[,"nc_mcc","nc_mnc","nc_cellid","nc_tac"]*/
            if (CAC_IS_2_DIGIT_MNC(pCmiCnf->nCellList[idx].plmn.mncWithAddInfo))
            {	/*
                snprintf(rspStr, ATEC_IND_RESP_128_STR_LEN, "+QENG: %d,%d,%d,%d,\"%03x\",\"%02x\",\"%08X\",\"%04X\"",
                         pCmiCnf->nCellList[idx].earfcn, pCmiCnf->nCellList[idx].phyCellId,
                         pCmiCnf->nCellList[idx].rsrp, pCmiCnf->nCellList[idx].rsrq,
                         pCmiCnf->nCellList[idx].plmn.mcc, CAC_GET_PURE_MNC(pCmiCnf->nCellList[idx].plmn.mncWithAddInfo),
                         pCmiCnf->nCellList[idx].cellId,
                         pCmiCnf->nCellList[idx].tac);
                 */
                snprintf(rspStr, ATEC_IND_RESP_128_STR_LEN, "+QENG: %d,%d,,%d,\"%08X\",%d,%d,,,,\"%04X\",",idx+1,
                         pCmiCnf->nCellList[idx].earfcn, pCmiCnf->nCellList[idx].phyCellId,pCmiCnf->nCellList[idx].cellId,
                         pCmiCnf->nCellList[idx].rsrp, pCmiCnf->nCellList[idx].rsrq,
                         pCmiCnf->nCellList[idx].tac);                 
            }
            else
            {
            	/*
                snprintf(rspStr, ATEC_IND_RESP_128_STR_LEN, "+QENG: %d,%d,%d,%d,\"%03x\",\"%03x\",\"%08X\",\"%04X\"",
                         pCmiCnf->nCellList[idx].earfcn, pCmiCnf->nCellList[idx].phyCellId,
                         pCmiCnf->nCellList[idx].rsrp, pCmiCnf->nCellList[idx].rsrq,
                         pCmiCnf->nCellList[idx].plmn.mcc, CAC_GET_PURE_MNC(pCmiCnf->nCellList[idx].plmn.mncWithAddInfo),
                         pCmiCnf->nCellList[idx].cellId,
                         pCmiCnf->nCellList[idx].tac);
                         */
                snprintf(rspStr, ATEC_IND_RESP_128_STR_LEN, "+QENG: %d,%d,,%d,\"%08X\",%d,%d,,,,\"%04X\",",idx,
                         pCmiCnf->nCellList[idx].earfcn, pCmiCnf->nCellList[idx].phyCellId,pCmiCnf->nCellList[idx].cellId,
                         pCmiCnf->nCellList[idx].rsrp, pCmiCnf->nCellList[idx].rsrq,
                         pCmiCnf->nCellList[idx].tac);         
            }
        }
        else
        {
            /*+ECBCINFONC: earfcn,pci,rsrp,rsrq*/
            snprintf(rspStr, ATEC_IND_RESP_128_STR_LEN, "+QENG: %d,%d,,%d,%d,%d",idx+1,
                     pCmiCnf->nCellList[idx].earfcn, pCmiCnf->nCellList[idx].phyCellId,
                     pCmiCnf->nCellList[idx].rsrp, pCmiCnf->nCellList[idx].rsrq);
        }

    }

    /*last +QENG*/
    ret = atcReply(reqHandle, AT_RC_OK, CME_SUCC, rspStr);

    return ret;	
}



/******************************************************************************
 * refPsNCFGSetCnf
 * Description: Process CMI cnf msg of AT+NCONFIG=
 * input: UINT16 primId;  //prim ID
 *        UINT16 reqHandle;   //req handler
          UINT16 rc;  //
 *        void *paras;
 * output: void
 * Comment:
******************************************************************************/
CmsRetId bc26PsQCFGSetCnf(UINT16 reqHandle, UINT16 rc, void *paras)
{
    CmsRetId ret = CMS_FAIL;

    if(rc == CME_SUCC)
    {
        ret = atcReply(reqHandle, AT_RC_OK, 0, NULL);
    }
    else
    {
        ret = atcReply(reqHandle, AT_RC_CME_ERROR, rc, NULL);
    }
    return ret;
}

/******************************************************************************
 * refPsNCFGGetCnf
 * Description: Process CMI cnf msg of AT+NCONFIG? and AT+NCPCDPR?
 * input: UINT16 primId;  //prim ID
 *        UINT16 reqHandle;   //req handler
          UINT16 rc;  //
 *        void *paras;
 * output: void
 * Comment:
******************************************************************************/
CmsRetId refPsNCFGGetCnf(UINT16 reqHandle, UINT16 rc, void *paras)
{
    CmsRetId ret = CMS_FAIL;
    CmiDevGetExtCfgCnf *pGetEcfgCnf = (CmiDevGetExtCfgCnf *)paras;
    CHAR pRspStr[ATEC_IND_RESP_256_STR_LEN] = {0}, tmpStrBuf[60] = {0};
    UINT16      rspStrLen = 0;

    if (rc == CME_SUCC)
    {
        if (AT_GET_HANDLER_SUB_ATID(reqHandle) == CMS_REF_SUB_AT_1_ID)
        {
            /*
             * 1) +NCONFIG: AUTOCONNECT, xxxx,
            */
            memset(tmpStrBuf, 0, 60);

            if (CMI_DEV_FULL_FUNC == pGetEcfgCnf->powerCfun)
            {
                snprintf((char*)tmpStrBuf, 60, "+NCONFIG:AUTOCONNECT,TRUE");
            }
            else
            {
                snprintf((char*)tmpStrBuf, 60, "+NCONFIG:AUTOCONNECT,FALSE");
            }

            rspStrLen = strlen(pRspStr);
            OsaCheck(rspStrLen < ATEC_IND_RESP_256_STR_LEN, rspStrLen, ATEC_IND_RESP_256_STR_LEN, 0);
            strncat(pRspStr, tmpStrBuf, ATEC_IND_RESP_256_STR_LEN-rspStrLen-1);

            /*
             * 2) +NCONFIG: CELL_RESELECTION, xxxx,
            */
            memset(tmpStrBuf, 0, 60);

            if (pGetEcfgCnf->enableCellResel)
            {
                snprintf((char*)tmpStrBuf, 60, "\n+NCONFIG:CELL_RESELECTION,TRUE");
            }
            else
            {
                snprintf((char*)tmpStrBuf, 60, "\n+NCONFIG:CELL_RESELECTION,FALSE");
            }

            rspStrLen = strlen(pRspStr);
            OsaCheck(rspStrLen < ATEC_IND_RESP_256_STR_LEN, rspStrLen, ATEC_IND_RESP_256_STR_LEN, 0);
            strncat(pRspStr, tmpStrBuf, ATEC_IND_RESP_256_STR_LEN-rspStrLen-1);

            /*
             * 3) +NCONFIG: ENABLE_BIP, xxxx,
            */
            memset(tmpStrBuf, 0, 60);

            if (pGetEcfgCnf->enableBip)
            {
                snprintf((char*)tmpStrBuf, 60, "\n+NCONFIG:ENABLE_BIP,TRUE");
            }
            else
            {
                snprintf((char*)tmpStrBuf, 60, "\n+NCONFIG:ENABLE_BIP,FALSE");
            }

            rspStrLen = strlen(pRspStr);
            OsaCheck(rspStrLen < ATEC_IND_RESP_256_STR_LEN, rspStrLen, ATEC_IND_RESP_256_STR_LEN, 0);
            strncat(pRspStr, tmpStrBuf, ATEC_IND_RESP_256_STR_LEN-rspStrLen-1);

            /*
             * 4) +NCONFIG: MULTITONE, xxxx,
            */
            memset(tmpStrBuf, 0, 60);

            if (pGetEcfgCnf->multiTone)
            {
                snprintf((char*)tmpStrBuf, 60, "\n+NCONFIG:MULTITONE,TRUE");
            }
            else
            {
                snprintf((char*)tmpStrBuf, 60, "\n+NCONFIG:MULTITONE,FALSE");
            }

            rspStrLen = strlen(pRspStr);
            OsaCheck(rspStrLen < ATEC_IND_RESP_256_STR_LEN, rspStrLen, ATEC_IND_RESP_256_STR_LEN, 0);
            strncat(pRspStr, tmpStrBuf, ATEC_IND_RESP_256_STR_LEN-rspStrLen-1);

            /* Print once every 4 lines */
            ret = atcReply(reqHandle, AT_RC_CONTINUE, 0, pRspStr);

            memset(pRspStr, 0, ATEC_IND_RESP_256_STR_LEN);

            /*
             * 5) +NCONFIG: NAS_SIM_POWER_SAVING_ENABLE, xxxx,
            */
            memset(tmpStrBuf, 0, 60);

            if (pGetEcfgCnf->enableSimPsm)
            {
                snprintf((char*)tmpStrBuf, 60, "\n+NCONFIG:NAS_SIM_POWER_SAVING_ENABLE,TRUE");
            }
            else
            {
                snprintf((char*)tmpStrBuf, 60, "\n+NCONFIG:NAS_SIM_POWER_SAVING_ENABLE,FALSE");
            }

            rspStrLen = strlen(pRspStr);
            OsaCheck(rspStrLen < ATEC_IND_RESP_256_STR_LEN, rspStrLen, ATEC_IND_RESP_256_STR_LEN, 0);
            strncat(pRspStr, tmpStrBuf, ATEC_IND_RESP_256_STR_LEN-rspStrLen-1);

            /*
             * 6) +NCONFIG: RELEASE_VERSION, xxxx,
            */
            memset(tmpStrBuf, 0, 60);

            snprintf((char*)tmpStrBuf, 60, "\n+NCONFIG:RELEASE_VERSION,%d", pGetEcfgCnf->relVersion);

            rspStrLen = strlen(pRspStr);
            OsaCheck(rspStrLen < ATEC_IND_RESP_256_STR_LEN, rspStrLen, ATEC_IND_RESP_256_STR_LEN, 0);
            strncat(pRspStr, tmpStrBuf, ATEC_IND_RESP_256_STR_LEN-rspStrLen-1);


            /*
             * 7) +NCONFIG: IPV6_GET_PREFIX_TIME, xxxx,
            */
            memset(tmpStrBuf, 0, 60);

            snprintf((char*)tmpStrBuf, 60, "\n+NCONFIG:IPV6_GET_PREFIX_TIME,%d", pGetEcfgCnf->ipv6GetPrefixTime);

            rspStrLen = strlen(pRspStr);
            OsaCheck(rspStrLen < ATEC_IND_RESP_256_STR_LEN, rspStrLen, ATEC_IND_RESP_256_STR_LEN, 0);
            strncat(pRspStr, tmpStrBuf, ATEC_IND_RESP_256_STR_LEN-rspStrLen-1);


            /*
             * 8) +NCONFIG: NB_CATEGORY, xxxx,
            */
            memset(tmpStrBuf, 0, 60);

            snprintf((char*)tmpStrBuf, 60, "\n+NCONFIG:NB_CATEGORY,%d", pGetEcfgCnf->nbCategory);

            rspStrLen = strlen(pRspStr);
            OsaCheck(rspStrLen < ATEC_IND_RESP_256_STR_LEN, rspStrLen, ATEC_IND_RESP_256_STR_LEN, 0);
            strncat(pRspStr, tmpStrBuf, ATEC_IND_RESP_256_STR_LEN-rspStrLen-1);

            /* Print once every 4 lines */
            ret = atcReply(reqHandle, AT_RC_CONTINUE, 0, pRspStr);

            memset(pRspStr, 0, ATEC_IND_RESP_256_STR_LEN);

            /*
             * 9) +NCONFIG: RAI, xxxx,
            */
            memset(tmpStrBuf, 0, 60);

            if (pGetEcfgCnf->supportUpRai)
            {
                snprintf((char*)tmpStrBuf, 60, "\n+NCONFIG:RAI,TRUE");
            }
            else
            {
                snprintf((char*)tmpStrBuf, 60, "\n+NCONFIG:RAI,FALSE");
            }

            rspStrLen = strlen(pRspStr);
            OsaCheck(rspStrLen < ATEC_IND_RESP_256_STR_LEN, rspStrLen, ATEC_IND_RESP_256_STR_LEN, 0);
            strncat(pRspStr, tmpStrBuf, ATEC_IND_RESP_256_STR_LEN-rspStrLen-1);

            /*
             * 10) +NCONFIG: HEAD_COMPRESS, xxxx,
            */
            memset(tmpStrBuf, 0, 60);

            if (pGetEcfgCnf->bRohc)
            {
                snprintf((char*)tmpStrBuf, 60, "\n+NCONFIG:HEAD_COMPRESS,TRUE");
            }
            else
            {
                snprintf((char*)tmpStrBuf, 60, "\n+NCONFIG:HEAD_COMPRESS,FALSE");
            }

            rspStrLen = strlen(pRspStr);
            OsaCheck(rspStrLen < ATEC_IND_RESP_256_STR_LEN, rspStrLen, ATEC_IND_RESP_256_STR_LEN, 0);
            strncat(pRspStr, tmpStrBuf, ATEC_IND_RESP_256_STR_LEN-rspStrLen-1);

            /*
             * 11) +NCONFIG: CONNECTION_REESTABLISHMENT, xxxx,
            */
            memset(tmpStrBuf, 0, 60);

            if (pGetEcfgCnf->enableConnReEst)
            {
                snprintf((char*)tmpStrBuf, 60, "\n+NCONFIG:CONNECTION_REESTABLISHMENT,TRUE");
            }
            else
            {
                snprintf((char*)tmpStrBuf, 60, "\n+NCONFIG:CONNECTION_REESTABLISHMENT,FALSE");
            }

            rspStrLen = strlen(pRspStr);
            OsaCheck(rspStrLen < ATEC_IND_RESP_256_STR_LEN, rspStrLen, ATEC_IND_RESP_256_STR_LEN, 0);
            strncat(pRspStr, tmpStrBuf, ATEC_IND_RESP_256_STR_LEN-rspStrLen-1);

            /*
             * 12) +NCONFIG: TWO_HARQ, xxxx,
            */
            memset(tmpStrBuf, 0, 60);

            if (pGetEcfgCnf->supportTwoHarq)
            {
                snprintf((char*)tmpStrBuf, 60, "\n+NCONFIG:TWO_HARQ,TRUE");
            }
            else
            {
                snprintf((char*)tmpStrBuf, 60, "\n+NCONFIG:TWO_HARQ,FALSE");
            }

            rspStrLen = strlen(pRspStr);
            OsaCheck(rspStrLen < ATEC_IND_RESP_256_STR_LEN, rspStrLen, ATEC_IND_RESP_256_STR_LEN, 0);
            strncat(pRspStr, tmpStrBuf, ATEC_IND_RESP_256_STR_LEN-rspStrLen-1);

            /* Print once every 4 lines */
            ret = atcReply(reqHandle, AT_RC_CONTINUE, 0, pRspStr);

            memset(pRspStr, 0, ATEC_IND_RESP_256_STR_LEN);

            /*
             * 13) +NCONFIG: PCO_IE_TYPE, xxxx,
            */
            memset(tmpStrBuf, 0, 60);

            if (pGetEcfgCnf->enableEpco)
            {
                snprintf((char*)tmpStrBuf, 60, "\n+NCONFIG:PCO_IE_TYPE,EPCO");
            }
            else
            {
                snprintf((char*)tmpStrBuf, 60, "\n+NCONFIG:PCO_IE_TYPE,PCO");
            }

            rspStrLen = strlen(pRspStr);
            OsaCheck(rspStrLen < ATEC_IND_RESP_256_STR_LEN, rspStrLen, ATEC_IND_RESP_256_STR_LEN, 0);
            strncat(pRspStr, tmpStrBuf, ATEC_IND_RESP_256_STR_LEN-rspStrLen-1);

            /*
             * 14) +NCONFIG: T3324_T3412_EXT_CHANGE_REPORT, xxxx,
            */
            memset(tmpStrBuf, 0, 60);

            if (pGetEcfgCnf->t3324AndT3412ExtCeregUrc)
            {
                snprintf((char*)tmpStrBuf, 60, "\n+NCONFIG:T3324_T3412_EXT_CHANGE_REPORT,TRUE");
            }
            else
            {
                snprintf((char*)tmpStrBuf, 60, "\n+NCONFIG:T3324_T3412_EXT_CHANGE_REPORT,FALSE");
            }

            rspStrLen = strlen(pRspStr);
            OsaCheck(rspStrLen < ATEC_IND_RESP_256_STR_LEN, rspStrLen, ATEC_IND_RESP_256_STR_LEN, 0);
            strncat(pRspStr, tmpStrBuf, ATEC_IND_RESP_256_STR_LEN-rspStrLen-1);

            /*
             * 15) +NCONFIG: NON_IP_NO_SMS_ENABLE, xxxx,
            */
            memset(tmpStrBuf, 0, 60);

            if (pGetEcfgCnf->enableNonIpNoSms)
            {
                snprintf((char*)tmpStrBuf, 60, "\n+NCONFIG:NON_IP_NO_SMS_ENABLE,TRUE");
            }
            else
            {
                snprintf((char*)tmpStrBuf, 60, "\n+NCONFIG:NON_IP_NO_SMS_ENABLE,FALSE");
            }

            rspStrLen = strlen(pRspStr);
            OsaCheck(rspStrLen < ATEC_IND_RESP_256_STR_LEN, rspStrLen, ATEC_IND_RESP_256_STR_LEN, 0);
            strncat(pRspStr, tmpStrBuf, ATEC_IND_RESP_256_STR_LEN-rspStrLen-1);

            /*
             * 16) +NCONFIG: SUPPORT_SMS, xxxx,
            */
            memset(tmpStrBuf, 0, 60);

            if (pGetEcfgCnf->supportSms)
            {
                snprintf((char*)tmpStrBuf, 60, "\n+NCONFIG:SUPPORT_SMS,TRUE");
            }
            else
            {
                snprintf((char*)tmpStrBuf, 60, "\n+NCONFIG:SUPPORT_SMS,FALSE");
            }

            rspStrLen = strlen(pRspStr);
            OsaCheck(rspStrLen < ATEC_IND_RESP_256_STR_LEN, rspStrLen, ATEC_IND_RESP_256_STR_LEN, 0);
            strncat(pRspStr, tmpStrBuf, ATEC_IND_RESP_256_STR_LEN-rspStrLen-1);

            /* Print once every 4 lines */
            ret = atcReply(reqHandle, AT_RC_CONTINUE, 0, pRspStr);

            memset(pRspStr, 0, ATEC_IND_RESP_256_STR_LEN);

            /*
             * 17) +NCONFIG: HPPLMN_SEARCH_ENABLE, xxxx,
            */
            memset(tmpStrBuf, 0, 60);

            if (pGetEcfgCnf->enableHPPlmnSearch)
            {
                snprintf((char*)tmpStrBuf, 60, "\n+NCONFIG:HPPLMN_SEARCH_ENABLE,TRUE");
            }
            else
            {
                snprintf((char*)tmpStrBuf, 60, "\n+NCONFIG:HPPLMN_SEARCH_ENABLE,FALSE");
            }

            rspStrLen = strlen(pRspStr);
            OsaCheck(rspStrLen < ATEC_IND_RESP_256_STR_LEN, rspStrLen, ATEC_IND_RESP_256_STR_LEN, 0);
            strncat(pRspStr, tmpStrBuf, ATEC_IND_RESP_256_STR_LEN-rspStrLen-1);

            /* Print the last line */
            ret = atcReply(reqHandle, AT_RC_OK, 0, pRspStr);
        }
        else if (AT_GET_HANDLER_SUB_ATID(reqHandle) == CMS_REF_SUB_AT_2_ID)
        {
            snprintf((char*)pRspStr, 60, "+NCPCDPR: 0, %d", pGetEcfgCnf->dnsIpv4AddrReadCfg);

            ret = atcReply(reqHandle, AT_RC_CONTINUE, 0, pRspStr);

            snprintf((char*)pRspStr, 60, "+NCPCDPR: 1, %d", pGetEcfgCnf->dnsIpv6AddrReadCfg);

            ret = atcReply(reqHandle, AT_RC_OK, 0, pRspStr);

        }
        else
        {
            OsaDebugBegin(FALSE, AT_GET_HANDLER_SUB_ATID(reqHandle), 0, 0);
            OsaDebugEnd();
        }

    }
    else
    {
        ret = atcReply(reqHandle, AT_RC_CME_ERROR, rc, NULL);
    }

    return ret;
}



/******************************************************************************
 * refPsNUESTATSGetCnf
 * Description: Process CMI cnf msg of AT+NUESTATS?
 * input: UINT16 primId;  //prim ID
 *        UINT16 reqHandle;   //req handler
          UINT16 rc;  //
 *        void *paras;
 * output: void
 * Comment:
******************************************************************************/
#if 0 // added by LGF 20230609 for N23
CmsRetId refPsNUESTATSGetCnf(UINT16 reqHandle, UINT16 rc, void *paras)
{
#define ATEC_DEV_NUESTATS_CNF_STR_LEN     600
    CmsRetId    ret = CMS_FAIL;
    CHAR        *pCnfStr = PNULL;

    CmiDevGetExtStatusCnf   *pCmiCnf = (CmiDevGetExtStatusCnf *)paras;
    CHAR                     tmpStrBuf[100] = {0};
    UINT16                   cnfStrLen = 0;
    UINT8                    mapNbOperMode = 0;
    UINT8                    i;

    CHAR    *pEmmState = PNULL,
            *pEmmMode = PNULL,
            *pPlmnState = PNULL,
            *pPlmnType = PNULL;

	
    CmiDevNasStatusInfo     *pNasInfo = PNULL;
    if (rc != CME_SUCC)
    {
        ret = atcReply(reqHandle, AT_RC_CME_ERROR, rc, NULL);
        return ret;
    }

    OsaCheck(pCmiCnf != PNULL, pCmiCnf, 0, 0);
    pCnfStr = (CHAR *)OsaAllocZeroMemory(ATEC_DEV_NUESTATS_CNF_STR_LEN);

    OsaDebugBegin(pCnfStr != PNULL, ATEC_DEV_NUESTATS_CNF_STR_LEN, 0, 0);
    return ret;
    OsaDebugEnd();
	/*0 Unknown mode
			1 Inband different PCI mode
			2 Inband same PCI mode
			3 Guardband mode
			4 Standalone mode */
	if (CMI_DEV_EM_NB_INBAND_DIFF_PCI_MODE == pCmiCnf->phyStatus.nbOperMode)
	{
	  mapNbOperMode = 1;
	}
	else if (CMI_DEV_EM_NB_INBAND_SAME_PCI_MODE == pCmiCnf->phyStatus.nbOperMode)
	{
	  mapNbOperMode = 2;
	}
	else if (CMI_DEV_EM_NB_GUARD_BAND_MODE == pCmiCnf->phyStatus.nbOperMode)
	{
	  mapNbOperMode = 3;
	}
	else if (CMI_DEV_EM_NB_STAND_ALONE_MODE == pCmiCnf->phyStatus.nbOperMode)
	{
	  mapNbOperMode = 4;
	}
		CHAR buf[20] = {0};
	UINT8  subAtId =AT_GET_HANDLER_SUB_ATID(reqHandle);
	if(subAtId == CMS_BC26_SUB_AT_1_ID)
	{
		snprintf(pCnfStr,ATEC_DEV_NUESTATS_CNF_STR_LEN,"+QENG: 0,%d,%d,%d,\"%04x\",%d,%d,%d,%d,%d,\"%04X\",%d,%d,%d",
				  pCmiCnf->phyStatus.dlEarfcn,pCmiCnf->phyStatus.anchorFreqOffset,
				 	pCmiCnf->phyStatus.phyCellId,pCmiCnf->rrcStatus.cellId,
				  pCmiCnf->phyStatus.sRsrp/100,pCmiCnf->phyStatus.sRsrq/100,
				 (pCmiCnf->phyStatus.sRsrp  - pCmiCnf->phyStatus.sRsrq )/100,
				  pCmiCnf->phyStatus.snr,pCmiCnf->phyStatus.band,
				  pCmiCnf->rrcStatus.tac,pCmiCnf->phyStatus.ceLevel,
				  pCmiCnf->phyStatus.txPower,mapNbOperMode);
	}
	else if(subAtId == CMS_BC26_SUB_AT_2_ID)
	{
		pNasInfo = &(pCmiCnf->nasStatus);
	
		 switch (pNasInfo->emmState)
        {
            case CMI_DEV_EM_EMM_NULL_STATE:
                pEmmState = "NULL";
                break;

            case CMI_DEV_EM_EMM_DEREGISTERED:
                pEmmState = "DEREG";
                break;

            case CMI_DEV_EM_EMM_REGISTERED_INITIATED:
                pEmmState = "REG INIT";
                break;

            case CMI_DEV_EM_EMM_REGISTERED:
                pEmmState = "REG";
                break;

            case CMI_DEV_EM_EMM_DEREGISTERED_INITIATED:
                pEmmState = "DEREG INIT";
                break;

            case CMI_DEV_EM_EMM_TAU_INITIATED:
                pEmmState = "TAU INIT";
                break;

            case CMI_DEV_EM_EMM_SR_INITIATED:
                pEmmState = "SR INIT";
                break;

            default:
                OsaDebugBegin(FALSE, pNasInfo->emmState, pNasInfo->emmMode, 0);
                OsaDebugEnd();
                pEmmState = "UNKNOWN";
                break;
        }

        switch (pNasInfo->emmMode)
        {
            case CMI_DEV_EM_EMM_IDLE_MODE:
                pEmmMode = "IDLE";
                break;

            case CMI_DEV_EM_EMM_PSM_MODE:
                pEmmMode = "PSM";
                break;

            case CMI_DEV_EM_EMM_CONNECTED_MODE:
                pEmmMode = "CONNECTED";
                break;

            default:
                OsaDebugBegin(FALSE, pNasInfo->emmMode, pNasInfo->emmState, 0);
                OsaDebugEnd();
                pEmmMode = "UNKNOWN";
                break;
        }

        switch (pNasInfo->plmnState)
        {
            case CMI_DEV_EM_NO_PLMN_SELECTED:
                pPlmnState = "NO PLMN";
                break;
            case CMI_DEV_EM_PLMN_SEARCHING:
                pPlmnState = "SEARCHING";
                break;

            case CMI_DEV_EM_PLMN_SELECTED:
                pPlmnState = "SELECTED";
                break;

            default:
                OsaDebugBegin(FALSE, pNasInfo->plmnState, pNasInfo->emmMode, pNasInfo->emmState);
                OsaDebugEnd();
                pPlmnState = "UNKNOWN";
                break;
        }

        switch (pNasInfo->plmnType)
        {
            case CMI_DEV_EMM_HPLMN:
                pPlmnType = "HPLMN";
                break;

            case CMI_DEV_EMM_EHPLMN:
                pPlmnType = "EHPLMN";
                break;

            case CMI_DEV_EMM_VPLMN:
                pPlmnType = "VPLMN";
                break;

            case CMI_DEV_EMM_UPLMN:
                pPlmnType = "UPLMN";
                break;

            case CMI_DEV_EMM_OPLMN:
                pPlmnType = "OPLMN";
                break;

            case CMI_DEV_EMM_APLMN:     //in no plmn selected, return this type
                pPlmnType = "UNKNOWN";
                break;

            case CMI_DEV_EMM_FPLMN:
                pPlmnType = "FPLMN";
                break;
            default:
                OsaDebugBegin(FALSE, pNasInfo->plmnType, pNasInfo->emmMode, pNasInfo->emmState);
                OsaDebugEnd();
                pPlmnType = "UNKNOWN";
                break;
        }		
		snprintf(pCnfStr,ATEC_DEV_NUESTATS_CNF_STR_LEN,"+QENG: 4,\"%s\",\"%s\",\"%s\",\"%s\",\"0x%x,0x%x\"",
			pEmmState,pEmmMode,pPlmnState,pPlmnType,pNasInfo->selectPlmn.mcc, pNasInfo->selectPlmn.mncWithAddInfo);
	}
			  /*
	snprintf(pCnfStr+100,ATEC_DEV_NUESTATS_CNF_STR_LEN,"+QENG:0,%d,%d,%d,%u,%d,%d,%d,%d,%d,%u,%d,%d,%d,num%d",
				pCmiCnf->basicCellListInfo.sCellInfo.earfcn,pCmiCnf->phyStatus.anchorFreqOffset,
				pCmiCnf->basicCellListInfo.sCellInfo.phyCellId,pCmiCnf->rrcStatus.cellId,
				pCmiCnf->basicCellListInfo.sCellInfo.rsrp,pCmiCnf->basicCellListInfo.sCellInfo.rsrq,
				pCmiCnf->basicCellListInfo.sCellInfo.rsrp * 10 - pCmiCnf->basicCellListInfo.sCellInfo.rsrq * 10,
				pCmiCnf->basicCellListInfo.sCellInfo.snr,pCmiCnf->phyStatus.band,
				pCmiCnf->rrcStatus.tac,pCmiCnf->phyStatus.ceLevel,
				pCmiCnf->phyStatus.txPower,mapNbOperMode,pCmiCnf->basicCellListInfo.nCellNum);
    */
    ret = atcReply(reqHandle, AT_RC_OK, 0, pCnfStr);

    /* Free string memory*/
    OsaFreeMemory(&pCnfStr);
    return ret;

}
#else
CmsRetId refPsNUESTATSGetCnf(UINT16 reqHandle, UINT16 rc, void *paras)
{
#define ATEC_DEV_NUESTATS_CNF_STR_LEN    600
    CmsRetId    ret = CMS_FAIL;
    CHAR        *pCnfStr = PNULL;

    CmiDevGetExtStatusCnf   *pCmiCnf = (CmiDevGetExtStatusCnf *)paras;
    CHAR                     tmpStrBuf[100] = {0};
    UINT16                   cnfStrLen = 0;
    UINT8                    mapNbOperMode = 0;
    UINT8                    i;

    if (rc != CME_SUCC)
    {
        ret = atcReply(reqHandle, AT_RC_CME_ERROR, rc, NULL);
        return ret;
    }

    OsaCheck(pCmiCnf != PNULL, pCmiCnf, 0, 0);
    pCnfStr = (CHAR *)OsaAllocZeroMemory(ATEC_DEV_NUESTATS_CNF_STR_LEN);

    OsaDebugBegin(pCnfStr != PNULL, ATEC_DEV_NUESTATS_CNF_STR_LEN, 0, 0);
    return ret;
    OsaDebugEnd();

    /*0 Unknown mode
          1 Inband different PCI mode
          2 Inband same PCI mode
          3 Guardband mode
          4 Standalone mode */
    if (CMI_DEV_EM_NB_INBAND_DIFF_PCI_MODE == pCmiCnf->phyStatus.nbOperMode)
    {
        mapNbOperMode = 1;
    }
    else if (CMI_DEV_EM_NB_INBAND_SAME_PCI_MODE == pCmiCnf->phyStatus.nbOperMode)
    {
        mapNbOperMode = 2;
    }
    else if (CMI_DEV_EM_NB_GUARD_BAND_MODE == pCmiCnf->phyStatus.nbOperMode)
    {
        mapNbOperMode = 3;
    }
    else if (CMI_DEV_EM_NB_STAND_ALONE_MODE == pCmiCnf->phyStatus.nbOperMode)
    {
        mapNbOperMode = 4;
    }    

    if (CMI_DEV_GET_NUESTATS_RADIO == pCmiCnf->getStatusType ||
        CMI_DEV_GET_NUESTATS_ALL == pCmiCnf->getStatusType)
    {
        /* Print the 4 lines below */
        memset(pCnfStr, 0, ATEC_DEV_NUESTATS_CNF_STR_LEN);

        memset(tmpStrBuf, 0, 100);
        if (pCmiCnf->bPowerOn)
        {
            snprintf((char*)tmpStrBuf, 100, "\r\nTUESTATS:RADIO,Signal power:%d", (pCmiCnf->phyStatus.sRsrp/100)); // /10
        }
        else
        {
            snprintf((char*)tmpStrBuf, 100, "\r\nTUESTATS:RADIO,Signal power:%d", -32768);
        }
        cnfStrLen = strlen(pCnfStr);
        OsaCheck(cnfStrLen < ATEC_DEV_NUESTATS_CNF_STR_LEN, cnfStrLen, ATEC_DEV_NUESTATS_CNF_STR_LEN, 0);
        strncat(pCnfStr, tmpStrBuf, ATEC_DEV_NUESTATS_CNF_STR_LEN-cnfStrLen-1);

        memset(tmpStrBuf, 0, 100);
        if (pCmiCnf->bPowerOn)
        {
            snprintf((char*)tmpStrBuf, 100, "\r\nTUESTATS:RADIO,Total power:%d", (pCmiCnf->phyStatus.totalPower/100)); // /10
        }
        else
        {
            snprintf((char*)tmpStrBuf, 100, "\r\nTUESTATS:RADIO,Total power:%d", -32768);
        }
        cnfStrLen = strlen(pCnfStr);
        OsaCheck(cnfStrLen < ATEC_DEV_NUESTATS_CNF_STR_LEN, cnfStrLen, ATEC_DEV_NUESTATS_CNF_STR_LEN, 0);
        strncat(pCnfStr, tmpStrBuf, ATEC_DEV_NUESTATS_CNF_STR_LEN-cnfStrLen-1);

        memset(tmpStrBuf, 0, 100);
        if (pCmiCnf->bPowerOn)
        {
            snprintf((char*)tmpStrBuf, 100, "\r\nTUESTATS:RADIO,TX power:%d", pCmiCnf->phyStatus.txPower);
        }
        else
        {
            snprintf((char*)tmpStrBuf, 100, "\r\nTUESTATS:RADIO,TX power:%d", -32768);
        }

        cnfStrLen = strlen(pCnfStr);
        OsaCheck(cnfStrLen < ATEC_DEV_NUESTATS_CNF_STR_LEN, cnfStrLen, ATEC_DEV_NUESTATS_CNF_STR_LEN, 0);
        strncat(pCnfStr, tmpStrBuf, ATEC_DEV_NUESTATS_CNF_STR_LEN-cnfStrLen-1);

        memset(tmpStrBuf, 0, 100);
        if (pCmiCnf->bPowerOn)
        {
            snprintf((char*)tmpStrBuf, 100, "\r\nTUESTATS:RADIO,TX time:%d", pCmiCnf->phyStatus.txTime);
        }
        else
        {
            snprintf((char*)tmpStrBuf, 100, "\r\nTUESTATS:RADIO,TX time:%d", 0);
        }
        cnfStrLen = strlen(pCnfStr);
        OsaCheck(cnfStrLen < ATEC_DEV_NUESTATS_CNF_STR_LEN, cnfStrLen, ATEC_DEV_NUESTATS_CNF_STR_LEN, 0);
        strncat(pCnfStr, tmpStrBuf, ATEC_DEV_NUESTATS_CNF_STR_LEN-cnfStrLen-1);

        ret = atcReply(reqHandle, AT_RC_RAW_INFO_CONTINUE, 0, pCnfStr);

        /* Print the 4 lines below */
        memset(pCnfStr, 0, ATEC_DEV_NUESTATS_CNF_STR_LEN);

        memset(tmpStrBuf, 0, 100);
        if (pCmiCnf->bPowerOn)
        {
            snprintf((char*)tmpStrBuf, 100, "\r\nTUESTATS:RADIO,RX time:%d", pCmiCnf->phyStatus.rxTime);
        }
        else
        {
            snprintf((char*)tmpStrBuf, 100, "\r\nTUESTATS:RADIO,RX time:%d", 0);
        }
        cnfStrLen = strlen(pCnfStr);
        OsaCheck(cnfStrLen < ATEC_DEV_NUESTATS_CNF_STR_LEN, cnfStrLen, ATEC_DEV_NUESTATS_CNF_STR_LEN, 0);
        strncat(pCnfStr, tmpStrBuf, ATEC_DEV_NUESTATS_CNF_STR_LEN-cnfStrLen-1);

        memset(tmpStrBuf, 0, 100);
        if (pCmiCnf->bPowerOn)
        {
            snprintf((char*)tmpStrBuf, 100, "\r\nTUESTATS:RADIO,Cell ID:%d", pCmiCnf->rrcStatus.cellId);
        }
        else
        {
            snprintf((char*)tmpStrBuf, 100, "\r\nTUESTATS:RADIO,Cell ID:%u", 0xFFFFFFFF);
        }
        cnfStrLen = strlen(pCnfStr);
        OsaCheck(cnfStrLen < ATEC_DEV_NUESTATS_CNF_STR_LEN, cnfStrLen, ATEC_DEV_NUESTATS_CNF_STR_LEN, 0);
        strncat(pCnfStr, tmpStrBuf, ATEC_DEV_NUESTATS_CNF_STR_LEN-cnfStrLen-1);

        memset(tmpStrBuf, 0, 100);
        if (pCmiCnf->bPowerOn)
        {
            snprintf((char*)tmpStrBuf, 100, "\r\nTUESTATS:RADIO,ECL:%d", pCmiCnf->phyStatus.ceLevel);
        }
        else
        {
            snprintf((char*)tmpStrBuf, 100, "\r\nTUESTATS:RADIO,ECL:%d", 0xFF);
        }
        cnfStrLen = strlen(pCnfStr);
        OsaCheck(cnfStrLen < ATEC_DEV_NUESTATS_CNF_STR_LEN, cnfStrLen, ATEC_DEV_NUESTATS_CNF_STR_LEN, 0);
        strncat(pCnfStr, tmpStrBuf, ATEC_DEV_NUESTATS_CNF_STR_LEN-cnfStrLen-1);

        memset(tmpStrBuf, 0, 100);
        if (pCmiCnf->bPowerOn)
        {
            snprintf((char*)tmpStrBuf, 100, "\r\nTUESTATS:RADIO,SNR:%d", pCmiCnf->phyStatus.snr); // *10
        }
        else
        {
            snprintf((char*)tmpStrBuf, 100, "\r\nTUESTATS:RADIO,SNR:%d", -32768);
        }
        cnfStrLen = strlen(pCnfStr);
        OsaCheck(cnfStrLen < ATEC_DEV_NUESTATS_CNF_STR_LEN, cnfStrLen, ATEC_DEV_NUESTATS_CNF_STR_LEN, 0);
        strncat(pCnfStr, tmpStrBuf, ATEC_DEV_NUESTATS_CNF_STR_LEN-cnfStrLen-1);

        ret = atcReply(reqHandle, AT_RC_RAW_INFO_CONTINUE, 0, pCnfStr);

        /* Print the 5 lines below */
        memset(pCnfStr, 0, ATEC_DEV_NUESTATS_CNF_STR_LEN);

        memset(tmpStrBuf, 0, 100);
        if (pCmiCnf->bPowerOn)
        {
            snprintf((char*)tmpStrBuf, 100, "\r\nTUESTATS:RADIO,EARFCN:%d", pCmiCnf->phyStatus.dlEarfcn);
        }
        else
        {

            snprintf((char*)tmpStrBuf, 100, "\r\nTUESTATS:RADIO,EARFCN:%u", 0xFFFFFFFF);
        }
        cnfStrLen = strlen(pCnfStr);
        OsaCheck(cnfStrLen < ATEC_DEV_NUESTATS_CNF_STR_LEN, cnfStrLen, ATEC_DEV_NUESTATS_CNF_STR_LEN, 0);
        strncat(pCnfStr, tmpStrBuf, ATEC_DEV_NUESTATS_CNF_STR_LEN-cnfStrLen-1);

        memset(tmpStrBuf, 0, 100);
        if (pCmiCnf->bPowerOn)
        {
            snprintf((char*)tmpStrBuf, 100, "\r\nTUESTATS:RADIO,PCI:%d", pCmiCnf->phyStatus.phyCellId);
        }
        else
        {
            snprintf((char*)tmpStrBuf, 100, "\r\nTUESTATS:RADIO,PCI:%d", 0xFFFF);
        }
        cnfStrLen = strlen(pCnfStr);
        OsaCheck(cnfStrLen < ATEC_DEV_NUESTATS_CNF_STR_LEN, cnfStrLen, ATEC_DEV_NUESTATS_CNF_STR_LEN, 0);
        strncat(pCnfStr, tmpStrBuf, ATEC_DEV_NUESTATS_CNF_STR_LEN-cnfStrLen-1);

        memset(tmpStrBuf, 0, 100);
        if (pCmiCnf->bPowerOn)
        {
            snprintf((char*)tmpStrBuf, 100, "\r\nTUESTATS:RADIO,RSRQ:%d", pCmiCnf->phyStatus.sRsrq/100); // /10
        }
        else
        {
            snprintf((char*)tmpStrBuf, 100, "\r\nTUESTATS:RADIO,RSRQ:%d", -32768);
        }
        cnfStrLen = strlen(pCnfStr);
        OsaCheck(cnfStrLen < ATEC_DEV_NUESTATS_CNF_STR_LEN, cnfStrLen, ATEC_DEV_NUESTATS_CNF_STR_LEN, 0);
        strncat(pCnfStr, tmpStrBuf, ATEC_DEV_NUESTATS_CNF_STR_LEN-cnfStrLen-1);

        if (CMI_DEV_GET_NUESTATS_ALL == pCmiCnf->getStatusType)
        {
            ret = atcReply(reqHandle, AT_RC_RAW_INFO_CONTINUE, 0, pCnfStr);
        }
    }

		if (CMI_DEV_GET_NUESTATS_CELL == pCmiCnf->getStatusType ||
			CMI_DEV_GET_NUESTATS_ALL == pCmiCnf->getStatusType)
		{
			memset(pCnfStr, 0, ATEC_DEV_NUESTATS_CNF_STR_LEN);
		
			if (pCmiCnf->basicCellListInfo.sCellPresent)
			{
				snprintf((char*)pCnfStr, ATEC_DEV_NUESTATS_CNF_STR_LEN, "\r\nTUESTATS:CELL,%d,%d,1,%d,%d,%d,%d",
						  pCmiCnf->basicCellListInfo.sCellInfo.earfcn,
						  pCmiCnf->basicCellListInfo.sCellInfo.phyCellId,
						  pCmiCnf->basicCellListInfo.sCellInfo.rsrp,
						  pCmiCnf->basicCellListInfo.sCellInfo.rsrq,
						  pCmiCnf->basicCellListInfo.sCellInfo.rsrp - pCmiCnf->basicCellListInfo.sCellInfo.rsrq,
						  pCmiCnf->basicCellListInfo.sCellInfo.snr);
			}
		
			if (pCmiCnf->basicCellListInfo.nCellNum > 0)
			{
				ret = atcReply(reqHandle, AT_RC_RAW_INFO_CONTINUE, 0, pCnfStr);
		
				for (i = 0; i < pCmiCnf->basicCellListInfo.nCellNum; i++)
				{
					memset(pCnfStr, 0, ATEC_DEV_NUESTATS_CNF_STR_LEN);
		
					snprintf((char*)pCnfStr, ATEC_DEV_NUESTATS_CNF_STR_LEN, "\r\nTUESTATS:CELL,%d,%d,0,%d,%d,%d,%d",
							  pCmiCnf->basicCellListInfo.nCellList[i].earfcn,
							  pCmiCnf->basicCellListInfo.nCellList[i].phyCellId,
							  pCmiCnf->basicCellListInfo.nCellList[i].rsrp,
							  pCmiCnf->basicCellListInfo.nCellList[i].rsrq,
							  pCmiCnf->basicCellListInfo.nCellList[i].rsrp - pCmiCnf->basicCellListInfo.nCellList[i].rsrq,
							  pCmiCnf->basicCellListInfo.sCellInfo.snr);
		
					if (i != pCmiCnf->basicCellListInfo.nCellNum - 1)
					{
						ret = atcReply(reqHandle, AT_RC_RAW_INFO_CONTINUE, 0, pCnfStr);
					}
				}
			}
		}


    if (CMI_DEV_GET_NUESTATS_BLER == pCmiCnf->getStatusType ||
        CMI_DEV_GET_NUESTATS_ALL == pCmiCnf->getStatusType)
    {
        /* Print the 5 lines below */
        memset(pCnfStr, 0, ATEC_DEV_NUESTATS_CNF_STR_LEN);

        memset(tmpStrBuf, 0, 100);
        snprintf((char*)tmpStrBuf, 100, "\r\nTUESTATS:BLER,RLC UL BLER,%d", pCmiCnf->l2Status.rlcUlBler);
        cnfStrLen = strlen(pCnfStr);
        OsaCheck(cnfStrLen < ATEC_DEV_NUESTATS_CNF_STR_LEN, cnfStrLen, ATEC_DEV_NUESTATS_CNF_STR_LEN, 0);
        strncat(pCnfStr, tmpStrBuf, ATEC_DEV_NUESTATS_CNF_STR_LEN-cnfStrLen-1);

        memset(tmpStrBuf, 0, 100);
        snprintf((char*)tmpStrBuf, 100, "\r\nTUESTATS:BLER,RLC DL BLER,%d", pCmiCnf->l2Status.rlcDlBler);
        cnfStrLen = strlen(pCnfStr);
        OsaCheck(cnfStrLen < ATEC_DEV_NUESTATS_CNF_STR_LEN, cnfStrLen, ATEC_DEV_NUESTATS_CNF_STR_LEN, 0);
        strncat(pCnfStr, tmpStrBuf, ATEC_DEV_NUESTATS_CNF_STR_LEN-cnfStrLen-1);

        memset(tmpStrBuf, 0, 100);
        snprintf((char*)tmpStrBuf, 100, "\r\nTUESTATS:BLER,MAC UL BLER,%d", pCmiCnf->phyStatus.ulBler);
        cnfStrLen = strlen(pCnfStr);
        OsaCheck(cnfStrLen < ATEC_DEV_NUESTATS_CNF_STR_LEN, cnfStrLen, ATEC_DEV_NUESTATS_CNF_STR_LEN, 0);
        strncat(pCnfStr, tmpStrBuf, ATEC_DEV_NUESTATS_CNF_STR_LEN-cnfStrLen-1);

        memset(tmpStrBuf, 0, 100);
        snprintf((char*)tmpStrBuf, 100, "\r\nTUESTATS:BLER,MAC DL BLER,%d", pCmiCnf->phyStatus.dlBler);
        cnfStrLen = strlen(pCnfStr);
        OsaCheck(cnfStrLen < ATEC_DEV_NUESTATS_CNF_STR_LEN, cnfStrLen, ATEC_DEV_NUESTATS_CNF_STR_LEN, 0);
        strncat(pCnfStr, tmpStrBuf, ATEC_DEV_NUESTATS_CNF_STR_LEN-cnfStrLen-1);

        memset(tmpStrBuf, 0, 100);
        snprintf((char*)tmpStrBuf, 100, "\r\nTUESTATS:BLER,Total TX bytes,%d", pCmiCnf->phyStatus.totalTxBytes);
        cnfStrLen = strlen(pCnfStr);
        OsaCheck(cnfStrLen < ATEC_DEV_NUESTATS_CNF_STR_LEN, cnfStrLen, ATEC_DEV_NUESTATS_CNF_STR_LEN, 0);
        strncat(pCnfStr, tmpStrBuf, ATEC_DEV_NUESTATS_CNF_STR_LEN-cnfStrLen-1);

        ret = atcReply(reqHandle, AT_RC_RAW_INFO_CONTINUE, 0, pCnfStr);

        /* Print the 5 lines below */
        memset(pCnfStr, 0, ATEC_DEV_NUESTATS_CNF_STR_LEN);

        memset(tmpStrBuf, 0, 100);
        snprintf((char*)tmpStrBuf, 100, "\r\nTUESTATS:BLER,Total RX bytes,%d", pCmiCnf->phyStatus.totalRxBytes);
        cnfStrLen = strlen(pCnfStr);
        OsaCheck(cnfStrLen < ATEC_DEV_NUESTATS_CNF_STR_LEN, cnfStrLen, ATEC_DEV_NUESTATS_CNF_STR_LEN, 0);
        strncat(pCnfStr, tmpStrBuf, ATEC_DEV_NUESTATS_CNF_STR_LEN-cnfStrLen-1);

        memset(tmpStrBuf, 0, 100);
        snprintf((char*)tmpStrBuf, 100, "\r\nTUESTATS:BLER,Total TX blocks,%d", pCmiCnf->phyStatus.totalTxBlocks);
        cnfStrLen = strlen(pCnfStr);
        OsaCheck(cnfStrLen < ATEC_DEV_NUESTATS_CNF_STR_LEN, cnfStrLen, ATEC_DEV_NUESTATS_CNF_STR_LEN, 0);
        strncat(pCnfStr, tmpStrBuf, ATEC_DEV_NUESTATS_CNF_STR_LEN-cnfStrLen-1);

        memset(tmpStrBuf, 0, 100);
        snprintf((char*)tmpStrBuf, 100, "\r\nTUESTATS:BLER,Total RX blocks,%d", pCmiCnf->phyStatus.totalRxBlocks);
        cnfStrLen = strlen(pCnfStr);
        OsaCheck(cnfStrLen < ATEC_DEV_NUESTATS_CNF_STR_LEN, cnfStrLen, ATEC_DEV_NUESTATS_CNF_STR_LEN, 0);
        strncat(pCnfStr, tmpStrBuf, ATEC_DEV_NUESTATS_CNF_STR_LEN-cnfStrLen-1);

        memset(tmpStrBuf, 0, 100);
        snprintf((char*)tmpStrBuf, 100, "\r\nTUESTATS:BLER,Total RTX blocks,%d", pCmiCnf->phyStatus.retransTxBlocks);
        cnfStrLen = strlen(pCnfStr);
        OsaCheck(cnfStrLen < ATEC_DEV_NUESTATS_CNF_STR_LEN, cnfStrLen, ATEC_DEV_NUESTATS_CNF_STR_LEN, 0);
        strncat(pCnfStr, tmpStrBuf, ATEC_DEV_NUESTATS_CNF_STR_LEN-cnfStrLen-1);

        memset(tmpStrBuf, 0, 100);
        snprintf((char*)tmpStrBuf, 100, "\r\nTUESTATS:BLER,Total ACK/NACK RX,%d", pCmiCnf->phyStatus.retransRxBlocks);
        cnfStrLen = strlen(pCnfStr);
        OsaCheck(cnfStrLen < ATEC_DEV_NUESTATS_CNF_STR_LEN, cnfStrLen, ATEC_DEV_NUESTATS_CNF_STR_LEN, 0);
        strncat(pCnfStr, tmpStrBuf, ATEC_DEV_NUESTATS_CNF_STR_LEN-cnfStrLen-1);

        if (CMI_DEV_GET_NUESTATS_ALL == pCmiCnf->getStatusType)
        {
            ret = atcReply(reqHandle, AT_RC_RAW_INFO_CONTINUE, 0, pCnfStr);
        }
    }

    if (CMI_DEV_GET_NUESTATS_THP == pCmiCnf->getStatusType ||
        CMI_DEV_GET_NUESTATS_ALL == pCmiCnf->getStatusType)
    {
        /* Print the 4 lines below */
        memset(pCnfStr, 0, ATEC_DEV_NUESTATS_CNF_STR_LEN);

        memset(tmpStrBuf, 0, 100);
        snprintf((char*)tmpStrBuf, 100, "\r\nTUESTATS:THP,RLC UL,%d", pCmiCnf->l2Statis.rlcUlPduBytes*8/CMI_DEV_NUESTATS_THP_PERIOD_SECOND);
        cnfStrLen = strlen(pCnfStr);
        OsaCheck(cnfStrLen < ATEC_DEV_NUESTATS_CNF_STR_LEN, cnfStrLen, ATEC_DEV_NUESTATS_CNF_STR_LEN, 0);
        strncat(pCnfStr, tmpStrBuf, ATEC_DEV_NUESTATS_CNF_STR_LEN-cnfStrLen-1);

        memset(tmpStrBuf, 0, 100);
        snprintf((char*)tmpStrBuf, 100, "\r\nTUESTATS:THP,RLC DL,%d", pCmiCnf->l2Statis.rlcDlPduBytes*8/CMI_DEV_NUESTATS_THP_PERIOD_SECOND);
        cnfStrLen = strlen(pCnfStr);
        OsaCheck(cnfStrLen < ATEC_DEV_NUESTATS_CNF_STR_LEN, cnfStrLen, ATEC_DEV_NUESTATS_CNF_STR_LEN, 0);
        strncat(pCnfStr, tmpStrBuf, ATEC_DEV_NUESTATS_CNF_STR_LEN-cnfStrLen-1);

        memset(tmpStrBuf, 0, 100);
        snprintf((char*)tmpStrBuf, 100, "\r\nTUESTATS:THP,MAC UL,%d", pCmiCnf->l2Statis.macUlBytes*8/CMI_DEV_NUESTATS_THP_PERIOD_SECOND);
        cnfStrLen = strlen(pCnfStr);
        OsaCheck(cnfStrLen < ATEC_DEV_NUESTATS_CNF_STR_LEN, cnfStrLen, ATEC_DEV_NUESTATS_CNF_STR_LEN, 0);
        strncat(pCnfStr, tmpStrBuf, ATEC_DEV_NUESTATS_CNF_STR_LEN-cnfStrLen-1);

        memset(tmpStrBuf, 0, 100);
        snprintf((char*)tmpStrBuf, 100, "\r\nTUESTATS:THP,MAC DL,%d", pCmiCnf->l2Statis.macDlBytes*8/CMI_DEV_NUESTATS_THP_PERIOD_SECOND);
        cnfStrLen = strlen(pCnfStr);
        OsaCheck(cnfStrLen < ATEC_DEV_NUESTATS_CNF_STR_LEN, cnfStrLen, ATEC_DEV_NUESTATS_CNF_STR_LEN, 0);
        strncat(pCnfStr, tmpStrBuf, ATEC_DEV_NUESTATS_CNF_STR_LEN-cnfStrLen-1);

        if (CMI_DEV_GET_NUESTATS_ALL == pCmiCnf->getStatusType)
        {
            ret = atcReply(reqHandle, AT_RC_RAW_INFO_CONTINUE, 0, pCnfStr);
        }
    }

    ret = atcReply(reqHandle, AT_RC_OK, 0, pCnfStr);

    /* Free string memory*/
    OsaFreeMemory(&pCnfStr);

    return ret;

}

#endif

/******************************************************************************
 * refPsNPSMRGetCnf
 * Description: Process CMI cnf msg of AT+NPSMR=   get current psm mode
 * input: UINT16 primId;  //prim ID
 *        UINT16 reqHandle;   //req handler
          UINT16 rc;  //
 *        void *paras;
 * output: void
 * Comment:
******************************************************************************/
CmsRetId refPsNPSMRGetCnf(UINT16 reqHandle, UINT16 rc, void *paras)
{
    CmsRetId ret = CMS_FAIL;
    CmiMmGetPsmModeCnf *Conf = (CmiMmGetPsmModeCnf *)paras;
    CHAR atRspBuf[40] = {0};
    UINT8   n;
    UINT8   chanId = AT_GET_HANDLER_CHAN_ID(reqHandle);

    if (rc == CME_SUCC)
    {
        n = mwGetAtChanConfigItemValue(chanId, MID_WARE_AT_CHAN_ECPURC_HIB_RPT_CFG);

        /* The read command returns "+NPSMR:<n>" when <n> is 0,
           and return "+NPSMR:<n>,<mode>" when <n> is 1. */
        if (ATC_NPSMR_DISABLE == n)
        {
            sprintf(atRspBuf, "+NPSMR: 0");
        }
        else
        {
            sprintf(atRspBuf, "+NPSMR: 1,%d", Conf->psmMode);
        }

        ret = atcReply(reqHandle, AT_RC_OK, 0, atRspBuf);
    }
    else
    {
        ret = atcReply(reqHandle, AT_RC_CME_ERROR, rc, NULL);
    }

    return ret;

}

/******************************************************************************
 * refPsNPTWEDRXSetCnf
 * Description: Process CMI cnf msg of AT+NPTWEDRXS=   set PTW/eDRX param
 * input: UINT16 reqHandle;   //req handler
 *        UINT16 rc;  //
 *        void *paras;
 * output: void
 * Comment:
******************************************************************************/
CmsRetId refPsNPTWEDRXSetCnf(UINT16 reqHandle, UINT16 rc, void *paras)
{
    CmsRetId    ret = CMS_FAIL;

    if (rc == CME_SUCC)
    {
        ret = atcReply(reqHandle, AT_RC_OK, 0, NULL);
    }
    else
    {
        ret = atcReply(reqHandle, AT_RC_CME_ERROR, rc, NULL);
    }

    return ret;
}


/******************************************************************************
 * refPsNPTWEDRXGetCnf
 * Description: Process CMI cnf msg of AT+NPTWEDRXS?   get PTW/eDRX param
 * input: UINT16 reqHandle;   //req handler
 *        UINT16 rc;  //
 *        void *paras;
 * output: void
 * Comment:
******************************************************************************/
CmsRetId refPsNPTWEDRXGetCnf(UINT16 reqHandle, UINT16 rc, void *paras)
{
#define ATEC_NPTW_EDRX_GET_CNF_STR_LEN   64
    CmsRetId    ret = CMS_FAIL;
    CHAR        rspBuf[ATEC_NPTW_EDRX_GET_CNF_STR_LEN], tempbuf[ATEC_NPTW_EDRX_GET_CNF_STR_LEN];
    CmiMmGetRequestedEdrxParmCnf *pPtwEdrxConf = (CmiMmGetRequestedEdrxParmCnf *)paras;

    if (rc == CME_SUCC)
    {
        memset(rspBuf, 0, sizeof(rspBuf));

        /* AT+NPTWEDRXS?, return:  +NPTWEDRXS: <AcT-type>,<Requested_Paging_time_window>,<Requested_eDRX_value>  */

        snprintf(rspBuf, ATEC_NPTW_EDRX_GET_CNF_STR_LEN, "+NPTWEDRXS: %d", pPtwEdrxConf->actType);

        memset(tempbuf, 0, sizeof(tempbuf));

        /* <Requested_Paging_time_window>: string type; half a byte in a 4 bit format */
        atByteToBitString((UINT8 *)tempbuf, pPtwEdrxConf->reqPtwValue, 4);
        strcat(rspBuf, ",\"");
        strcat(rspBuf, tempbuf);
        strcat(rspBuf, "\"");

        memset(tempbuf, 0, sizeof(tempbuf));

        /* <Requested_eDRX_value>: string type; half a byte in a 4 bit format */
        atByteToBitString((UINT8 *)tempbuf, pPtwEdrxConf->reqEdrxValue, 4);
        strcat(rspBuf, ",\"");
        strcat(rspBuf, tempbuf);
        strcat(rspBuf, "\"");

        ret = atcReply(reqHandle, AT_RC_OK, 0, rspBuf);
    }
    else
    {
        ret = atcReply(reqHandle, AT_RC_CME_ERROR, rc, NULL);
    }

    return ret;
}



/****************************************************************************************
*  Process CI ind msg of +NPSMR
*
****************************************************************************************/
CmsRetId refPsNPSMRInd(UINT32 chanId, void *paras)
{
    CmsRetId ret = CMS_RET_SUCC;
    CHAR    indBuf[ATEC_IND_RESP_32_STR_LEN] = {0};
    UINT32  rptMode = mwGetAtChanConfigItemValue(chanId, MID_WARE_AT_CHAN_ECPURC_HIB_RPT_CFG);
    CmiMmPsmChangeInd *pCmiPsmChangeInd = (CmiMmPsmChangeInd *)paras;

    if (ATC_NPSMR_ENABLE == rptMode)
    {
        memset(indBuf, 0, sizeof(indBuf));
        /*
             * +NPSMR: <indicates the power mode of MT>
            */
        snprintf(indBuf, ATEC_IND_RESP_32_STR_LEN, "+NPSMR:%d", pCmiPsmChangeInd->psmMode);

        ret = atcURC(chanId, indBuf);
    }

    return ret;
}

/****************************************************************************************
*  Process CI ind msg CMI_DEV_ERRC_EXIT_DEACT_IND
*
****************************************************************************************/
CmsRetId refPsExitDeactInd(UINT32 chanId)
{
    CmsRetId    ret = CMS_RET_SUCC;
    CHAR        indBuf[ATEC_IND_RESP_32_STR_LEN] = {0};
    UINT32      rptMode = mwGetAtChanConfigItemValue(chanId, MID_WARE_AT_CHAN_ECPURC_HIB_RPT_CFG);

//	uniLogFlushOut(0);
//	ECOMM_TRACE(UNILOG_PLA_APP, refPsExitDeactInd_1, P_WARNING, 2, "psmr-%d,%d", rptMode, slpManAPPGetAONFlag1());

    if ((ATC_NPSMR_ENABLE == rptMode) && (TRUE == slpManAPPGetAONFlag1()))
    {
        memset(indBuf, 0, sizeof(indBuf));
        /* Exit from deactive state,report NPSMR: 0 */
#ifndef CUSTOMER_DAHUA        
        snprintf(indBuf, ATEC_IND_RESP_32_STR_LEN, "+NPSMR: 0");
        ret = atcURC(chanId, indBuf);
#endif        
    }

    slpManAPPSetAONFlag1(FALSE);

    return ret;
}


/****************************************************************************************
*  Process CI ind msg of +NPTWEDRXP
*
****************************************************************************************/
CmsRetId refPsNPTWEDRXPInd(UINT32 chanId, void *paras)
{
    CmsRetId    ret = CMS_RET_SUCC;
    CHAR        tmpStrBuf[20] = {0};
    BOOL        reqEdrxPrint = FALSE, reqPtwPrint = FALSE;
    CHAR        indBuf[ATEC_IND_RESP_128_STR_LEN] = {0};

    UINT32  rptMode = mwGetAtChanConfigItemValue(chanId, MID_WARE_AT_CHAN_PTW_EDRX_RPT_CFG);

    CmiMmEdrxDynParmInd *pCmiCedrxInd = (CmiMmEdrxDynParmInd *)paras;

    if (ATC_NPTWEDRXS_ENABLE == rptMode)
    {
        memset(indBuf, 0, sizeof(indBuf));
        /* +NPTWEDRXP: <AcT-type>[,<Requested_Paging_time_window>[,<Requested_eDRX_value>[,<NW_provided_eDRX_value>[,<Paging_time_window>]]]] */
        snprintf(indBuf, ATEC_IND_RESP_128_STR_LEN, "+NPTWEDRXP: %d", pCmiCedrxInd->actType);

        if (pCmiCedrxInd->reqPtwPresent)
        {
            memset(tmpStrBuf, 0, sizeof(tmpStrBuf));
            atByteToBitString((UINT8 *)tmpStrBuf, pCmiCedrxInd->reqPtwValue, 4);
            strcat(indBuf, ",\"");
            strcat(indBuf, tmpStrBuf);
            strcat(indBuf, "\"");

            reqPtwPrint = TRUE;
        }

        if (pCmiCedrxInd->reqEdrxPresent)
        {
            if (reqPtwPrint == FALSE)
            {
                strcat(indBuf, ",");
                reqPtwPrint = TRUE;
            }
            memset(tmpStrBuf, 0, sizeof(tmpStrBuf));
            atByteToBitString((UINT8 *)tmpStrBuf, pCmiCedrxInd->reqEdrxValue, 4);
            strcat(indBuf, ",\"");
            strcat(indBuf, tmpStrBuf);
            strcat(indBuf, "\"");

            reqEdrxPrint = TRUE;
        }

        if (pCmiCedrxInd->nwEdrxPresent)
        {
            if (reqEdrxPrint == FALSE)
            {
                strcat(indBuf, ",");
                reqEdrxPrint = TRUE;
            }
            memset(tmpStrBuf, 0, sizeof(tmpStrBuf));
            atByteToBitString((UINT8 *)tmpStrBuf, pCmiCedrxInd->nwEdrxValue, 4);
            strcat(indBuf, ",\"");
            strcat(indBuf, tmpStrBuf);
            strcat(indBuf, "\"");

            memset(tmpStrBuf, 0, sizeof(tmpStrBuf));
            atByteToBitString((UINT8 *)tmpStrBuf, pCmiCedrxInd->nwPtw, 4);
            strcat(indBuf, ",\"");
            strcat(indBuf, tmpStrBuf);
            strcat(indBuf, "\"");
        }

        OsaCheck(strlen(indBuf) < ATEC_IND_RESP_128_STR_LEN, strlen(indBuf), ATEC_IND_RESP_128_STR_LEN, 0);

        ret = atcURC(chanId, indBuf);
    }

    return ret;
}


/******************************************************************************
 * atSimNCCIDGetConf
 * Description: Process CMI cnf msg of AT+NCCID
 * input: UINT16 primId;  //prim ID
 *        UINT16 reqHandle;   //req handler
          UINT16 rc;  //
 *        void *paras;
 * output: void
 * Comment:
******************************************************************************/
CmsRetId simQCCIDGetCnf(UINT16 reqHandle, UINT16 rc, void *paras)
{
    CmsRetId ret = CMS_FAIL;
    CHAR RspBuf[32], tempBuf[22];
    CmiSimGetIccIdCnf *Conf = (CmiSimGetIccIdCnf *)paras;

    memset(RspBuf, 0, sizeof(RspBuf));
    memset(RspBuf, 0, sizeof(tempBuf));

    if(rc == CME_SUCC)
    {
#if 0
        sprintf((char*)RspBuf, "+QCCID: ");
#else
		sprintf((char*)RspBuf, "+CCID: ");
#endif
        memcpy(tempBuf, Conf->iccidStr.data, CMI_SIM_ICCID_LEN);
        tempBuf[CMI_SIM_ICCID_LEN] = '\0';
        strcat((char *)RspBuf,(char *)tempBuf);
        ret = atcReply(reqHandle, AT_RC_OK, 0, (char*)RspBuf);
    }
    else
    {
        ret = atcReply(reqHandle, AT_RC_CME_ERROR, rc, NULL);
    }
    return ret;
}


/******************************************************************************
 * refPsNEARFCNSetCnf
 * Description: Process CMI cnf msg of AT+NEARFCN=
 * input: UINT16 primId;  //prim ID
 *        UINT16 reqHandle;   //req handler
          UINT16 rc;  //
 *        void *paras;
 * output: void
 * Comment:
******************************************************************************/
CmsRetId refPsNEARFCNSetCnf(UINT16 reqHandle, UINT16 rc, void *paras)
{
    CmsRetId ret = CMS_FAIL;

    if(rc == CME_SUCC)
    {
        ret = atcReply(reqHandle, AT_RC_OK, 0, NULL);
    }
    else
    {
        ret = atcReply(reqHandle, AT_RC_CME_ERROR, rc, NULL);
    }
    return ret;
}

/******************************************************************************
 * atSimNPINSetConf
 * Description: Process CMI cnf msg of AT+NPIN
 * input: UINT16 primId;  //prim ID
 *        UINT16 reqHandle;  //req handler
          UINT16 rc;  //
 *        void *paras;
 * output: void
 * Comment:
******************************************************************************/
CmsRetId simNPINSetCnf(UINT16 reqHandle, UINT16 rc, void *paras)
{
    CmsRetId ret = CMS_FAIL;
    UINT8 chanId  = AT_GET_HANDLER_CHAN_ID(reqHandle);
    CHAR indBuf[ATEC_IND_RESP_32_STR_LEN] = {0};
    CmiSimOperatePinCnf *pOperatePinCnf = (CmiSimOperatePinCnf *)paras;

    /*
    * response 'OK' for the command excuted
    */
    ret = atcReply(reqHandle, AT_RC_OK, 0, NULL);

    /*
    * process the PIN operation result and send URC
    */
    switch (rc)
    {
    #if FEATURE_SLM130F_BC28F_ENABLE 
		case CME_SUCC:
			snprintf(indBuf, ATEC_IND_RESP_32_STR_LEN, "+NPIN:  %s", "OK");
			break;
		
		case CME_SIM_PIN_DISABLED:
			snprintf(indBuf, ATEC_IND_RESP_32_STR_LEN, "+NPIN:  %s", "ERROR PIN disabled");
			break;
		
		case CME_SIM_PIN_ALREADY_ENABLED:
			snprintf(indBuf, ATEC_IND_RESP_32_STR_LEN, "+NPIN:  %s", "PIN already enabled");
			break;
		
		case CME_SIM_PIN_BLOCKED:
			snprintf(indBuf, ATEC_IND_RESP_32_STR_LEN, "+NPIN:  %s", "ERROR PIN blocked");
			break;
		
		case CME_INCORRECT_PASSWORD:
		case CME_SIM_PUK_REQ:
			snprintf(indBuf, ATEC_IND_RESP_32_STR_LEN, "+NPIN:  %s (%d)", "ERROR wrong PIN",pOperatePinCnf->remianRetries);
			break;
		
		case CME_SIM_PIN_WRONG_FORMAT:
			snprintf(indBuf, ATEC_IND_RESP_32_STR_LEN, "+NPIN:  %s", "ERROR wrong format");
			break;
		
		default:
			snprintf(indBuf, ATEC_IND_RESP_32_STR_LEN, "+NPIN:  %s", "ERROR");
			break;
	#else
        case CME_SUCC:
            snprintf(indBuf, ATEC_IND_RESP_32_STR_LEN, "+NPIN: %s", "OK");
            break;

        case CME_SIM_PIN_DISABLED:
            snprintf(indBuf, ATEC_IND_RESP_32_STR_LEN, "+NPIN: %s", "ERROR PIN disabled");
            break;

        case CME_SIM_PIN_ALREADY_ENABLED:
            snprintf(indBuf, ATEC_IND_RESP_32_STR_LEN, "+NPIN: %s", "PIN already enabled");
            break;

        case CME_SIM_PIN_BLOCKED:
            snprintf(indBuf, ATEC_IND_RESP_32_STR_LEN, "+NPIN: %s", "ERROR PIN blocked");
            break;

        case CME_INCORRECT_PASSWORD:
        case CME_SIM_PUK_REQ:
            snprintf(indBuf, ATEC_IND_RESP_32_STR_LEN, "+NPIN: %s (%d)", "ERROR wrong PIN",pOperatePinCnf->remianRetries);
            break;

        case CME_SIM_PIN_WRONG_FORMAT:
            snprintf(indBuf, ATEC_IND_RESP_32_STR_LEN, "+NPIN: %s", "ERROR wrong format");
            break;

        default:
            snprintf(indBuf, ATEC_IND_RESP_32_STR_LEN, "+NPIN: %s", "ERROR");
            break;	
	#endif

    }

    ret = atcURC(chanId, indBuf);
    return ret;
}

/******************************************************************************
 * refPsECOWERCLASSSetCnf
 * Description: Process CMI cnf msg of AT+NPOWERCLASS=<band>,<power class>
 * input: UINT16 primId;  //prim ID
 *        UINT16 reqHandle;   //req handler
          UINT16 rc;  //
 *        void *paras;
 * output: void
 * Comment:
******************************************************************************/
CmsRetId refPsECOWERCLASSSetCnf(UINT16 reqHandle, UINT16 rc, void *paras)
{
    CmsRetId ret = CMS_FAIL;

    if (rc == CME_SUCC)
    {
        ret = atcReply(reqHandle, AT_RC_OK, 0, NULL);
    }
    else
    {
        ret = atcReply(reqHandle, AT_RC_CME_ERROR, rc, NULL);
    }
    return ret;
}


/******************************************************************************
 * refPsECPOWERCLASSGetCapaCnf
 * Description: Process CMI cnf msg of AT+NPOWERCLASS=?
 * input: UINT16 primId;  //prim ID
 *        UINT16 reqHandle;   //req handler
          UINT16 rc;  //
 *        void *paras;
 * output: void
 * Comment:
******************************************************************************/
CmsRetId refPsECPOWERCLASSGetCapaCnf(UINT16 reqHandle, UINT16 rc, void *paras)
{
    CmsRetId    ret = CMS_FAIL;
    UINT8       tmpIdx = 0;
    UINT16      rspStrLen = 0;
    CHAR        tmpStrBuf[30] = {0};
    CHAR       *pResponse = PNULL;
    CmiDevGetPowerClassCapaCnf *getPowerClassConf = (CmiDevGetPowerClassCapaCnf *)paras;
    BOOL        bPowerClass3Support = FALSE;
    BOOL        bPowerClass5Support = FALSE;
    BOOL        bPowerClass6Support = FALSE;

    if (rc == CME_SUCC)
    {
        pResponse = (CHAR *)GosAllocZeroMemory(30 * (getPowerClassConf->numOfBand));
        GosCheck(pResponse != PNULL, pResponse, 0, 0);

        for (tmpIdx = 0; tmpIdx < getPowerClassConf->numOfBand && tmpIdx < CMI_DEV_SUPPORT_MAX_BAND_NUM; tmpIdx++)
        {
            memset(tmpStrBuf, 0, 30);

            if (tmpIdx == 0)
            {
                snprintf(tmpStrBuf, 30, "+NPOWERCLASS:(%d", getPowerClassConf->band[tmpIdx]);
            }
            else
            {
                snprintf(tmpStrBuf, 30, ",%d", getPowerClassConf->band[tmpIdx]);
            }

            rspStrLen = strlen(pResponse);
            OsaCheck(rspStrLen < 30 * (getPowerClassConf->numOfBand), rspStrLen, 30 * (getPowerClassConf->numOfBand), getPowerClassConf->numOfBand);
            strncat(pResponse, tmpStrBuf, strlen(tmpStrBuf));
            memset(tmpStrBuf, 0, 20);

            /*
            #define UE_POWER_CLASS_3_BIT_OFFSET                  (1 << 0)
            #define UE_POWER_CLASS_5_BIT_OFFSET                  (1 << 1)
            #define UE_POWER_CLASS_6_BIT_OFFSET                  (1 << 2)
            */
            if (0x01 == getPowerClassConf->powerClass[tmpIdx] & 0x07)
            {
                bPowerClass3Support = TRUE;
            }
            else if (0x02 == getPowerClassConf->powerClass[tmpIdx] & 0x07)
            {
                bPowerClass5Support = TRUE;
            }
            else if (0x03 == getPowerClassConf->powerClass[tmpIdx] & 0x07)
            {
                bPowerClass3Support = TRUE;
                bPowerClass5Support = TRUE;
            }
            else if (0x04 == getPowerClassConf->powerClass[tmpIdx] & 0x07)
            {
                bPowerClass6Support = TRUE;
            }
            else if (0x05 == getPowerClassConf->powerClass[tmpIdx] & 0x07)
            {
                bPowerClass3Support = TRUE;
                bPowerClass6Support = TRUE;
            }
            else if (0x06 == getPowerClassConf->powerClass[tmpIdx] & 0x07)
            {
                bPowerClass5Support = TRUE;
                bPowerClass6Support = TRUE;
            }
            else if (0x07 == getPowerClassConf->powerClass[tmpIdx] & 0x07)
            {
                bPowerClass3Support = TRUE;
                bPowerClass5Support = TRUE;
                bPowerClass6Support = TRUE;
            }
        }

        if (bPowerClass3Support == TRUE &&
            bPowerClass5Support == TRUE &&
            bPowerClass6Support == TRUE)
        {
            snprintf(tmpStrBuf, ATEC_IND_RESP_128_STR_LEN, "),(3,5,6)");
        }
        else if (bPowerClass3Support == TRUE &&
                 bPowerClass5Support == TRUE)
        {
            snprintf(tmpStrBuf, ATEC_IND_RESP_128_STR_LEN, "),(3,5)");
        }
        else if (bPowerClass3Support == TRUE &&
                 bPowerClass6Support == TRUE)
        {
            snprintf(tmpStrBuf, ATEC_IND_RESP_128_STR_LEN, "),(3,6)");
        }
        else if (bPowerClass5Support == TRUE &&
                 bPowerClass6Support == TRUE)
        {
            snprintf(tmpStrBuf, ATEC_IND_RESP_128_STR_LEN, "),(5,6)");
        }
        else if (bPowerClass3Support == TRUE)
        {
            snprintf(tmpStrBuf, ATEC_IND_RESP_128_STR_LEN, "),(3)");
        }
        else if (bPowerClass3Support == TRUE)
        {
            snprintf(tmpStrBuf, ATEC_IND_RESP_128_STR_LEN, "),(3)");
        }
        else if (bPowerClass5Support == TRUE)
        {
            snprintf(tmpStrBuf, ATEC_IND_RESP_128_STR_LEN, "),(5)");
        }
        else if (bPowerClass6Support == TRUE)
        {
            snprintf(tmpStrBuf, ATEC_IND_RESP_128_STR_LEN, "),(6)");
        }

        rspStrLen = strlen(pResponse);
        OsaCheck(rspStrLen < 30 * (getPowerClassConf->numOfBand), rspStrLen, 30 * (getPowerClassConf->numOfBand), getPowerClassConf->numOfBand);
        strncat(pResponse, tmpStrBuf, strlen(tmpStrBuf));
        ret = atcReply(reqHandle, AT_RC_OK, 0, (char*)pResponse);
    }
    else
    {
        ret = atcReply(reqHandle, AT_RC_CME_ERROR, rc, NULL);
    }

    return ret;
}


/******************************************************************************
 * refPsECPOWERCLASSGetCnf
 * Description: Process CMI cnf msg of AT+NPOWERCLASS?
 * input: UINT16 primId;  //prim ID
 *        UINT16 reqHandle;   //req handler
          UINT16 rc;  //
 *        void *paras;
 * output: void
 * Comment:
******************************************************************************/
CmsRetId refPsECPOWERCLASSGetCnf(UINT16 reqHandle, UINT16 rc, void *paras)
{
    CmsRetId    ret = CMS_FAIL;
    UINT8       tmpIdx = 0;
    UINT16      rspStrLen = 0;
    CHAR        tmpStrBuf[30] = {0};
    CHAR       *pResponse = PNULL;
    CmiDevGetPowerClassCnf  *pGetPowerClass = (CmiDevGetPowerClassCnf *)paras;

    if (rc == CME_SUCC)
    {
        pResponse = (CHAR *)GosAllocZeroMemory(20 * (pGetPowerClass->numOfBand));
        GosCheck(pResponse != PNULL, pResponse, 0, 0);

        for (tmpIdx = 0; tmpIdx < pGetPowerClass->numOfBand; tmpIdx++)
        {
            if (tmpIdx == 0)
            {
                snprintf(tmpStrBuf, 30, "+NPOWERCLASS:%d,%d", pGetPowerClass->band[tmpIdx], pGetPowerClass->powerClass[tmpIdx]);
            }
            else
            {
                snprintf(tmpStrBuf, 30, "\r\n+NPOWERCLASS:%d,%d", pGetPowerClass->band[tmpIdx], pGetPowerClass->powerClass[tmpIdx]);
            }

            rspStrLen = strlen(pResponse);
            OsaCheck(rspStrLen < 20 * (pGetPowerClass->numOfBand), rspStrLen, 20 * (pGetPowerClass->numOfBand), pGetPowerClass->numOfBand);
            strncat(pResponse, tmpStrBuf, strlen(tmpStrBuf));
            memset(tmpStrBuf, 0, 30);
        }

        ret = atcReply(reqHandle, AT_RC_OK, 0, (char*)pResponse);
        GosFreeMemory(&pResponse);
    }
    else
    {
        ret = atcReply(reqHandle, AT_RC_CME_ERROR, rc, NULL);
    }

    return ret;
}

/******************************************************************************
 * simNUICCSetCnf
 * Description: Process CMI cnf msg of AT+NUICC
 * input: UINT16 primId;  //prim ID
 *        UINT16 reqHandle;   //req handler
          UINT16 rc;  //
 *        void *paras;
 * output: void
 * Comment:
******************************************************************************/
CmsRetId simNUICCSetCnf(UINT16 reqHandle, UINT16 rc, void *paras)
{
    CmsRetId ret = CMS_FAIL;

    if(rc == CME_SUCC)
    {
        ret = atcReply(reqHandle, AT_RC_OK, 0, NULL);
    }
    else
    {
        ret = atcReply(reqHandle, AT_RC_CME_ERROR, rc, NULL);
    }
    return ret;
}

/****************************************************************************************
*  Process CI ind msg for +NUSIM:PIN/PUK REQUIRED
*
****************************************************************************************/
CmsRetId refPsSIMPINInd(UINT32 chanId, void *paras)
{
    CmsRetId    ret = CMS_RET_SUCC;
    CHAR        indBuf[32], tempBuf[32];
    CmiSimUiccPinStateInd *Ind = (CmiSimUiccPinStateInd *)paras;

    memset(indBuf, 0, sizeof(indBuf));
    memset(tempBuf, 0, sizeof(tempBuf));
	#if FEATURE_SLM130F_BC28F_ENABLE
		sprintf((char *)indBuf, "+NUSIM:  ");
	#else
		sprintf((char *)indBuf, "+NUSIM: ");
	#endif
    

    switch(Ind->uiccPinState)
    {
        case CMI_SIM_PIN_STATE_PIN1_REQUIRED:
        case CMI_SIM_PIN_STATE_UNIVERSALPIN_REQUIRED:
            sprintf((char*)tempBuf, "PIN REQUIRED");
            break;

        case CMI_SIM_PIN_STATE_UNBLOCK_PIN1_REQUIRED:
        case CMI_SIM_PIN_STATE_UNBLOCK_UNIVERSALPIN_REQUIRED:
            sprintf((char*)tempBuf, "PUK REQUIRED");
            break;

        case CMI_SIM_PIN_STATE_UNBLOCK_PIN1_BLOCKED:
        case CMI_SIM_PIN_STATE_UNBLOCK_UNIVERSALPIN_BLOCKED:
            sprintf((char*)tempBuf, "PUK BLOCKED");
            break;

        default:
            return ret;
    }
    strcat((char *)indBuf,(char *)tempBuf);
    ret = atcURC(chanId, (char*)indBuf);

    return ret;
}


CmsRetId Bc26QCGDEFCONTGetCnf(UINT16 reqHandle, UINT16 rc, void *paras)
{
    CmsRetId ret = CMS_FAIL;
    CHAR rspStrBuf[ATEC_IND_RESP_128_STR_LEN] = {0};    //128 bytes
    CHAR tempBuf[CMI_PS_MAX_APN_LEN+1] = {0}; //65 bytes


    CmiPsGetAttachedBearerCtxCnf *pCmiCnf = (CmiPsGetAttachedBearerCtxCnf *)paras;

    if (rc == CME_SUCC)
    {
        /*
         * +QCGDEFCONT: <pdnType>,<apnStr>,<authUserName,authPassword>>
        */
        /*
        snprintf(rspStrBuf, ATEC_IND_RESP_128_STR_LEN, "+ECATTBEARER: %d,%d", pCmiCnf->attBearCtxParam.pdnType, pCmiCnf->attBearCtxParam.eitf);

        if (pCmiCnf->attBearCtxParam.apnLength > 0)
        {
            OsaDebugBegin(pCmiCnf->attBearCtxParam.apnLength <= CMI_PS_MAX_APN_LEN, pCmiCnf->attBearCtxParam.apnLength, CMI_PS_MAX_APN_LEN, 0);
            OsaDebugEnd();

            snprintf(tempBuf, CMI_PS_MAX_APN_LEN+1, "%s", pCmiCnf->attBearCtxParam.apnStr);

            snprintf(rspStrBuf, ATEC_IND_RESP_128_STR_LEN, "+ECATTBEARER: %d,%d,\"%s\",%d,%d,%d,%d,%d,\"%s\",\"%s\"",
                     pCmiCnf->attBearCtxParam.pdnType, pCmiCnf->attBearCtxParam.eitf, tempBuf,
                     pCmiCnf->attBearCtxParam.ipv4AlloType, pCmiCnf->attBearCtxParam.NSLPI,
                     pCmiCnf->attBearCtxParam.ipv4MtuDisByNas, pCmiCnf->attBearCtxParam.nonIpMtuDisByNas,
                     pCmiCnf->attBearCtxParam.authProtocol,pCmiCnf->attBearCtxParam.authUserName,pCmiCnf->attBearCtxParam.authPassword);
        }
        else    //no APN
        {
            snprintf(rspStrBuf, ATEC_IND_RESP_128_STR_LEN, "+ECATTBEARER: %d,%d,,%d,%d,%d,%d,%d,\"%s\",\"%s\"",
                     pCmiCnf->attBearCtxParam.pdnType, pCmiCnf->attBearCtxParam.eitf,
                     pCmiCnf->attBearCtxParam.ipv4AlloType, pCmiCnf->attBearCtxParam.NSLPI,
                     pCmiCnf->attBearCtxParam.ipv4MtuDisByNas, pCmiCnf->attBearCtxParam.nonIpMtuDisByNas,
                     pCmiCnf->attBearCtxParam.authProtocol,pCmiCnf->attBearCtxParam.authUserName,pCmiCnf->attBearCtxParam.authPassword);
        }
	*/
		CHAR pdnType[10]={0};
		switch (pCmiCnf->attBearCtxParam.pdnType)
		{
			case 1:
			{
				//snprintf(pdnType,10,"IPV4");
				snprintf(pdnType,10,"IP");
				break;
			}
			case 2:
			{
				snprintf(pdnType,10,"IPV6");
				break;
			}			
			case 3:
			{
				snprintf(pdnType,10,"IPV4V6");
				break;
			}
			case 4:
            case 5:    
			{
				snprintf(pdnType,10,"Non-IP");
				break;
			}
			default:
			{
				break;
			}
		}
#ifdef FEATURE_BC260Y_AT_ENABLE 
		if(strlen(pCmiCnf->attBearCtxParam.authUserName) != NULL && strlen(pCmiCnf->attBearCtxParam.authPassword) != NULL)
		snprintf(rspStrBuf,128,"+QCGDEFCONT:\"%s\",\"%s\",\"%s\",\"%s\"",pdnType,pCmiCnf->attBearCtxParam.apnStr,pCmiCnf->attBearCtxParam.authUserName,pCmiCnf->attBearCtxParam.authPassword);
		else if(strlen(pCmiCnf->attBearCtxParam.authUserName) == NULL && strlen(pCmiCnf->attBearCtxParam.authPassword) == NULL)
		snprintf(rspStrBuf,128,"+QCGDEFCONT:\"%s\",\"%s\",%s,%s",pdnType,pCmiCnf->attBearCtxParam.apnStr,pCmiCnf->attBearCtxParam.authUserName,pCmiCnf->attBearCtxParam.authPassword);
#else
        snprintf(rspStrBuf,128,"+QCGDEFCONT: \"%s\"",pdnType);
#endif
        ret = atcReply(reqHandle, AT_RC_OK, 0, rspStrBuf);
    }
    else
    {
        ret = atcReply(reqHandle, AT_RC_CME_ERROR, rc, NULL);
    }

    return ret;
}
CmsRetId Bc26QCGDEFCONTSetCnf(UINT16 reqHandle, UINT16 rc, void *paras)
{
    CmsRetId ret = CMS_FAIL;
    if(rc == CME_SUCC)
    {
        ret = atcReply(reqHandle, AT_RC_OK, 0, NULL);
    }
    else
    {
        ret = atcReply(reqHandle, AT_RC_CME_ERROR, rc, NULL);
    }
    return ret;
}

CmsRetId Bc26CiotfreqGetCnf(UINT16 reqHandle, UINT16 rc, void *paras)
{
    CmsRetId ret = CMS_FAIL;
    CHAR rspStrBuf[ATEC_IND_RESP_128_STR_LEN] = {0};
    CHAR tempBuf[40] = {0};
    CmiDevGetCiotFreqCnf *pCmiCnf = (CmiDevGetCiotFreqCnf *)paras;
    UINT32  rspStrLen = 0, tmpIdx = 0;

    if (rc == CME_SUCC)
    {
        if (pCmiCnf->mode == CMI_DEV_NO_FREQ_INFO)
        {
            /* Only return OK */
            ret = atcReply(reqHandle, AT_RC_OK, 0, NULL);
        }
        else if (pCmiCnf->mode == CMI_DEV_PREFER_FREQ_INFO)
        {
#ifdef   FEATURE_BC260Y_AT_ENABLE       
            snprintf(rspStrBuf, ATEC_IND_RESP_128_STR_LEN, "+QLOCKF: 2");
#else
            snprintf(rspStrBuf, ATEC_IND_RESP_128_STR_LEN, "+QLOCKF: 1");
#endif
            for (tmpIdx = 0; tmpIdx < pCmiCnf->arfcnNum && tmpIdx < CMI_DEV_SUPPORT_MAX_FREQ_NUM; tmpIdx++)
            {
                memset(tempBuf, 0, sizeof(tempBuf));
                snprintf(tempBuf, 10, ",%d", pCmiCnf->arfcnList[tmpIdx]);

                rspStrLen = strlen(rspStrBuf);

                if (rspStrLen < ATEC_IND_RESP_128_STR_LEN-1)
                {
                    strncat(rspStrBuf, tempBuf, ATEC_IND_RESP_128_STR_LEN-rspStrLen-1);
                }
            }
            ret = atcReply(reqHandle, AT_RC_OK, 0, (char*)rspStrBuf);
        }
        else if (pCmiCnf->mode == CMI_DEV_CELL_LOCK_INFO)
        {
#ifdef   FEATURE_BC260Y_AT_ENABLE 
           if (pCmiCnf->cellPresent)
            {
                snprintf(rspStrBuf, ATEC_IND_RESP_128_STR_LEN, "+QLOCKF: 1,%d,%d", pCmiCnf->lockedArfcn, pCmiCnf->phyCellId);
            }
            else
            {
                snprintf(rspStrBuf, ATEC_IND_RESP_128_STR_LEN, "+QLOCKF: 1,%d", pCmiCnf->lockedArfcn);
            }
#else
            if (pCmiCnf->cellPresent)
            {
                snprintf(rspStrBuf, ATEC_IND_RESP_128_STR_LEN, "+QLOCKF: 2,%d,%d", pCmiCnf->lockedArfcn, pCmiCnf->phyCellId);
            }
            else
            {
                snprintf(rspStrBuf, ATEC_IND_RESP_128_STR_LEN, "+QLOCKF: 2,%d", pCmiCnf->lockedArfcn);
            }
#endif
            ret = atcReply(reqHandle, AT_RC_OK, 0, (char*)rspStrBuf);
        }
        else if (pCmiCnf->mode == CMI_DEV_PREFER_FREQ_CELL_LOCK)
        {
#ifdef FEATURE_BC260Y_AT_ENABLE
            
            if (pCmiCnf->cellPresent)
            {
                snprintf(tempBuf, 40, "+QLOCKF: 1,%d,%d", pCmiCnf->lockedArfcn, pCmiCnf->phyCellId);
            }
            else
            {
                snprintf(tempBuf, 40, "+QLOCKF: 1,%d", pCmiCnf->lockedArfcn);
            }
            
            rspStrLen = strlen(tempBuf);

            if (rspStrLen < ATEC_IND_RESP_128_STR_LEN-1)
            {
                strncat(rspStrBuf, tempBuf, ATEC_IND_RESP_128_STR_LEN-rspStrLen-1);
            }

            strncat(rspStrBuf, "\r\n+QLOCKF: 2",strlen("\r\n+QLOCKF: 2"));
            
            memset(tempBuf, 0, sizeof(tempBuf));
            for (tmpIdx = 0; tmpIdx < pCmiCnf->arfcnNum && tmpIdx < CMI_DEV_SUPPORT_MAX_FREQ_NUM; tmpIdx++)
            {
                memset(tempBuf, 0, sizeof(tempBuf));
                snprintf(tempBuf, 10, ",%d", pCmiCnf->arfcnList[tmpIdx]);

                rspStrLen = strlen(rspStrBuf);

                if (rspStrLen < ATEC_IND_RESP_128_STR_LEN-1)
                {
                    strncat(rspStrBuf, tempBuf, ATEC_IND_RESP_128_STR_LEN-rspStrLen-1);
                }
            }
            
#else        
            snprintf(rspStrBuf, ATEC_IND_RESP_128_STR_LEN, "+QLOCKF: 1");

            for (tmpIdx = 0; tmpIdx < pCmiCnf->arfcnNum && tmpIdx < CMI_DEV_SUPPORT_MAX_FREQ_NUM; tmpIdx++)
            {
                memset(tempBuf, 0, sizeof(tempBuf));
                snprintf(tempBuf, 10, ",%d", pCmiCnf->arfcnList[tmpIdx]);

                rspStrLen = strlen(rspStrBuf);

                if (rspStrLen < ATEC_IND_RESP_128_STR_LEN-1)
                {
                    strncat(rspStrBuf, tempBuf, ATEC_IND_RESP_128_STR_LEN-rspStrLen-1);
                }
            }

            memset(tempBuf, 0, sizeof(tempBuf));

            if (pCmiCnf->cellPresent)
            {
                snprintf(tempBuf, 40, "\r\n\r\n+QLOCKF: 2,%d,%d", pCmiCnf->lockedArfcn, pCmiCnf->phyCellId);
            }
            else
            {
                snprintf(tempBuf, 40, "\r\n\r\n+QLOCKF: 2,%d", pCmiCnf->lockedArfcn);
            }

            rspStrLen = strlen(rspStrBuf);

            if (rspStrLen < ATEC_IND_RESP_128_STR_LEN-1)
            {
                strncat(rspStrBuf, tempBuf, ATEC_IND_RESP_128_STR_LEN-rspStrLen-1);
            }
#endif
            ret = atcReply(reqHandle, AT_RC_OK, 0, (char*)rspStrBuf);
        }
    }
    else
    {
        ret = atcReply(reqHandle, AT_RC_CME_ERROR, rc, NULL);
    }

    return ret;
}
CmsRetId Bc26CiotfreqSetCnf(UINT16 reqHandle, UINT16 rc, void *paras)
{
    CmsRetId ret = CMS_FAIL;

    if(rc == CME_SUCC)
    {
        ret = atcReply(reqHandle, AT_RC_OK, 0, NULL);
    }
    else
    {
        ret = atcReply(reqHandle, AT_RC_CME_ERROR, rc, NULL);
    }
    return ret;
}

CmsRetId Bc26ECPSMRCnf(UINT16 reqHandle, UINT16 rc, void *paras)
{
    CmsRetId ret = CMS_FAIL;
    CmiMmGetPsmModeCnf *Conf = (CmiMmGetPsmModeCnf *)paras;
    CHAR atRspBuf[40] = {0};
    UINT8   n;
    UINT8   chanId = AT_GET_HANDLER_CHAN_ID(reqHandle);

    if(rc == CME_SUCC)
    {
        n = mwGetAtChanConfigItemValue(chanId, MID_WARE_AT_CHAN_PSM_RPT_CFG);
        sprintf(atRspBuf, "+QNBIOTEVENT: %d,%d", n, Conf->psmMode);
        ret = atcReply(reqHandle, AT_RC_OK, 0, atRspBuf);
    }
    else
    {
        ret = atcReply(reqHandle, AT_RC_CME_ERROR, rc, NULL);
    }
    return ret;

}



/******************************************************************************
 * atMmCPSMSSetConf
 * Description: Process CMI cnf msg of AT+CPSMS=   set psm param
 * input: UINT16 primId;  //prim ID
 *        UINT16 reqHandle;   //req handler
          UINT16 rc;  //
 *        void *paras;
 * output: void
 * Comment:
******************************************************************************/
CmsRetId Bc26CPSMSSetCnf(UINT16 reqHandle, UINT16 rc, void *paras)
{
    CmsRetId ret = CMS_FAIL;

    if(rc == CME_SUCC)
    {
        ret = atcReply(reqHandle, AT_RC_OK, 0, NULL);
    }
    else
    {
        ret = atcReply(reqHandle, AT_RC_CME_ERROR, rc, NULL);
    }
    return ret;
}


/******************************************************************************
 ******************************************************************************
 * static func table
 ******************************************************************************
******************************************************************************/
#define __DEFINE_STATIC_VARIABLE__ //just for easy to find this position in SS

/******************************************************************************
 * refDevCmiCnfHdrList
 * const table, should store in FLASH memory
******************************************************************************/
const static CmiCnfFuncMapList bc26DevCmiCnfHdrList[] =
{
    {CMI_DEV_SET_CIOT_BAND_CNF,                 Bc26PsNBANDSetCnf},
    {CMI_DEV_GET_CIOT_BAND_CNF,                 bc26PsNBANDGetCnf},
    {CMI_DEV_GET_CIOT_BAND_CAPA_CNF,            bc26PsNBANDGetCapaCnf},
    {CMI_DEV_SET_CIOT_FREQ_CNF,                 Bc26CiotfreqSetCnf},
    {CMI_DEV_GET_CIOT_FREQ_CNF,                 Bc26CiotfreqGetCnf},
    {CMI_DEV_SET_EXT_CFG_CNF,                   bc26PsQCFGSetCnf},
    {CMI_DEV_GET_EXT_CFG_CNF,                   refPsNCFGGetCnf},
    {CMI_DEV_GET_EXT_STATUS_CNF,                refPsNUESTATSGetCnf},
    {CMI_DEV_SET_CIOT_FREQ_CNF,                 refPsNEARFCNSetCnf},
    {CMI_DEV_SET_ECPOWERCLASS_CNF,              refPsECOWERCLASSSetCnf},
    {CMI_DEV_GET_ECPOWERCLASS_CAPA_CNF,         refPsECPOWERCLASSGetCapaCnf},
    {CMI_DEV_GET_ECPOWERCLASS_CNF,              refPsECPOWERCLASSGetCnf},
    {CMI_DEV_GET_BASIC_CELL_LIST_INFO_CNF,		bc26QENG0GetCnf},

    //...

    {CMI_DEV_PRIM_BASE, PNULL}   /* this should be the last */
};

/******************************************************************************
 * refMmCmiCnfHdrList
 * const table, should store in FLASH memory
******************************************************************************/
const static CmiCnfFuncMapList bc26refMmCmiCnfHdrList[] =
{
    {CMI_MM_GET_PSM_MODE_CNF,                   refPsNPSMRGetCnf},
    {CMI_MM_SET_REQUESTED_PTW_EDRX_PARM_CNF,    mmQEDRXCFGSetCnf},
    {CMI_MM_GET_REQUESTED_PTW_EDRX_PARM_CNF,    mmQEDRXCFGGetCnf},	
	{CMI_MM_SET_REQUESTED_PSM_PARM_CNF, 		Bc26CPSMSSetCnf},
	
    {CMI_MM_GET_PSM_MODE_CNF, Bc26ECPSMRCnf},

	
    //...

    {CMI_MM_PRIM_BASE, PNULL}   /* this should be the last */
};

/******************************************************************************
 * refPsCmiCnfHdrList
 * const table, should store in FLASH memory
******************************************************************************/
const static CmiCnfFuncMapList bc26PsCmiCnfHdrList[] =
{
    //...
    {CMI_PS_GET_ATTACHED_BEARER_CTX_CNF, Bc26QCGDEFCONTGetCnf},    
    {CMI_PS_SET_ATTACHED_BEARER_CTX_CNF, Bc26QCGDEFCONTSetCnf},
    {CMI_PS_PRIM_BASE, PNULL}   /* this should be the last */
};

/******************************************************************************
 * refSimCmiCnfHdrList
 * const table, should store in FLASH memory
******************************************************************************/
const static CmiCnfFuncMapList bc26SimCmiCnfHdrList[] =
{
    {CMI_SIM_GET_ICCID_CNF, simQCCIDGetCnf},
    {CMI_SIM_OPERATE_PIN_CNF, simNPINSetCnf},
    {CMI_SIM_SET_SIM_SLEEP_CNF, simNUICCSetCnf},

    {CMI_DEV_PRIM_BASE, PNULL}   /* this should be the last */
};

/******************************************************************************
 * refSmsCmiCnfHdrList
 * const table, should store in FLASH memory
******************************************************************************/
const static CmiCnfFuncMapList refSmsCmiCnfHdrList[] =
{
    //...

    {CMI_SMS_PRIM_BASE, PNULL}   /* this should be the last */
};





#define __DEFINE_GLOBAL_FUNCTION__ //just for easy to find this position in SS

/******************************************************************************
 * atRefPsDevProcCmiCnf
 * Description: Process CMI cnf msg for DEV sub-module
 * input: CacCmiCnf *pCmiCnf;  //ptr of cmi cnf
 * output: void
 * Comment:
******************************************************************************/
void atBc26DevProcCmiCnf(CacCmiCnf *pCmiCnf)
{
    UINT8 hdrIndex = 0;
    CmiCnfHandler cmiCnfHdr = PNULL;
    UINT16 primId = 0;

    OsaDebugBegin(pCmiCnf != NULL, 0, 0, 0);
    return;
    OsaDebugEnd();

    primId  = AT_GET_CMI_PRIM_ID(pCmiCnf->header.cnfId);

    while (bc26DevCmiCnfHdrList[hdrIndex].primId != 0)
    {
        if (bc26DevCmiCnfHdrList[hdrIndex].primId == primId)
        {
            cmiCnfHdr = bc26DevCmiCnfHdrList[hdrIndex].cmiCnfHdr;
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
 * atRefPsDevProcCmiCnf
 * Description: Process CMI cnf msg for MM sub-module
 * input: CacCmiCnf *pCmiCnf;  //ptr of cmi cnf
 * output: void
 * Comment:
****************************************************************************/

void atBc26MmProcCmiCnf(CacCmiCnf *pCmiCnf)
{
    UINT8 hdrIndex = 0;
    CmiCnfHandler cmiCnfHdr = PNULL;
    UINT16 primId = 0;

    OsaDebugBegin(pCmiCnf != NULL, 0, 0, 0);
    return;
    OsaDebugEnd();

    primId  = AT_GET_CMI_PRIM_ID(pCmiCnf->header.cnfId);

    while (bc26refMmCmiCnfHdrList[hdrIndex].primId != 0)
    {
        if (bc26refMmCmiCnfHdrList[hdrIndex].primId == primId)
        {
            cmiCnfHdr = bc26refMmCmiCnfHdrList[hdrIndex].cmiCnfHdr;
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
 * atRefPsDevProcCmiCnf
 * Description: Process CMI cnf msg for PS sub-module
 * input: CacCmiCnf *pCmiCnf;  //ptr of cmi cnf
 * output: void
 * Comment:
******************************************************************************/
void atBc26PsProcCmiCnf(CacCmiCnf *pCmiCnf)
{
    UINT8 hdrIndex = 0;
    CmiCnfHandler cmiCnfHdr = PNULL;
    UINT16 primId = 0;

    OsaDebugBegin(pCmiCnf != NULL, 0, 0, 0);
    return;
    OsaDebugEnd();

    primId  = AT_GET_CMI_PRIM_ID(pCmiCnf->header.cnfId);

    while (bc26PsCmiCnfHdrList[hdrIndex].primId != 0)
    {
        if (bc26PsCmiCnfHdrList[hdrIndex].primId == primId)
        {
            cmiCnfHdr = bc26PsCmiCnfHdrList[hdrIndex].cmiCnfHdr;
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
 * atRefPsDevProcCmiCnf
 * Description: Process CMI cnf msg for SIM sub-module
 * input: CacCmiCnf *pCmiCnf;  //ptr of cmi cnf
 * output: void
 * Comment:
******************************************************************************/
void atBc26SimProcCmiCnf(CacCmiCnf *pCmiCnf)
{
    UINT8 hdrIndex = 0;
    CmiCnfHandler cmiCnfHdr = PNULL;
    UINT16 primId = 0;

    OsaDebugBegin(pCmiCnf != NULL, 0, 0, 0);
    return;
    OsaDebugEnd();

    primId  = AT_GET_CMI_PRIM_ID(pCmiCnf->header.cnfId);

    while (bc26SimCmiCnfHdrList[hdrIndex].primId != 0)
    {
        if (bc26SimCmiCnfHdrList[hdrIndex].primId == primId)
        {
            cmiCnfHdr = bc26SimCmiCnfHdrList[hdrIndex].cmiCnfHdr;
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
 * atRefPsDevProcCmiCnf
 * Description: Process CMI cnf msg for SMS sub-module
 * input: CacCmiCnf *pCmiCnf;  //ptr of cmi cnf
 * output: void
 * Comment:
******************************************************************************/
void atRefSmsProcCmiCnf(CacCmiCnf *pCmiCnf)
{
    UINT8 hdrIndex = 0;
    CmiCnfHandler cmiCnfHdr = PNULL;
    UINT16 primId = 0;

    OsaDebugBegin(pCmiCnf != NULL, 0, 0, 0);
    return;
    OsaDebugEnd();

    primId  = AT_GET_CMI_PRIM_ID(pCmiCnf->header.cnfId);

    while (refSmsCmiCnfHdrList[hdrIndex].primId != 0)
    {
        if (refSmsCmiCnfHdrList[hdrIndex].primId == primId)
        {
            cmiCnfHdr = refSmsCmiCnfHdrList[hdrIndex].cmiCnfHdr;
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
 * atRefDevProcCmiInd
 * Description: Process CMI Ind msg for DEV sub-module
 * input: CacCmiInd *pCmiInd;  //ptr of cmi Ind
 * output: void
 * Comment:
******************************************************************************/
void atRefDevProcCmiInd(CacCmiInd *pCmiInd)
{
    UINT16 primId = 0;
    UINT32 chanId = 0;

    OsaDebugBegin(pCmiInd != NULL, 0, 0, 0);
    return;
    OsaDebugEnd();

    primId  = AT_GET_CMI_PRIM_ID(pCmiInd->header.indId);

    for (chanId = 1; chanId < CMS_CHAN_NUM; chanId++)
    {
        switch (primId)
        {
            case CMI_DEV_ERRC_EXIT_DEACT_IND:
                refPsExitDeactInd(chanId);
                break;

            default:
                break;
        }

    }


}


/******************************************************************************
 * atRefMmProcCmiInd
 * Description: Process CMI Ind msg for MM sub-module
 * input: CacCmiInd *pCmiInd;  //ptr of cmi Ind
 * output: void
 * Comment:
******************************************************************************/
void atRefMmProcCmiInd(CacCmiInd *pCmiInd)
{
    UINT16 primId = 0;
    UINT32 chanId = 0;

    OsaDebugBegin(pCmiInd != NULL, 0, 0, 0);
    return;
    OsaDebugEnd();

    primId  = AT_GET_CMI_PRIM_ID(pCmiInd->header.indId);

    for (chanId = 1; chanId < CMS_CHAN_NUM; chanId++)
    {
        switch (primId)
        {
            case CMI_MM_PSM_CHANGE_IND:
                //refPsNPSMRInd(chanId, pCmiInd->body);
                break;

            case CMI_MM_EDRX_DYN_PARM_IND:
                refPsNPTWEDRXPInd(chanId, pCmiInd->body);
                break;

            default:
                break;
        }

    }


}

/******************************************************************************
 * atRefPsProcCmiInd
 * Description: Process CMI Ind msg for PS sub-module
 * input: CacCmiInd *pCmiInd;  //ptr of cmi Ind
 * output: void
 * Comment:
******************************************************************************/
void atRefPsProcCmiInd(CacCmiInd *pCmiInd)
{
    //UINT16 primId = 0;

    //OsaDebugBegin(pCmiInd != NULL, 0, 0, 0);
    //return;
    //OsaDebugEnd();

    //TBD

}


/******************************************************************************
 * atRefSimProcCmiInd
 * Description: Process CMI Ind msg for SIM sub-module
 * input: CacCmiInd *pCmiInd;  //ptr of cmi Ind
 * output: void
 * Comment:
******************************************************************************/
void atRefSimProcCmiInd(CacCmiInd *pCmiInd)
{
    UINT16 primId = 0;
    UINT32 chanId = 0;

    OsaDebugBegin(pCmiInd != NULL, 0, 0, 0);
    return;
    OsaDebugEnd();

    primId  = AT_GET_CMI_PRIM_ID(pCmiInd->header.indId);

    for (chanId = 1; chanId < CMS_CHAN_NUM; chanId++)
    {
        if (atcBeURCConfiged(chanId) != TRUE)
        {
            continue;
        }

        switch (primId)
        {
            case CMI_SIM_UICC_PIN_STATE_IND:
                refPsSIMPINInd(chanId, pCmiInd->body);
                break;

            default:
                break;
        }

    }


}



/******************************************************************************
 * atRefSmsProcCmiInd
 * Description: Process CMI Ind msg for SMS sub-module
 * input: CacCmiInd *pCmiInd;  //ptr of cmi Ind
 * output: void
 * Comment:
******************************************************************************/
void atRefSmsProcCmiInd(CacCmiInd *pCmiInd)
{
    //UINT16 primId = 0;

    //OsaDebugBegin(pCmiInd != NULL, 0, 0, 0);
    //return;
    //OsaDebugEnd();

    //TBD

}



/******************************************************************************
 * mmECPTWEDRXGetCnf
 * Description: Process CMI cnf msg of AT+ECPTWEDRXS?   get PTW/eDRX param
 * input: UINT16 reqHandle;   //req handler
 *        UINT16 rc;  //
 *        void *paras;
 * output: void
 * Comment:
******************************************************************************/
CmsRetId mmQEDRXCFGGetCnf(UINT16 reqHandle, UINT16 rc, void *paras)
{
#define ATEC_PTW_EDRX_GET_CNF_STR_LEN   64
    CmsRetId    ret = CMS_FAIL;
    CHAR        rspBuf[ATEC_PTW_EDRX_GET_CNF_STR_LEN], tempbuf[ATEC_PTW_EDRX_GET_CNF_STR_LEN];
    CmiMmGetRequestedEdrxParmCnf *pPtwEdrxConf = (CmiMmGetRequestedEdrxParmCnf *)paras;

    if (rc == CME_SUCC)
    {
        memset(rspBuf, 0, sizeof(rspBuf));

        /* AT+QEDRXCFG?, return:  +ECPTWEDRXS: <AcT-type>,<Requested_Paging_time_window>,<Requested_eDRX_value>  */

        snprintf(rspBuf, ATEC_PTW_EDRX_GET_CNF_STR_LEN, "+QEDRXCFG: %d", pPtwEdrxConf->actType);

        memset(tempbuf, 0, sizeof(tempbuf));

        /* <Requested_eDRX_value>: string type; half a byte in a 4 bit format */
        atByteToBitString((UINT8 *)tempbuf, pPtwEdrxConf->reqEdrxValue, 4);
        strcat(rspBuf, ",\"");
        strcat(rspBuf, tempbuf);
        strcat(rspBuf, "\"");

        memset(tempbuf, 0, sizeof(tempbuf));
		
        /* <Requested_Paging_time_window>: string type; half a byte in a 4 bit format */
        atByteToBitString((UINT8 *)tempbuf, pPtwEdrxConf->reqPtwValue, 4);
        strcat(rspBuf, ",\"");
        strcat(rspBuf, tempbuf);
        strcat(rspBuf, "\"");

        ret = atcReply(reqHandle, AT_RC_OK, 0, rspBuf);
    }
    else
    {
        ret = atcReply(reqHandle, AT_RC_CME_ERROR, rc, NULL);
    }

    return ret;
}


 /******************************************************************************
  * mmECPTWEDRXSetCnf
  * Description: Process CMI cnf msg of AT+ECPTWEDRXS=	 set PTW/eDRX param
  * input: UINT16 reqHandle;   //req handler
  * 	   UINT16 rc;  //
  * 	   void *paras;
  * output: void
  * Comment:
 ******************************************************************************/
 CmsRetId mmQEDRXCFGSetCnf(UINT16 reqHandle, UINT16 rc, void *paras)
 {
	 CmsRetId	 ret = CMS_FAIL;
	 //UINT8			   atChanId = PS_GET_CHANNEL_ID(reqHandle);
	 //CmiMmSetEdrxParmCnf *pCmiSetEdrxParmCnf = (CmiMmSetEdrxParmCnf *)paras;
 
	 if (rc == CME_SUCC)
	 {
		 ret = atcReply(reqHandle, AT_RC_OK, 0, NULL);
	 }
	 else
	 {
		 ret = atcReply(reqHandle, AT_RC_CME_ERROR, rc, NULL);
	 }
 
	 return ret;
 }



 void atBc26ApplAdcProcCmsCnf(CmsApplCnf *pCmsCnf)
{
    UINT8 hdrIndex = 0;
    ApplCnfHandler applCnfHdr = PNULL;
    UINT16 primId = 0;

    OsaDebugBegin(pCmsCnf != NULL, 0, 0, 0);
    return;
    OsaDebugEnd();

    primId  = AT_GET_CMI_PRIM_ID(pCmsCnf->header.primId);

    while (bc26adcCmsCnfHdrList[hdrIndex].primId != 0)
    {
        if (bc26adcCmsCnfHdrList[hdrIndex].primId == primId)
        {
            applCnfHdr = bc26adcCmsCnfHdrList[hdrIndex].applCnfHdr;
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


 CmsRetId CBCCnf(UINT16 reqHandle, UINT16 rc, void *paras)
 {
     adcCnfMsg* cnfMsgPtr = (adcCnfMsg*)(paras);
 
     CHAR buff[64] = {0};
 
     if(rc == APPL_RET_FAIL)
     {
         atcReply(reqHandle, AT_RC_ADC_ERROR, ADC_CONVERSION_TIMEOUT, NULL);
         return CMS_FAIL;
     }
     else
     {
         if(cnfMsgPtr->ack == AT_ADC_REQ_BITMAP_TEMP)
         {
             snprintf(buff, 64, "+CBC: TEMP, %d\r\n", cnfMsgPtr->data[0]);
         }
         else if(cnfMsgPtr->ack == AT_ADC_REQ_BITMAP_VBAT)
         {
         #ifdef FEATURE_BC260Y_AT_ENABLE
			 snprintf(buff, 64, "+CBC: %d\r\n", cnfMsgPtr->data[1]);
		 #else
             snprintf(buff, 64, "+CBC: 0,0, %d\r\n", cnfMsgPtr->data[1]);
		 #endif
         }
         else if(cnfMsgPtr->ack == (AT_ADC_REQ_BITMAP_VBAT |AT_ADC_REQ_BITMAP_TEMP))
         {
             snprintf(buff, 64, "+CBC: TEMP, %d, VBAT, %d\r\n", cnfMsgPtr->data[0], cnfMsgPtr->data[1]);
         }
        else if(cnfMsgPtr->ack == (AT_ADC_REQ_BITMAP_VIN))
         {
             snprintf(buff, 64, "+QADC: 0,%d\r\n", cnfMsgPtr->data[2]);
         }


         
         atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, buff);
 
         return CMS_RET_SUCC;
     }
 }




#endif

