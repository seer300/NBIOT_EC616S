/******************************************************************************

*(C) Copyright 2018 EIGENCOMM International Ltd.

* All Rights Reserved

******************************************************************************
*  Filename: atec_ref_ps.c
*
*  Description: Process protocol stack related AT commands
*
*  History:
*
*  Notes:
*
******************************************************************************/
#if 1
#include "atec_bc26_ps.h"
#include "cmicomm.h"
#include "cmisim.h"
#include "ps_dev_if.h"
#include "ps_mm_if.h"
#include "ps_ps_if.h"
#include "ps_sim_if.h"
#include "ps_sms_if.h"

#include "mm_debug.h"//add for memory leak debug
#include "cmidev.h"
#include "at_adc_task.h"
#include "ec_adc_api.h"
#include "plat_config.h"
//#include "atec_mm.h"    
//#include "atec_ref_ps.h"
#include "ec_dm_api.h"
#include "hal_uart.h"
#include "app_user_atcmd.h"
#ifdef HEAP_MEM_DEBUG
extern size_t memDebugAllocated;
extern size_t memDebugFree;
extern size_t memDebugMaxFree;
extern size_t memDebugNumAllocs;
extern size_t memDebugNumFrees;
#endif

#define _DEFINE_AT_REQ_FUNCTION_LIST_

//******kt change bug for bc260y 2022-9-15********start****/
#ifdef FEATURE_BC260Y_AT_ENABLE
#include "bsp.h"
#endif
//******kt change bug for bc260y 2022-9-15********end****/

/**
  \fn          CmsRetId refPsNBAND(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   paramValuePtr
  \param[in]   paramNumbMax
  \param[in]   paramNumbReal
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId nmQBAND(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    INT32   nwMode = CMI_DEV_NB_MODE;
    INT32   band = 0;
    UINT32  atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;
    INT32   getValueRet = AT_PARA_ERR;
    UINT8   i = 0;
    CmiDevSetCiotBandReq    cmiSetBandReq = {0};  //20 bytes

    switch (operaType)
    {
        case AT_TEST_REQ:         /* AT+QBAND=? */
        {
            ret = devGetSupportedCiotBandModeReq(atHandle);
            break;
        }

        case AT_READ_REQ:         /* AT+QBAND? */
        {
            ret = devGetCiotBandModeReq(atHandle);
            break;
        }

        case AT_SET_REQ:         /* AT+QBAND= */
        {
            memset(&cmiSetBandReq, 0x00, sizeof(CmiDevSetCiotBandReq));

            if (atGetNumValue(pParamList, 0, &nwMode,
                              ATC_ECBAND_0_NW_MODE_VAL_MIN, ATC_ECBAND_0_NW_MODE_VAL_MAX, ATC_ECBAND_0_NW_MODE_VAL_DEFAULT) == AT_PARA_OK)
            {
                cmiSetBandReq.nwMode = 0;
				
/******kt change bug for bc260y 2022-9-15********start****/
#ifdef FEATURE_BC260Y_AT_ENABLE				
				if(nwMode == 0 && pAtCmdReq->paramRealNum == 1)
				{
					cmiSetBandReq.orderedBand[cmiSetBandReq.bandNum] = 5;
					cmiSetBandReq.bandNum++;
					cmiSetBandReq.orderedBand[cmiSetBandReq.bandNum] = 8;
					cmiSetBandReq.bandNum++;
					if(strcasecmp("EC616S", (char *)BOARD_TYPE) == 0)
					{
						cmiSetBandReq.orderedBand[cmiSetBandReq.bandNum] = 3;
						cmiSetBandReq.bandNum++;
					}
				}				
				else
#endif
/******kt change bug for bc260y 2022-9-15********end****/					
				{
					if(nwMode !=0 && nwMode != pAtCmdReq->paramRealNum -1)
					{
	                	ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
						break;
					}
					
/******kt change bug for bc260y 2023-1-31********start****/
#ifdef FEATURE_BC260Y_AT_ENABLE					
					if(strcasecmp("EC616L", (char *)BOARD_TYPE) == 0 && nwMode > 2)
					{
						ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
						break;
					}
#endif
/******kt change bug for bc260y 2023-1-31********end****/

	                for (i = 1; i < pAtCmdReq->paramRealNum; i++)
	                {
	                    getValueRet = atGetNumValue(pParamList, i, &band,
	                                                ATC_ECBAND_1_BAND_VAL_MIN, ATC_ECBAND_1_BAND_VAL_MAX, ATC_ECBAND_1_BAND_VAL_DEFAULT);

	                    if (getValueRet == AT_PARA_OK)
	                    {
	                        if (cmiSetBandReq.bandNum >= CMI_DEV_SUPPORT_MAX_BAND_NUM)
	                        {
	                            OsaDebugBegin(FALSE, cmiSetBandReq.bandNum, CMI_DEV_SUPPORT_MAX_BAND_NUM, 0);
	                            OsaDebugEnd();

	                            cmiSetBandReq.bandNum++;    //invalid AT CMD
	                            break;
	                        }
							
/******kt change bug for bc260y 2023-1-31********start****/
#ifdef FEATURE_BC260Y_AT_ENABLE
							if(strcasecmp("EC616L", (char *)BOARD_TYPE) == 0 && band == 3)
							{
								ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
								break;
							}
#endif
/******kt change bug for bc260y 2023-1-31********end****/

	                        cmiSetBandReq.orderedBand[cmiSetBandReq.bandNum] = band;
	                        cmiSetBandReq.bandNum++;
	                    }
	                    else if (getValueRet == AT_PARA_ERR)
	                    {
	                        OsaDebugBegin(FALSE, getValueRet, band, i);
	                        OsaDebugEnd();

	                        cmiSetBandReq.bandNum = CMI_DEV_SUPPORT_MAX_BAND_NUM+1; //invalid
	                    }
	                    else
	                    {
	                        break;  //done
	                    }
	                }
				}


                if (cmiSetBandReq.bandNum > 0 && cmiSetBandReq.bandNum <= CMI_DEV_SUPPORT_MAX_BAND_NUM)
                {
                    cmiSetBandReq.bRefAT = FALSE;
                    ret = devSetCiotBandModeReq(atHandle, &cmiSetBandReq);
                }
            }

            if (ret != CMS_RET_SUCC)
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
            }
/******kt change bug for bc260y 2022-9-15********start****/
#ifdef FEATURE_BC260Y_AT_ENABLE			
			else
			{
				ret = atcReply(atHandle, AT_RC_OK, 0, NULL);
			}
#endif
/******kt change bug for bc260y 2022-9-15********end****/
            break;
        }

        case AT_EXEC_REQ:           /* AT+ECBAND */
        default:
        {
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
    }


}


/**
  \fn          CmsRetId refPsNEARFCN(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   paramValuePtr
  \param[in]   paramNumbMax
  \param[in]   paramNumbReal
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId refPsNEARFCN(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    INT32    mode = 0, cellId = 0;
    INT32    freqList[CMI_DEV_SUPPORT_MAX_FREQ_NUM] = {0};
    UINT32   atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_REF_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;
    INT32   paramNumb = pAtCmdReq->paramRealNum;

    switch (operaType)
    {
        case AT_SET_REQ:         /* AT+NEARFCN= */
        {
            if (paramNumb == 2 || paramNumb == 3)
            {
                if (atGetNumValue(pParamList, 0, &mode,
                    ATC_NEARFCN_0_NW_MODE_VAL_MIN, ATC_NEARFCN_0_NW_MODE_VAL_MAX, ATC_NEARFCN_0_NW_MODE_VAL_DEFAULT) == AT_PARA_OK)
                {
                    if (atGetNumValue(pParamList, 1, &freqList[0],
                                      ATC_NEARFCN_1_EARFCN_VAL_MIN, ATC_NEARFCN_1_EARFCN_VAL_MAX, ATC_NEARFCN_1_EARFCN_VAL_DEFAULT) == AT_PARA_OK)
                    {
                        if (pParamList[2].bDefault)
                        {
                            ret = devSetCiotFreqReq(atHandle, CMI_DEV_LOCK_CELL, freqList, 1, -1, TRUE);
                        }
                        else if(atGetNumValue(pParamList, 2, &cellId,
                                              ATC_NEARFCN_2_PHYCELL_VAL_MIN, ATC_NEARFCN_2_PHYCELL_VAL_MAX, ATC_NEARFCN_2_PHYCELL_VAL_DEFAULT) == AT_PARA_OK)
                        {
                            ret = devSetCiotFreqReq(atHandle, CMI_DEV_LOCK_CELL, freqList, 1, cellId, TRUE);
                        }
                    }
                }
            }

            if (ret != CMS_RET_SUCC)
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
            }
            break;
        }

        case AT_TEST_REQ:
        {
            ret = atcReply(atHandle, AT_RC_OK, 0, NULL);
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
  \fn          CmsRetId refPsNCSEARFCN(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   paramValuePtr
  \param[in]   paramNumbMax
  \param[in]   paramNumbReal
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId refPsNCSEARFCN(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32   atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_REF_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;

    switch (operaType)
    {
        case AT_EXEC_REQ:         /* AT+NCSEARFCN */

            ret = devSetCiotFreqReq(atHandle, CMI_DEV_CLEAR_PREFER_FREQ_LIST, PNULL, 0, -1, TRUE);

            if (ret != CMS_RET_SUCC)
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
            }
            break;
        default:
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
            break;
    }

    return ret;
}


/**
  \fn          CmsRetId refPsNCONFIG(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   paramValuePtr
  \param[in]   paramNumbMax
  \param[in]   paramNumbReal
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId refPsNCONFIG(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32   atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_REF_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;
    INT32   paramNumb = pAtCmdReq->paramRealNum;
    BOOL    cmdValid = TRUE;
    UINT8   paraStr[ATC_NCFG_0_MAX_PARM_STR_LEN] = {0};  //max STR parameter length is 16;
    UINT16  paraLen = 0;
    CmiDevSetExtCfgReq setExtCfgReq;
    INT32   paraValue = -1;

    memset(&setExtCfgReq, 0x00, sizeof(CmiDevSetExtCfgReq));

    setExtCfgReq.bRefAT = TRUE;

    switch (operaType)
    {
        case AT_READ_REQ:            /* AT+NCONFIG?  */
        {
            ret = devGetExtCfg(atHandle);
            break;
        }

        case AT_SET_REQ :
        {
            if (2 == paramNumb)
            {
                memset(paraStr, 0x00, ATC_NCFG_0_MAX_PARM_STR_LEN);
                if (atGetStrValue(pParamList, 0, paraStr,
                                   ATC_NCFG_0_MAX_PARM_STR_LEN, &paraLen, ATC_NCFG_0_MAX_PARM_STR_DEFAULT) == AT_PARA_ERR)
                {
                    ECOMM_TRACE(UNILOG_ATCMD_EXEC, refPsNCONFIG_1, P_WARNING, 0, "AT+NCONFIG, invalid input string parameter");
                    cmdValid = FALSE;
                    break;
                }

                if (strcasecmp((const CHAR*)paraStr, "AUTOCONNECT") == 0)
                {
                    if (atGetStrValue(pParamList, 1, paraStr,
                                      ATC_NCFG_1_AUTO_CONNECT_STR_LEN_MAX, &paraLen, ATC_NCFG_1_AUTO_CONNECT_STR_DEFAULT) == AT_PARA_OK)
                    {
                        if (strcasecmp((const CHAR*)paraStr, "TRUE") == 0)
                        {
                            setExtCfgReq.powerCfunPresent = TRUE;
                            setExtCfgReq.powerCfun = CMI_DEV_FULL_FUNC;
                        }
                        else if (strcasecmp((const CHAR*)paraStr, "FALSE") == 0)
                        {
                            setExtCfgReq.powerCfunPresent = TRUE;
                            setExtCfgReq.powerCfun = CMI_DEV_MIN_FUNC;
                        }
                        else
                        {
                            ECOMM_TRACE(UNILOG_ATCMD_EXEC, refPsNCONFIG_2, P_WARNING, 0, "AT+NCONFIG, invalid input 'AUTOCONNECT' value");
                            cmdValid = FALSE;
                            break;
                        }
                    }
                    else
                    {
                        ECOMM_TRACE(UNILOG_ATCMD_EXEC, refPsNCONFIG_3, P_WARNING, 0, "AT+NCONFIG, invalid input string parameter");
                        cmdValid = FALSE;
                        break;
                    }
                }
                else if (strcasecmp((const CHAR*)paraStr, "CELL_RESELECTION") == 0)
                {
                    if (atGetStrValue(pParamList, 1, paraStr,
                                      ATC_NCFG_1_CELL_RESEL_STR_LEN_MAX, &paraLen, ATC_NCFG_1_CELL_RESEL_STR_DEFAULT) == AT_PARA_OK)
                    {
                        if (strcasecmp((const CHAR*)paraStr, "TRUE") == 0)
                        {
                            setExtCfgReq.enableCellReselPresent = TRUE;
                            setExtCfgReq.enableCellResel = TRUE;
                        }
                        else if (strcasecmp((const CHAR*)paraStr, "FALSE") == 0)
                        {
                            setExtCfgReq.enableCellReselPresent = TRUE;
                            setExtCfgReq.enableCellResel = FALSE;
                        }
                        else
                        {
                            ECOMM_TRACE(UNILOG_ATCMD_EXEC, refPsNCONFIG_4, P_WARNING, 0, "AT+NCONFIG, invalid input 'CELL_RESELECTION' value");
                            cmdValid = FALSE;
                            break;
                        }
                    }
                    else
                    {
                        ECOMM_TRACE(UNILOG_ATCMD_EXEC, refPsNCONFIG_5, P_WARNING, 0, "AT+NCONFIG, invalid input string parameter");
                        cmdValid = FALSE;
                        break;
                    }
                }
                else if (strcasecmp((const CHAR*)paraStr, "ENABLE_BIP") == 0)
                {
                    if (atGetStrValue(pParamList, 1, paraStr,
                                      ATC_NCFG_1_ENABLE_BIP_STR_LEN_MAX, &paraLen, ATC_NCFG_1_ENABLE_BIP_STR_DEFAULT) == AT_PARA_OK)
                    {
                        if (strcasecmp((const CHAR*)paraStr, "TRUE") == 0)
                        {
                            setExtCfgReq.enableBipPresent = TRUE;
                            setExtCfgReq.enableBip = TRUE;
                        }
                        else if (strcasecmp((const CHAR*)paraStr, "FALSE") == 0)
                        {
                            setExtCfgReq.enableBipPresent = TRUE;
                            setExtCfgReq.enableBip = FALSE;
                        }
                        else
                        {
                            ECOMM_TRACE(UNILOG_ATCMD_EXEC, refPsNCONFIG_6, P_WARNING, 0, "AT+NCONFIG, invalid input 'ENABLE_BIP' value");
                            cmdValid = FALSE;
                            break;
                        }
                    }
                    else
                    {
                        ECOMM_TRACE(UNILOG_ATCMD_EXEC, refPsNCONFIG_7, P_WARNING, 0, "AT+NCONFIG, invalid input string parameter");
                        cmdValid = FALSE;
                        break;
                    }
                }
                else if (strcasecmp((const CHAR*)paraStr, "MULTITONE") == 0)
                {
                    if (atGetStrValue(pParamList, 1, paraStr,
                                      ATC_NCFG_1_MULTITONE_STR_LEN_MAX, &paraLen, ATC_NCFG_1_MULTITONE_STR_DEFAULT) == AT_PARA_OK)
                    {
                        if (strcasecmp((const CHAR*)paraStr, "TRUE") == 0)
                        {
                            setExtCfgReq.multiTonePresent = TRUE;
                            setExtCfgReq.multiTone = TRUE;
                        }
                        else if (strcasecmp((const CHAR*)paraStr, "FALSE") == 0)
                        {
                            setExtCfgReq.multiTonePresent = TRUE;
                            setExtCfgReq.multiTone = FALSE;
                        }
                        else
                        {
                            ECOMM_TRACE(UNILOG_ATCMD_EXEC, refPsNCONFIG_8, P_WARNING, 0, "AT+NCONFIG, invalid input 'MULTITONE' value");
                            cmdValid = FALSE;
                            break;
                        }
                    }
                    else
                    {
                        ECOMM_TRACE(UNILOG_ATCMD_EXEC, refPsNCONFIG_9, P_WARNING, 0, "AT+NCONFIG, invalid input string parameter");
                        cmdValid = FALSE;
                        break;
                    }
                }
                else if (strcasecmp((const CHAR*)paraStr, "NAS_SIM_POWER_SAVING_ENABLE") == 0)
                {
                    if (atGetStrValue(pParamList, 1, paraStr,
                                      ATC_NCFG_1_SIM_PSM_ENABLE_STR_LEN_MAX, &paraLen, ATC_NCFG_1_SIM_PSM_ENABLE_STR_DEFAULT) == AT_PARA_OK)
                    {
                        if (strcasecmp((const CHAR*)paraStr, "TRUE") == 0)
                        {
                            setExtCfgReq.enableSimPsmPresent = TRUE;
                            setExtCfgReq.enableSimPsm = TRUE;
                        }
                        else if (strcasecmp((const CHAR*)paraStr, "FALSE") == 0)
                        {
                            setExtCfgReq.enableSimPsmPresent = TRUE;
                            setExtCfgReq.enableSimPsm = FALSE;
                        }
                        else
                        {
                            ECOMM_TRACE(UNILOG_ATCMD_EXEC, refPsNCONFIG_10, P_WARNING, 0, "AT+NCONFIG, invalid input 'NAS_SIM_POWER_SAVING_ENABLE' value");
                            cmdValid = FALSE;
                            break;
                        }
                    }
                    else
                    {
                        ECOMM_TRACE(UNILOG_ATCMD_EXEC, refPsNCONFIG_11, P_WARNING, 0, "AT+NCONFIG, invalid input string parameter");
                        cmdValid = FALSE;
                        break;
                    }
                }
                else if (strcasecmp((const CHAR*)paraStr, "RELEASE_VERSION") == 0)
                {
                    if (atGetNumValue(pParamList, 1, &paraValue,
                                      ATC_NCFG_1_REL_VERSION_VAL_MIN, ATC_NCFG_1_REL_VERSION_VAL_MAX, ATC_NCFG_1_REL_VERSION_VAL_DEFAULT) == AT_PARA_OK)
                    {
                        setExtCfgReq.relVersionPresent  = TRUE;
                        setExtCfgReq.relVersion         = (UINT8)paraValue;
                    }
                    else
                    {
                        ECOMM_TRACE(UNILOG_ATCMD_EXEC, refPsNCONFIG_12, P_WARNING, 0, "AT+ECCFG, invalid input 'RELEASE_VERSION' value");
                        cmdValid = FALSE;
                        break;
                    }
                }
                else if (strcasecmp((const CHAR*)paraStr, "IPV6_GET_PREFIX_TIME") == 0)
                {
                    if (atGetNumValue(pParamList, 1, &paraValue,
                                      ATC_NCFG_1_IPV6_GET_PREFIX_TIME_VAL_MIN, ATC_NCFG_1_IPV6_GET_PREFIX_TIME_VAL_MAX, ATC_NCFG_1_IPV6_GET_PREFIX_TIME_VAL_DEFAULT) == AT_PARA_OK)
                    {
                        setExtCfgReq.ipv6GetPrefixTimePresent  = TRUE;
                        setExtCfgReq.ipv6GetPrefixTime         = (UINT16)paraValue;
                    }
                    else
                    {
                        ECOMM_TRACE(UNILOG_ATCMD_EXEC, refPsNCONFIG_13, P_WARNING, 0, "AT+ECCFG, invalid input 'RELEASE_VERSION' value");
                        cmdValid = FALSE;
                        break;
                    }
                }
                else if (strcasecmp((const CHAR*)paraStr, "NB_CATEGORY") == 0)
                {
                    if (atGetNumValue(pParamList, 1, &paraValue,
                                      ATC_NCFG_1_NB_CATEGORY_VAL_MIN, ATC_NCFG_1_NB_CATEGORY_VAL_MAX, ATC_NCFG_1_NB_CATEGORY_VAL_DEFAULT) == AT_PARA_OK)
                    {
                        setExtCfgReq.nbCategoryPresent  = TRUE;
                        setExtCfgReq.nbCategory         = (UINT8)paraValue;
                    }
                    else
                    {
                        ECOMM_TRACE(UNILOG_ATCMD_EXEC, refPsNCONFIG_14, P_WARNING, 0, "AT+ECCFG, invalid input 'NB_CATEGORY' value");
                        cmdValid = FALSE;
                        break;
                    }
                }
                else if (strcasecmp((const CHAR*)paraStr, "RAI") == 0)
                {
                    if (atGetStrValue(pParamList, 1, paraStr,
                                      ATC_NCFG_1_RAI_STR_LEN_MAX, &paraLen, ATC_NCFG_1_RAI_STR_DEFAULT) == AT_PARA_OK)
                    {
                        if (strcasecmp((const CHAR*)paraStr, "TRUE") == 0)
                        {
                            setExtCfgReq.upRaiPresent = TRUE;
                            setExtCfgReq.supportUpRai = TRUE;
                        }
                        else if (strcasecmp((const CHAR*)paraStr, "FALSE") == 0)
                        {
                            setExtCfgReq.upRaiPresent = TRUE;
                            setExtCfgReq.supportUpRai = FALSE;
                        }
                        else
                        {
                            ECOMM_TRACE(UNILOG_ATCMD_EXEC, refPsNCONFIG_15, P_WARNING, 0, "AT+NCONFIG, invalid input 'RAI' value");
                            cmdValid = FALSE;
                            break;
                        }
                    }
                    else
                    {
                        ECOMM_TRACE(UNILOG_ATCMD_EXEC, refPsNCONFIG_16, P_WARNING, 0, "AT+NCONFIG, invalid input string parameter");
                        cmdValid = FALSE;
                        break;
                    }
                }

                else if (strcasecmp((const CHAR*)paraStr, "HEAD_COMPRESS") == 0)
                {
                    if (atGetStrValue(pParamList, 1, paraStr,
                                      ATC_NCFG_1_HEAD_COMPRESS_STR_LEN_MAX, &paraLen, ATC_NCFG_1_HEAD_COMPRESS_STR_DEFAULT) == AT_PARA_OK)
                    {
                        if (strcasecmp((const CHAR*)paraStr, "TRUE") == 0)
                        {
                            setExtCfgReq.rohcPresent = TRUE;
                            setExtCfgReq.bRohc = TRUE;
                        }
                        else if (strcasecmp((const CHAR*)paraStr, "FALSE") == 0)
                        {
                            setExtCfgReq.rohcPresent = TRUE;
                            setExtCfgReq.bRohc = FALSE;
                        }
                        else
                        {
                            ECOMM_TRACE(UNILOG_ATCMD_EXEC, refPsNCONFIG_17, P_WARNING, 0, "AT+NCONFIG, invalid input 'HEAD_COMPRESS' value");
                            cmdValid = FALSE;
                            break;
                        }
                    }
                    else
                    {
                        ECOMM_TRACE(UNILOG_ATCMD_EXEC, refPsNCONFIG_18, P_WARNING, 0, "AT+NCONFIG, invalid input string parameter");
                        cmdValid = FALSE;
                        break;
                    }
                }
                else if (strcasecmp((const CHAR*)paraStr, "CONNECTION_REESTABLISHMENT") == 0)
                {
                    if (atGetStrValue(pParamList, 1, paraStr,
                                      ATC_NCFG_1_CONNECTION_REEST_STR_LEN_MAX, &paraLen, ATC_NCFG_1_CONNECTION_REEST_STR_DEFAULT) == AT_PARA_OK)
                    {
                        if (strcasecmp((const CHAR*)paraStr, "TRUE") == 0)
                        {
                            setExtCfgReq.enableConnReEstPresent = TRUE;
                            setExtCfgReq.enableConnReEst = TRUE;
                        }
                        else if (strcasecmp((const CHAR*)paraStr, "FALSE") == 0)
                        {
                            setExtCfgReq.enableConnReEstPresent = TRUE;
                            setExtCfgReq.enableConnReEst = FALSE;
                        }
                        else
                        {
                            ECOMM_TRACE(UNILOG_ATCMD_EXEC, refPsNCONFIG_19, P_WARNING, 0, "AT+NCONFIG, invalid input 'CONNECTION_REESTABLISHMENT' value");
                            cmdValid = FALSE;
                            break;
                        }
                    }
                    else
                    {
                        ECOMM_TRACE(UNILOG_ATCMD_EXEC, refPsNCONFIG_20, P_WARNING, 0, "AT+NCONFIG, invalid input string parameter");
                        cmdValid = FALSE;
                        break;
                    }
                }
                else if (strcasecmp((const CHAR*)paraStr, "PCO_IE_TYPE") == 0)
                {
                    if (atGetStrValue(pParamList, 1, paraStr,
                                      ATC_NCFG_1_PCO_IE_TYPE_STR_LEN_MAX, &paraLen, ATC_NCFG_1_PCO_IE_TYPE_STR_DEFAULT) == AT_PARA_OK)
                    {
                        if (strcasecmp((const CHAR*)paraStr, "EPCO") == 0)
                        {
                            setExtCfgReq.epcoPresent = TRUE;
                            setExtCfgReq.enableEpco = TRUE;
                        }
                        else if (strcasecmp((const CHAR*)paraStr, "PCO") == 0)
                        {
                            setExtCfgReq.epcoPresent = TRUE;
                            setExtCfgReq.enableEpco = FALSE;
                        }
                        else
                        {
                            ECOMM_TRACE(UNILOG_ATCMD_EXEC, refPsNCONFIG_21, P_WARNING, 0, "AT+NCONFIG, invalid input 'PCO_IE_TYPE' value");
                            cmdValid = FALSE;
                            break;
                        }
                    }
                    else
                    {
                        ECOMM_TRACE(UNILOG_ATCMD_EXEC, refPsNCONFIG_22, P_WARNING, 0, "AT+NCONFIG, invalid input string parameter");
                        cmdValid = FALSE;
                        break;
                    }
                }
                else if (strcasecmp((const CHAR*)paraStr, "TWO_HARQ") == 0)
                {
                    if (atGetStrValue(pParamList, 1, paraStr,
                                      ATC_NCFG_1_TWO_HARQ_STR_LEN_MAX, &paraLen, ATC_NCFG_1_TWO_HARQ_STR_DEFAULT) == AT_PARA_OK)
                    {
                        if (strcasecmp((const CHAR*)paraStr, "TRUE") == 0)
                        {
                            setExtCfgReq.supportTwoHarqPresent = TRUE;
                            setExtCfgReq.supportTwoHarq = TRUE;
                        }
                        else if (strcasecmp((const CHAR*)paraStr, "FALSE") == 0)
                        {
                            setExtCfgReq.supportTwoHarqPresent = TRUE;
                            setExtCfgReq.supportTwoHarq = FALSE;
                        }
                        else
                        {
                            ECOMM_TRACE(UNILOG_ATCMD_EXEC, refPsNCONFIG_23, P_WARNING, 0, "AT+NCONFIG, invalid input 'TWO_HARQ' value");
                            cmdValid = FALSE;
                            break;
                        }
                    }
                    else
                    {
                        ECOMM_TRACE(UNILOG_ATCMD_EXEC, refPsNCONFIG_24, P_WARNING, 0, "AT+NCONFIG, invalid input string parameter");
                        cmdValid = FALSE;
                        break;
                    }
                }
                else if (strcasecmp((const CHAR*)paraStr, "HPPLMN_SEARCH_ENABLE") == 0)
                {
                    if (atGetStrValue(pParamList, 1, paraStr,
                                      ATC_NCFG_1_HPPLMN_SEARCH_ENABLE_STR_LEN_MAX, &paraLen, ATC_NCFG_1_HPPLMN_SEARCH_ENABLE_STR_DEFAULT) == AT_PARA_OK)
                    {
                        if (strcasecmp((const CHAR*)paraStr, "TRUE") == 0)
                        {
                            setExtCfgReq.enableHPPlmnSearchPresent = TRUE;
                            setExtCfgReq.enableHPPlmnSearch = TRUE;
                        }
                        else if (strcasecmp((const CHAR*)paraStr, "FALSE") == 0)
                        {
                            setExtCfgReq.enableHPPlmnSearchPresent = TRUE;
                            setExtCfgReq.enableHPPlmnSearch = FALSE;
                        }
                        else
                        {
                            ECOMM_TRACE(UNILOG_ATCMD_EXEC, refPsNCONFIG_25, P_WARNING, 0, "AT+NCONFIG, invalid input 'HPPLMN_SEARCH_ENABLE' value");
                            cmdValid = FALSE;
                            break;
                        }
                    }
                    else
                    {
                        ECOMM_TRACE(UNILOG_ATCMD_EXEC, refPsNCONFIG_26, P_WARNING, 0, "AT+NCONFIG, invalid input string parameter");
                        cmdValid = FALSE;
                        break;
                    }
                }
                else if (strcasecmp((const CHAR*)paraStr, "T3324_T3412_EXT_CHANGE_REPORT") == 0)
                {
                    if (atGetStrValue(pParamList, 1, paraStr,
                                      ATC_NCFG_1_T3324_T3412_EXT_CHANGE_RPT_STR_LEN_MAX, &paraLen, ATC_NCFG_1_T3324_T3412_EXT_CHANGE_RPT_STR_DEFAULT) == AT_PARA_OK)
                    {
                        if (strcasecmp((const CHAR*)paraStr, "TRUE") == 0)
                        {
                            setExtCfgReq.t3324AndT3412ExtCeregUrcPresent = TRUE;
                            setExtCfgReq.t3324AndT3412ExtCeregUrc = TRUE;
                        }
                        else if (strcasecmp((const CHAR*)paraStr, "FALSE") == 0)
                        {
                            setExtCfgReq.t3324AndT3412ExtCeregUrcPresent = TRUE;
                            setExtCfgReq.t3324AndT3412ExtCeregUrc = FALSE;
                        }
                        else
                        {
                            ECOMM_TRACE(UNILOG_ATCMD_EXEC, refPsNCONFIG_27, P_WARNING, 0, "AT+NCONFIG, invalid input 'T3324_T3412_EXT_CHANGE_REPORT' value");
                            cmdValid = FALSE;
                            break;
                        }
                    }
                    else
                    {
                        ECOMM_TRACE(UNILOG_ATCMD_EXEC, refPsNCONFIG_28, P_WARNING, 0, "AT+NCONFIG, invalid input string parameter");
                        cmdValid = FALSE;
                        break;
                    }
                }
                else if (strcasecmp((const CHAR*)paraStr, "NON_IP_NO_SMS_ENABLE") == 0)
                {
                    if (atGetStrValue(pParamList, 1, paraStr,
                                      ATC_NCFG_1_NON_IP_NO_SMS_ENABLE_STR_LEN_MAX, &paraLen, ATC_NCFG_1_NON_IP_NO_SMS_ENABLE_STR_DEFAULT) == AT_PARA_OK)
                    {
                        if (strcasecmp((const CHAR*)paraStr, "TRUE") == 0)
                        {
                            setExtCfgReq.enableNonIpNoSmsPresent = TRUE;
                            setExtCfgReq.enableNonIpNoSms = TRUE;
                        }
                        else if (strcasecmp((const CHAR*)paraStr, "FALSE") == 0)
                        {
                            setExtCfgReq.enableNonIpNoSmsPresent = TRUE;
                            setExtCfgReq.enableNonIpNoSms = FALSE;
                        }
                        else
                        {
                            ECOMM_TRACE(UNILOG_ATCMD_EXEC, refPsNCONFIG_29, P_WARNING, 0, "AT+NCONFIG, invalid input 'NON_IP_NO_SMS_ENABLE' value");
                            cmdValid = FALSE;
                            break;
                        }
                    }
                    else
                    {
                        ECOMM_TRACE(UNILOG_ATCMD_EXEC, refPsNCONFIG_30, P_WARNING, 0, "AT+NCONFIG, invalid input string parameter");
                        cmdValid = FALSE;
                        break;
                    }
                }
                else if (strcasecmp((const CHAR*)paraStr, "SUPPORT_SMS") == 0)
                {
                    if (atGetStrValue(pParamList, 1, paraStr,
                                      ATC_NCFG_1_SUPPORT_SMS_STR_LEN_MAX, &paraLen, ATC_NCFG_1_SUPPORT_SMS_STR_DEFAULT) == AT_PARA_OK)
                    {
                        if (strcasecmp((const CHAR*)paraStr, "TRUE") == 0)
                        {
                            setExtCfgReq.supportSmsPresent = TRUE;
                            setExtCfgReq.supportSms = TRUE;
                        }
                        else if (strcasecmp((const CHAR*)paraStr, "FALSE") == 0)
                        {
                            setExtCfgReq.supportSmsPresent = TRUE;
                            setExtCfgReq.supportSms = FALSE;
                        }
                        else
                        {
                            ECOMM_TRACE(UNILOG_ATCMD_EXEC, refPsNCONFIG_31, P_WARNING, 0, "AT+NCONFIG, invalid input 'SUPPORT_SMS' value");
                            cmdValid = FALSE;
                            break;
                        }
                    }
                    else
                    {
                        ECOMM_TRACE(UNILOG_ATCMD_EXEC, refPsNCONFIG_32, P_WARNING, 0, "AT+NCONFIG, invalid input string parameter");
                        cmdValid = FALSE;
                        break;
                    }
                }
                else if (strlen((const CHAR*)paraStr) > 0)   // other string
                {
                    ECOMM_TRACE(UNILOG_ATCMD_EXEC, refPsNCONFIG_33, P_WARNING, 0, "AT+ECCFG, invalid input parameters");
                    cmdValid = FALSE;
                    break;
                }
            }
            else
            {
                ECOMM_TRACE(UNILOG_ATCMD_EXEC, refPsNCONFIG_34, P_WARNING, 1, "AT+NCONFIG, invalid parameters number: %d", paramNumb);
                cmdValid = FALSE;
            }

            if (cmdValid)
            {
                ret = devSetExtCfg(atHandle, &setExtCfgReq);
            }

            if (ret != CMS_RET_SUCC)
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
            }
            break;
        }

        case AT_TEST_REQ:
        {
            /*
             * AT+NCONFIG=? test command
            */
            ret = atcReply(atHandle, AT_RC_CONTINUE, 0, (CHAR *)"+NCONFIG:(AUTOCONNECT,(FALSE,TRUE))\n+NCONFIG:(CELL_RESELECTION,(FALSE,TRUE))");
            ret = atcReply(atHandle, AT_RC_CONTINUE, 0, (CHAR *)"+NCONFIG:(ENABLE_BIP,(FALSE,TRUE))\n+NCONFIG:(MULTITONE,(FALSE,TRUE))");
            ret = atcReply(atHandle, AT_RC_CONTINUE, 0, (CHAR *)"+NCONFIG:(NAS_SIM_POWER_SAVING_ENABLE,(FALSE,TRUE))\n+NCONFIG:(RELEASE_VERSION,(13,14))");
            ret = atcReply(atHandle, AT_RC_CONTINUE, 0, (CHAR *)"+NCONFIG:(IPV6_GET_PREFIX_TIME,(0-65535))\n+NCONFIG:(NB_CATEGORY,(1,2))");
            ret = atcReply(atHandle, AT_RC_CONTINUE, 0, (CHAR *)"+NCONFIG:(RAI,(FALSE,TRUE))\n+NCONFIG:(HEAD_COMPRESS,(FALSE,TRUE))");
            ret = atcReply(atHandle, AT_RC_CONTINUE, 0, (CHAR *)"+NCONFIG:(CONNECTION_REESTABLISHMENT,(FALSE,TRUE))\n+NCONFIG:(TWO_HARQ,(FALSE,TRUE))");
            ret = atcReply(atHandle, AT_RC_CONTINUE, 0, (CHAR *)"+NCONFIG:(PCO_IE_TYPE,(PCO,EPCO))\n+NCONFIG:(T3324_T3412_EXT_CHANGE_REPORT,(FALSE,TRUE))");
            ret = atcReply(atHandle, AT_RC_CONTINUE, 0, (CHAR *)"+NCONFIG:(NON_IP_NO_SMS_ENABLE,(FALSE,TRUE))\n+NCONFIG:(SUPPORT_SMS,(FALSE,TRUE))");
            ret = atcReply(atHandle, AT_RC_OK,       0, (CHAR *)"+NCONFIG:(HPPLMN_SEARCH_ENABLE,(FALSE,TRUE))");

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
  \fn          CmsRetId refPsNCPCDPR(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   paramValuePtr
  \param[in]   paramNumbMax
  \param[in]   paramNumbReal
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId refPsNCPCDPR(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32   atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_REF_SUB_AT_2_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;
    INT32 paramNumb = pAtCmdReq->paramRealNum;
    CmiDevSetExtCfgReq setExtCfgReq;
    INT32              ipType;
    INT32              readState;

    memset(&setExtCfgReq, 0x00, sizeof(CmiDevSetExtCfgReq));

    setExtCfgReq.bRefAT = TRUE;

    switch (operaType)
    {
        case AT_TEST_REQ:
        {
            /*
                     * AT+NCPCDPR=? test command
                     * +NCPCDPR:(list of supported <parameter>s),(list of supported <state>s)
                    */
            ret = atcReply(atHandle, AT_RC_OK, 0, (CHAR *)"+NCPCDPR: (0,1),(0,1)");
            break;
        }

        case AT_READ_REQ:            /* AT+NCPCDPR?  */
        {
            ret = devGetExtCfg(atHandle);
            break;
        }

        case AT_SET_REQ:
        {
            /*
                     *      AT+NCPCDPR=<parameter>,<state>
                     */
            ret = CMS_RET_SUCC;

            if (2 == paramNumb)
            {
                if (atGetNumValue(pParamList, 0, &ipType,
                                  ATC_NCPCDPR_0_IP_TYPE_VAL_MIN, ATC_NCPCDPR_0_IP_TYPE_VAL_MAX, ATC_NCPCDPR_0_IP_TYPE_VAL_DEFAULT) != AT_PARA_OK)
                {
                    ret = CMS_FAIL;
                }

                if (ret == CMS_RET_SUCC)
                {
                    if (atGetNumValue(pParamList, 1, &readState,
                                      ATC_NCPCDPR_1_READ_STATE_VAL_MIN, ATC_NCPCDPR_1_READ_STATE_VAL_MAX, ATC_NCPCDPR_1_READ_STATE_VAL_DEFAULT) != AT_PARA_ERR)
                    {
                        setExtCfgReq.dnsIpAddrReadCfgPresent = TRUE;
                        setExtCfgReq.dnsIpType = ipType;
                        setExtCfgReq.enableDnsIpAddrRead = (BOOL)readState;
                    }
                    else
                    {
                        ret = CMS_FAIL;
                    }
                }
            }
            else
            {
                ECOMM_TRACE(UNILOG_ATCMD_EXEC, refPsNCPCDPR_1, P_WARNING, 1, "AT+NCPCDPR, invalid parameters number: %d", paramNumb);
            }

            if (ret == CMS_RET_SUCC)
            {
                ret = devSetExtCfg(atHandle, &setExtCfgReq);
            }

            if (ret != CMS_RET_SUCC)
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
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
  \fn          CmsRetId refPsNUESTATS(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   paramValuePtr
  \param[in]   paramNumbMax
  \param[in]   paramNumbReal
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId refPsNUESTATS(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId    ret = CMS_FAIL;
    UINT32   atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_REF_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    INT32 paramNumb = pAtCmdReq->paramRealNum;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;
    UINT8   paraStr[ATC_NUESTATS_0_MAX_PARM_STR_LEN] = {0};
    UINT16   paraLen = 0;
    UINT16    cmdValid = 1;
    UINT8   statusType = CMI_DEV_GET_ECSTATUS;
    #ifdef HEAP_MEM_DEBUG
    CHAR atRspBuf[200] = {0};
    #endif
    switch (operaType)
    {
        case AT_EXEC_REQ:        /* AT+NUESTATS */
        {
            devGetESTATUS(atHandle, CMI_DEV_GET_NUESTATS);
            ret = CMS_RET_SUCC;
            break;
        }
        case AT_SET_REQ:           /* AT+NUESTATS= */
        {
            if (paramNumb == 1)
            {
                memset(paraStr, 0x00, ATC_NUESTATS_0_MAX_PARM_STR_LEN);
                if (atGetStrValue(pParamList, 0, paraStr,
                                   ATC_NUESTATS_0_MAX_PARM_STR_LEN, &paraLen, ATC_NUESTATS_0_MAX_PARM_STR_DEFAULT) == AT_PARA_ERR)
                {
                    ECOMM_TRACE(UNILOG_ATCMD_EXEC, refPsNUESTATS_1, P_WARNING, 0, "AT+NUESTATS, invalid input string parameter");
                    cmdValid = 0;
                    break;
                }

                if (strcasecmp((const CHAR*)paraStr, "RADIO") == 0)
                {
                    statusType = CMI_DEV_GET_NUESTATS_RADIO;
                }
                else if (strcasecmp((const CHAR*)paraStr, "CELL") == 0)
                {
                    statusType = CMI_DEV_GET_NUESTATS_CELL;
                }
                else if (strcasecmp((const CHAR*)paraStr, "BLER") == 0)
                {
                    statusType = CMI_DEV_GET_NUESTATS_BLER;
                }
                else if (strcasecmp((const CHAR*)paraStr, "THP") == 0)
                {
                    statusType = CMI_DEV_GET_NUESTATS_THP;
                }
                else if (strcasecmp((const CHAR*)paraStr, "ALL") == 0)
                {
                    statusType = CMI_DEV_GET_NUESTATS_ALL;
                }
                else if (strcasecmp((const CHAR*)paraStr, "APPSMEM") == 0)
                {
                    cmdValid = 2;
                }
                else
                {
                    ECOMM_TRACE(UNILOG_ATCMD_EXEC, refPsNUESTATS_2, P_WARNING, 0, "AT+NUESTATS, invalid input string parameter");
                    cmdValid = 0;
                    break;
                }

                if (cmdValid == 1)
                {
                    ret = devGetESTATUS(atHandle, statusType);
                }
                else if(cmdValid == 2)
                {
                    #ifdef HEAP_MEM_DEBUG
                    sprintf(atRspBuf, "NUESTATS:APPSMEM,Current Allocated:%d\r\n\nNUESTATS:APPSMEM,Total Free:%d\r\n\nNUESTATS:APPSMEM,Max Free:%d\r\n\nNUESTATS:APPSMEM,Num Allocs:%d\r\n\nNUESTATS:APPSMEM,Num Frees:%d\r\n",
                        memDebugAllocated, memDebugFree, memDebugMaxFree, memDebugNumAllocs, memDebugNumFrees);

                    ret = atcReply(atHandle, AT_RC_OK, 0, (CHAR *)atRspBuf);
                    #else
                    ret = atcReply(atHandle, AT_RC_OK, 0, NULL);
                    #endif
                    break;
                }

                if (ret != CMS_RET_SUCC)
                {
                    ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
                }
                break;
            }
            else
            {
                ECOMM_TRACE(UNILOG_ATCMD_EXEC, refPsNUESTATS_3, P_WARNING, 1, "AT+NUESTATS, invalid parameters number: %d", paramNumb);
            }
            break;
        }
        case AT_TEST_REQ:          /* AT+NUESTATS=? */
        {
            /* NUESTATS: (RADIO,CELL,BLER,THP,APPSEM,ALL) */
            ret = atcReply(atHandle, AT_RC_OK, 0, (CHAR *)"NUESTATS: (RADIO,CELL,BLER,THP,APPSMEM,ALL)");
            break;
        }

        case AT_READ_REQ:           /* AT+NUESTATS? */
        default:
        {
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
    }

    return ret;
}



__WEAK void atCmdURCReportInPMUFlow(bool enable)	// realize in hal_uart_atcmd.c
{


}

/**
  \fn          CmsRetId refPsNPSMR(const AtCmdInputContext *pAtCmdReq)
  \brief       wakeup indication
  \param[in]   operaType
  \param[in]   paramValuePtr
  \param[in]   paramNumbMax
  \param[in]   paramNumbReal
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId psQATWAKEUP(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32   atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;
    CHAR    respStr[ATEC_IND_RESP_128_STR_LEN] = {0};
    INT32   rptMode;


    switch (operaType)
    {
        case AT_TEST_REQ:            /* AT+QATWAKEUP=? */
        {
            sprintf((char*)respStr, "+QATWAKEUP: (0,1)\r\n");

            ret = atcReply(atHandle, AT_RC_OK, 0, (CHAR *)respStr);
            break;
        }
        case AT_READ_REQ:             /* AT+QATWAKEUP? */
        {
            UINT8   n;
            CHAR    atRspBuf[40] = {0};
            n = mwGetAtChanConfigItemValue(pAtCmdReq->chanId, MID_WARE_AT_CHAN_ECPURC_HIB_RPT_CFG);            
            if (ATC_NPSMR_DISABLE == n)
            {
                sprintf(atRspBuf, "+QATWAKEUP: 0");
            }
            else
            {                
                
                sprintf(atRspBuf, "+QATWAKEUP: 1");
             }            

            ret = atcReply(atHandle, AT_RC_OK, 0, atRspBuf);

            break;

        }
        case AT_SET_REQ:             /* AT+QATWAKEUP= */
        {      
            bool status = FALSE;
            if (atGetNumValue(pParamList, 0, &rptMode,
                              ATC_NPSMR_0_VAL_MIN, ATC_NPSMR_0_VAL_MAX, ATC_NPSMR_0_VAL_DEFAULT) == AT_PARA_OK)
            {
                if (rptMode >= ATC_NPSMR_DISABLE && rptMode <= ATC_NPSMR_ENABLE)
                {                    
               //     mwSetAtChanConfigItemValue(pAtCmdReq->chanId, MID_WARE_AT_CHAN_ECPURC_HIB_RPT_CFG, rptMode,&status);                                         
					mwSetAndSaveAtChanConfigItemValue(pAtCmdReq->chanId, MID_WARE_AT_CHAN_ECPURC_HIB_RPT_CFG, rptMode);

                    if (rptMode == ATC_NPSMR_DISABLE)
                    {
                        atCmdURCReportInPMUFlow(FALSE);
                        slpManAPPSetAONFlag1(FALSE);
                    }
                    else
                    {
                        atCmdURCReportInPMUFlow(TRUE);
                        slpManAPPSetAONFlag1(TRUE);
                    }
                    ret = CMS_RET_SUCC;
                }
            }

            if (ret == CMS_RET_SUCC)
            {
                ret = atcReply(atHandle, AT_RC_OK, 0, NULL);
            }
            else
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_BC26_INVALID_INPUT_VALUE, NULL);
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
  \fn          CmsRetId refPsNPTWEDRXS(const AtCmdReqParaType *AtCmdReqParaPtr)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   paramValuePtr
  \param[in]   paramNumbMax
  \param[in]   paramNumbReal
  \param[in]   *handIdPtr
  \returns     RetCodeT
*/
CmsRetId refPsNPTWEDRXS(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32   atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_REF_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;
    INT32 modeVal;
    INT32 actType;
    UINT8 ptw[ATC_NPTWEDRXS_2_STR_MAX_LEN + 1] = { 0 };  /*+"\0"*/
    UINT8 edrxVal[ATC_NPTWEDRXS_3_STR_MAX_LEN + 1] = { 0 };  /*+"\0"*/
    UINT16 length;

    switch (operaType)
    {
        case AT_TEST_REQ:         /* AT+NPTWEDRXS=? */
        {
            ret = atcReply(atHandle, AT_RC_OK, 0, "+NPTWEDRXS: (0,1,2,3),(5),(\"0000\"-\"1111\"),(\"0000\"-\"1111\")");
            break;
        }

        case AT_READ_REQ:         /* AT+NPTWEDRXS? */
        {
            ret = mmGetPtwEdrx(atHandle);
            //ECPTWEDRXS cnf will call ATCRespStr
            break;
        }

        case AT_SET_REQ:          /* AT+NPTWEDRXS=<mode>,<Act-type>[,<Requested_Paging_time_window>[,<Requested_eDRX_value>]] */
        {
            ret = CMS_RET_SUCC;

            /* Get mode. */
            if (atGetNumValue(pParamList, 0, &modeVal,
                              ATC_NPTWEDRXS_0_MODE_VAL_MIN, ATC_NPTWEDRXS_0_MODE_VAL_MAX, ATC_NPTWEDRXS_0_MODE_VAL_DEFAULT) != AT_PARA_OK)
            {
                ret = CMS_FAIL;
            }

            /* Get actType. */
            if (atGetNumValue(pParamList, 1, &actType,
                              ATC_NPTWEDRXS_1_VAL_MIN, ATC_NPTWEDRXS_1_VAL_MAX, ATC_NPTWEDRXS_1_VAL_DEFAULT) != AT_PARA_OK)
            {
                ret = CMS_FAIL;
            }

            /* Get ptw. */
            if (ret == CMS_RET_SUCC)
            {
                if (atGetStrValue(pParamList, 2, ptw,
                                   ATC_NPTWEDRXS_2_STR_MAX_LEN + 1, &length, ATC_NPTWEDRXS_2_STR_DEFAULT) != AT_PARA_ERR)
                {
                    if (ptw[0] != 0 && strlen((CHAR *)ptw) != ATC_NPTWEDRXS_2_STR_MAX_LEN)
                    {
                        ret = CMS_FAIL;
                    }
                    else if (FALSE == atCheckBitFormat(ptw))
                    {
                        ret = CMS_FAIL;
                    }
                }
                else
                {
                    ret = CMS_FAIL;
                }
            }

            /* Get edrxValue. */
            if (ret == CMS_RET_SUCC)
            {
                if (atGetStrValue(pParamList, 3, edrxVal,
                                   ATC_NPTWEDRXS_3_STR_MAX_LEN + 1, &length, ATC_NPTWEDRXS_3_STR_DEFAULT) != AT_PARA_ERR)
                {
                    if (edrxVal[0] != 0 && strlen((CHAR *)edrxVal) != ATC_NPTWEDRXS_3_STR_MAX_LEN)
                    {
                        ret = CMS_FAIL;
                    }
                    else if (FALSE == atCheckBitFormat(edrxVal))
                    {
                        ret = CMS_FAIL;
                    }
                }
                else
                {
                    ret = CMS_FAIL;
                }
            }

            if (ret == CMS_RET_SUCC)
            {
                ret = mmSetPtwEdrx(atHandle, (UINT8)modeVal, (UINT8)actType, ptw, edrxVal);

                if(2 == modeVal)
                {
                    mwSetAndSaveAtChanConfigItemValue(pAtCmdReq->chanId, MID_WARE_AT_CHAN_PTW_EDRX_RPT_CFG, ATC_NPTWEDRXS_ENABLE);
                }
                else
                {
                    mwSetAndSaveAtChanConfigItemValue(pAtCmdReq->chanId, MID_WARE_AT_CHAN_PTW_EDRX_RPT_CFG, ATC_NPTWEDRXS_DISABLE);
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
  \fn          CmsRetId refPsNPOWERCLASS(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   pParamList
  \param[in]   paramMaxNum
  \param[in]   paramRealNum
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId refPsNPOWERCLASS(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId    ret = CMS_FAIL;
    INT32       band;
    INT32       powerClass;
    UINT32      atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_REF_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32      operaType = (UINT32)pAtCmdReq->operaType;
    BOOL        validAT = TRUE;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;

    switch (operaType)
    {
        case AT_TEST_REQ:    /* AT+NPOWERCLASS=? */
        {
            ret = devGetSupportedBandPowerClassReq(atHandle);
            break;
        }
        case AT_READ_REQ:   /* AT+NPOWERCLASS? */
        {
            ret = devGetECPOWERCLASS(atHandle);
            break;
        }
        case AT_SET_REQ:    /* AT+NPOWERCLASS= */
        {
            CmiDevSetPowerClassReq    setPowerClassReq;

            /* band */
            if (atGetNumValue(pParamList, 0, &band, ATC_NPOWERCLASS_1_VAL_MIN, ATC_NPOWERCLASS_1_VAL_MAX, ATC_NPOWERCLASS_1_VAL_DEFAULT) != AT_PARA_ERR)
            {
                setPowerClassReq.band = (UINT8)band;
            }
            else
            {
                validAT = FALSE;
            }

            /* power class */
            if (validAT)
            {
                if (atGetNumValue(pParamList, 1, &powerClass, ATC_NPOWERCLASS_2_VAL_MIN, ATC_NPOWERCLASS_2_VAL_MAX, ATC_NPOWERCLASS_2_VAL_DEFAULT) != AT_PARA_ERR)
                {
                    setPowerClassReq.powerClass = (UINT8)powerClass;
                }
                else
                {
                    validAT = FALSE;
                }
            }

            if (validAT)
            {
                ret = devSetECPOWERCLASS(atHandle, &setPowerClassReq);
            }
            else
            {
                ECOMM_TRACE(UNILOG_ATCMD_PARSER, refPsNPOWERCLASS_1, P_WARNING, 0, "ATCMD, invalid ATCMD: AT+NPOWERCLASS");
            }

            if (ret != CMS_RET_SUCC)
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
            }
            break;
        }
        case AT_EXEC_REQ:   /* AT+NPOWERCLASS */
        default:
        {
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
    }

    return ret;
}


/**
  \fn          CmsRetId refPsNCCID(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   *pAtCmdReq
  \returns     CmsRetId
*/
CmsRetId nmQCCID(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;

    switch (operaType)
    {
        case AT_TEST_REQ:         /* AT+QCCID=? */
        {
            ret = atcReply(atHandle, AT_RC_OK, 0, NULL);
            break;
        }

        case AT_EXEC_REQ:         /* AT+NCCID */
        case AT_READ_REQ:         /* AT+NCCID?*/
        {
            ret = simGetIccid(atHandle);
            break;
        }

        default:         /* AT+NCCID= */
        {
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
    }

    return ret;
}

/**
  \fn          CmsRetId refPsNPIN(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   *pAtCmdReq
  \returns     CmsRetId
*/
CmsRetId refPsNPIN(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_REF_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32 operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;
    INT32 command = 0;
    UINT8 param1Len = 0, param2Len = 0;
    UINT8 parameter1[ATC_NPIN_1_STR_MAX_LEN + 1] = {0};/*+"\0"*/
    UINT8 parameter2[ATC_NPIN_2_STR_MAX_LEN + 1] = {0};/*+"\0"*/

    switch (operaType)
    {
        case AT_SET_REQ:         /* AT+NPIN=<command>,<parameter1>[,<paramter2>] */
        {
            ret = CMS_RET_SUCC;
            // <command>
            if(atGetNumValue(pParamList, 0, &command, ATC_NPIN_0_VAL_MIN, ATC_NPIN_0_VAL_MAX, ATC_NPIN_0_VAL_DEFAULT) == AT_PARA_OK)
            {
                /*
                * change PIN/unblock PIN, paramter2 is mandatory
                */
                if ((command == ATC_NPIN_CHANGE_PIN || command == ATC_NPIN_UNBLOCK_PIN) && (pAtCmdReq->paramRealNum != 3))
                {
                    ret = CMS_FAIL;
                }
            }
            else
            {
                ret = CMS_FAIL;
            }
            // <parameter1>
            if(atGetStrValue(pParamList, 1, parameter1, ATC_NPIN_1_STR_MAX_LEN + 1, (UINT16 *)&param1Len, ATC_NPIN_1_STR_DEFAULT) == AT_PARA_OK)
            {
                //Only (decimal) digits (0-9) shall be used, the number of digit for PIN is 4 - 8,  the number of digit for PUK is always 8
                if ((param1Len < ATC_NPIN_1_STR_MIN_LEN) ||
                    (atBeNumericString(parameter1) == FALSE) ||
                    ((command == ATC_NPIN_UNBLOCK_PIN) &&
                     (param1Len != ATC_NPIN_1_STR_MAX_LEN)))
                {

                    ret = CMS_FAIL;
                }
            }
            else
            {
                ret = CMS_FAIL;
            }
            // <parameter2>
            if ((ret == CMS_RET_SUCC) && (pAtCmdReq->paramRealNum == 3))
            {
                if(atGetStrValue(pParamList, 2, parameter2, ATC_NPIN_2_STR_MAX_LEN + 1, (UINT16 *)&param2Len, ATC_NPIN_2_STR_DEFAULT) == AT_PARA_OK)
                {
                    //Only (decimal) digits (0-9) shall be used, the number of digit for PIN is 4 - 8
                    if ((param2Len < ATC_NPIN_2_STR_MIN_LEN) ||
                        (atBeNumericString(parameter2) == FALSE))
                    {

                        ret = CMS_FAIL;
                    }
                }
                else
                {
                    ret = CMS_FAIL;
                }
            }

            if (ret == CMS_RET_SUCC)
            {
                switch (command)
                {
                    case ATC_NPIN_VERIFY_PIN:
                    case ATC_NPIN_ENABLE_PIN:
                    case ATC_NPIN_DISABLE_PIN:
                        ret = simSetPinOperation(atHandle, command, parameter1, PNULL);
                        break;

                    case ATC_NPIN_CHANGE_PIN:
                    case ATC_NPIN_UNBLOCK_PIN:
                        ret = simSetPinOperation(atHandle, command, parameter1, parameter2);
                        break;

                    default:
                        ret = CMS_FAIL;
                        break;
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
  \fn          CmsRetId refPsNUICC(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   *pAtCmdReq
  \returns     CmsRetId
*/
CmsRetId refPsNUICC(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_REF_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32 operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;
    CHAR respStr[ATEC_IND_RESP_32_STR_LEN] = {0};
    INT32 mode = 0;
    BOOL sleepMode = FALSE;

    switch (operaType)
    {
        case AT_TEST_REQ:            /* AT+NUICC=? */
        {
            sprintf((char*)respStr, "+NUICC: (0,1)");

            ret = atcReply( atHandle, AT_RC_OK, 0, (CHAR *)respStr);
            break;
        }

        case AT_SET_REQ:         /* AT+NUICC=<mode> */
        {
            // <mode>
            if(atGetNumValue(pParamList, 0, &mode, ATC_NUICC_0_VAL_MIN, ATC_NUICC_0_VAL_MAX, ATC_NUICC_0_VAL_DEFAULT) == AT_PARA_OK)
            {
                if (mode == 0 || mode ==1)
                {
                    sleepMode = (mode == 0) ? TRUE : FALSE;
                    ret = simSetSimSleep(atHandle, sleepMode);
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
  \fn          CmsRetId psQNBIOTRAI(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   pParamList
  \param[in]   paramMaxNum
  \param[in]   paramRealNum
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId  psQNBIOTRAI(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;
    INT32   rai = 0;
    UINT16  cpDataStrLen = 2;
    UINT8   *strCpdata = "00";


    switch (operaType)
    {
        case AT_TEST_REQ:    /* AT+QNBIOTRAI=? */
        {
				ret = atcReply(atHandle, AT_RC_OK, 0, (CHAR *)"+QNBIOTRAI: (0-1)\r\n");
			break;
        }
		
		case AT_READ_REQ:              /* AT+QNBIOTRAI? */
		{
				BOOL value = psDialGetPsConnStatus();
				char buf[32] = {0};
				sprintf(buf,"+QNBIOTRAI:%d\r\n",value);
				ret = atcReply(atHandle, AT_RC_OK, 0, buf);
				
			break;
		}
		
        case AT_SET_REQ:      /* AT+QNBIOTRAI= */
        {

            if(atGetNumValue(pParamList, 0, &rai, ATC_QNBIOTRAI_0_RAI_VAL_MIN, ATC_QNBIOTRAI_0_RAI_VAL_MAX, ATC_QNBIOTRAI_0_RAI_VAL_DEFAULT) != AT_PARA_ERR)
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

extern QueueHandle_t atAdcMsgHandle;

/**
  \fn          CmsRetId CBC(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   pParamList
  \param[in]   paramMaxNum
  \param[in]   paramRealNum
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId CBC(const AtCmdInputContext *pAtCmdReq)
{
   // CmsRetId rc = CMS_FAIL;
    INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
 


    switch (operaType)
    {
        case AT_TEST_REQ:          /* AT+CBC=? */
        { 	
            ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+CBC: 0,0,<voltage>\r\n");
       
            break;
        }
		case AT_EXEC_REQ:      /*AT+CBC*/
		{
			ret = atAdcTaskInit();
			//strncasecmp((const CHAR*)outValueStr, "vbat", strlen("vbat"));
			ret = adcSendMsg(reqHandle, atAdcMsgHandle, AT_ADC_REQ_BITMAP_VBAT);
			break;
		}

        default:
        {
            ret = atcReply(reqHandle, AT_RC_ADC_ERROR, ADC_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
    }

    return ret;
}

/**
  \fn          CmsRetId CBC(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   pParamList
  \param[in]   paramMaxNum
  \param[in]   paramRealNum
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId BC260Y_CBC(const AtCmdInputContext *pAtCmdReq)
{
   // CmsRetId rc = CMS_FAIL;
    INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
 


    switch (operaType)
    {
        case AT_TEST_REQ:          /* AT+CBC=? */
        { 	
           // ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+CBC: <voltage>\r\n");
       		ret = atcReply(reqHandle, AT_RC_OK, 0, NULL);
            break;
        }
		case AT_EXEC_REQ:      /*AT+CBC*/
		{
			ret = atAdcTaskInit();
			//strncasecmp((const CHAR*)outValueStr, "vbat", strlen("vbat"));
			ret = adcSendMsg(reqHandle, atAdcMsgHandle, AT_ADC_REQ_BITMAP_VBAT);
			break;
		}

        default:
        {
            ret = atcReply(reqHandle, AT_RC_ADC_ERROR, ADC_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
    }

    return ret;
}



/**
  \fn          CmsRetId pdevECPCFG(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function to config platform related setting
  \param[in]   pAtCmdReq
  \returns     CmsRetId
*/

CmsRetId pdevQRELLOCK(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    UINT32 waitBeforeSlp = 0x0;

    switch (operaType)
    {
    	case AT_EXEC_REQ:   /*AT+QRELLOCK*/
		{
			#if MY_printf
				My_printf("exec wait sleep 10s\r\n");
			#endif
			waitBeforeSlp = pmuBuildWaitSlpCfg(10000);  //10000ms-----10s
			BSP_SetPlatConfigItemValue(PLAT_CONFIG_ITEM_WAIT_SLEEP, waitBeforeSlp);
			ret = atcReply(atHandle, AT_RC_OK, 0, NULL);
			break;
		}
        default:
        {
            ret = atcReply( atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
    }


    return ret;
}

//kt add
CmsRetId atMGSLEEP(const AtCmdInputContext *pAtCmdReq)
{
	 CmsRetId ret = CMS_FAIL;
	 static int pmuMode = LP_STATE_HIBERNATE;
	 UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
	 UINT32   operaType = (UINT32)pAtCmdReq->operaType;
	 AtParamValueCP  pParamList = pAtCmdReq->pParamList;
	 CHAR RspBuf[96] = {0};
	 
	 extern void atCmdUartSwitchSleepMode(UINT8 mode);
	 
	 switch(operaType)
	 {
	 	 case AT_TEST_REQ:  /*AT+MGSLEEP=?*/
	 	 {
		 	sprintf((char*)RspBuf, "+MGSLEEP: <sleepmode>\r\n");	 
		 	ret = atcReply( atHandle, AT_RC_OK, 0, (CHAR *)RspBuf);
		 	break;
		 }
		 case AT_READ_REQ:  /*AT+MGSLEEP?*/
		 { 
            UINT32 pmuEnMagic = BSP_GetPlatConfigItemValue(PLAT_CONFIG_ITEM_ENABLE_PM);
            pmuMode = BSP_GetPlatConfigItemValue(PLAT_CONFIG_ITEM_SLEEP_MODE);

            if((pmuEnMagic == PMU_ENABLE_MAGIC) || (pmuEnMagic == PMU_DISABLE_MAGIC))
            {  
               if(pmuEnMagic == PMU_ENABLE_MAGIC)
                {
                    if((pmuMode==LP_STATE_IDLE)||(pmuMode==LP_STATE_ACTIVE))
        			{
        				sprintf((char*)RspBuf, "+MGSLEEP: disable\r\n");
        			}
        		 	else if(pmuMode==LP_STATE_SLEEP1)
        			{
        				sprintf((char*)RspBuf, "+MGSLEEP: disable\r\n");
        			}
                    else if(pmuMode==LP_STATE_HIBERNATE)
        			{
        				sprintf((char*)RspBuf, "+MGSLEEP: enable\r\n");
        			}
                }
                else
                {                 
                    sprintf((char*)RspBuf, "+MGSLEEP: disable\r\n");
                }
            }
            else
            {
                sprintf((char*)RspBuf, "+MGSLEEP: disable\r\n");
            }    		 	
           
			ret = atcReply( atHandle, AT_RC_OK, 0, (CHAR *)RspBuf);
		 	break;
		 }
		 case AT_SET_REQ:	  /* AT+MGSLEEP= */
		 {
			UINT8 sleepmode[12]={0};
		    UINT16 length = 0;

		 	if(atGetStrValue(pAtCmdReq->pParamList, 0, sleepmode, 12,  &length, (CHAR *)NULL) == AT_PARA_ERR)
		 	{
				ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
				break;
			}

			if(strcmp(sleepmode,"disable") == 0)
			{
				pmuMode=LP_STATE_ACTIVE;
			}
			else if(strcmp(sleepmode,"enable") == 0)
			{
				pmuMode=LP_STATE_HIBERNATE;
			}
			else
			{
				ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
				break;
			}
			
		 	BSP_SetPlatConfigItemValue(PLAT_CONFIG_ITEM_SLEEP_MODE, (UINT8)pmuMode);
			BSP_SetPlatConfigItemValue(PLAT_CONFIG_ITEM_ENABLE_PM, PMU_ENABLE_MAGIC);
			pmuSetDeepestSleepMode((LpState)pmuMode);              
			BSP_SavePlatConfigToFs();

			ret = atcReply(atHandle, AT_RC_OK, 0, NULL);
		 }
		 default:
	 	 {
			 ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
			 break;
		 }

	 }

	return ret;

}

/*
0----------LP_STATE_ACTIVE
1----------LP_STATE_IDLE
2----------LP_STATE_SLEEP1
*/
CmsRetId pdevQSCLK(const AtCmdInputContext *pAtCmdReq)
{
	 CmsRetId ret = CMS_FAIL;
	 static int pmuMode = LP_STATE_HIBERNATE;
	 UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
	 UINT32   operaType = (UINT32)pAtCmdReq->operaType;
	 AtParamValueCP  pParamList = pAtCmdReq->pParamList;
	 CHAR RspBuf[96] = {0};
	 INT32  num;
	 
	 extern void atCmdUartSwitchSleepMode(UINT8 mode);
	 
	 switch(operaType)
	 {
	 	 case AT_TEST_REQ:  /*AT+QSCLK=?*/
	 	 {
		 	sprintf((char*)RspBuf, "+QSCLK: (0-2)\r\n");	 
		 	ret = atcReply( atHandle, AT_RC_OK, 0, (CHAR *)RspBuf);
		 	break;
		 }
		 case AT_READ_REQ:  /*AT+QSCLK?*/
		 { 
            UINT32 pmuEnMagic = BSP_GetPlatConfigItemValue(PLAT_CONFIG_ITEM_ENABLE_PM);
            pmuMode = BSP_GetPlatConfigItemValue(PLAT_CONFIG_ITEM_SLEEP_MODE);

            if((pmuEnMagic == PMU_ENABLE_MAGIC) || (pmuEnMagic == PMU_DISABLE_MAGIC))
            {  
               if(pmuEnMagic == PMU_ENABLE_MAGIC)
                {
                    if((pmuMode==LP_STATE_IDLE)||(pmuMode==LP_STATE_ACTIVE))
        			{
        				sprintf((char*)RspBuf, "+QSCLK: 0\r\n");
        			}
        		 	else if(pmuMode==LP_STATE_SLEEP1)
        			{
        				sprintf((char*)RspBuf, "+QSCLK: 2\r\n");
        			}
                    else if(pmuMode==LP_STATE_HIBERNATE)
        			{
        				sprintf((char*)RspBuf, "+QSCLK: 1\r\n");
        			}
                }
                else
                {                 
                    sprintf((char*)RspBuf, "+QSCLK: 0\r\n");
                }
            }
            else
            {
                sprintf((char*)RspBuf, "+QSCLK: 0\r\n");
            }    		 	
           
			ret = atcReply( atHandle, AT_RC_OK, 0, (CHAR *)RspBuf);
		 	break;
		 }
		 case AT_SET_REQ:	  /* AT+QSCLK= */
		 {
		 	if(atGetNumValue(pParamList, 0, &num,0, 2, 0) != AT_PARA_ERR)
            {
            	if(num==0)
				{
					pmuMode=LP_STATE_ACTIVE;
				}
				else if(num==1)
				{
					pmuMode=LP_STATE_HIBERNATE;
				}
				else if(num==2)
				{
					pmuMode=LP_STATE_SLEEP1;
				}
				BSP_SetPlatConfigItemValue(PLAT_CONFIG_ITEM_SLEEP_MODE, (UINT8)pmuMode);
    			BSP_SetPlatConfigItemValue(PLAT_CONFIG_ITEM_ENABLE_PM, PMU_ENABLE_MAGIC);
    			pmuSetDeepestSleepMode((LpState)pmuMode);              
#ifdef FEATURE_BC260Y_AT_ENABLE
				BSP_SavePlatConfigToFs();

#endif
				ret = atcReply(atHandle, AT_RC_OK, 0, NULL);
			}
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
  \fn          CmsRetId gcATW(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   pParamList
  \param[in]   paramMaxNum
  \param[in]   paramRealNum
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId gcQATW(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId    ret = CMS_FAIL;
    UINT32      atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32      operaType = (UINT32)pAtCmdReq->operaType;
	AtParamValueCP  pParamList = pAtCmdReq->pParamList;
    UINT32      paraValue = 0;
	INT32       num;
 	//char        i=0;
 	
    switch (operaType)
    {
		case AT_SET_REQ:
		{

			if((atGetNumValue(pParamList, 0, &num,0, 1, 0)) != AT_PARA_ERR)  
			{
				if(num==0)
				{
					//ATE
					paraValue = mwGetAtChanConfigItemValue(pAtCmdReq->chanId,MID_WARE_AT_CHAN_ECHO_CFG);
					mwSetAndSaveAtChanConfigItemValue(pAtCmdReq->chanId,MID_WARE_AT_CHAN_ECHO_CFG,paraValue); 
				    //AT+CTZR
					paraValue = mwGetAtChanConfigItemValue(pAtCmdReq->chanId,MID_WARE_AT_CHAN_TIME_ZONE_REP_CFG);
					mwSetAndSaveAtChanConfigItemValue(pAtCmdReq->chanId,MID_WARE_AT_CHAN_TIME_ZONE_REP_CFG,paraValue);	
					//AT+CEDRXS
					paraValue = mwGetAtChanConfigItemValue(pAtCmdReq->chanId,MID_WARE_AT_CHAN_PTW_EDRX_RPT_CFG);
					mwSetAndSaveAtChanConfigItemValue(pAtCmdReq->chanId,MID_WARE_AT_CHAN_PTW_EDRX_RPT_CFG,paraValue); 
					
					ret = atcReply(atHandle, AT_RC_OK, 0, NULL);
				}
				else
				{
					ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
				}
			}
			break;
		}
        case AT_EXEC_REQ:         /* AT&W */
        {
           /* if(ret == CMS_RET_SUCC)
            {*/
                #if MY_printf
					My_printf("AT&W AT_EXEC_REQ 1\r\n");
				#endif
				//ATE
				paraValue = mwGetAtChanConfigItemValue(pAtCmdReq->chanId,MID_WARE_AT_CHAN_ECHO_CFG);
				mwSetAndSaveAtChanConfigItemValue(pAtCmdReq->chanId,MID_WARE_AT_CHAN_ECHO_CFG,paraValue);	
				//AT+CTZR
				paraValue = mwGetAtChanConfigItemValue(pAtCmdReq->chanId,MID_WARE_AT_CHAN_TIME_ZONE_REP_CFG);
				mwSetAndSaveAtChanConfigItemValue(pAtCmdReq->chanId,MID_WARE_AT_CHAN_TIME_ZONE_REP_CFG,paraValue);	
				//AT+CEDRXS
				paraValue = mwGetAtChanConfigItemValue(pAtCmdReq->chanId,MID_WARE_AT_CHAN_PTW_EDRX_RPT_CFG);
				mwSetAndSaveAtChanConfigItemValue(pAtCmdReq->chanId,MID_WARE_AT_CHAN_PTW_EDRX_RPT_CFG,paraValue);	

			
                ret = atcReply(atHandle, AT_RC_OK, 0, NULL);

			/*
			}
            else
            {
                #if MY_printf
					My_printf("AT&W AT_EXEC_REQ 0\r\n");
				#endif
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
            }
            */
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
  \fn          CmsRetId mmQEDRXCFG(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   pParamList
  \param[in]   paramNumbMax
  \param[in]   paramNumbReal
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId  mmQEDRXCFG(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;
    INT32 modeVal;
    INT32 actType;
    UINT8 ptw[ATC_QEDRXCFG_2_STR_MAX_LEN + 1] = { 0 };  /*+"\0"*/
    UINT8 edrxVal[ATC_QEDRXCFG_3_STR_MAX_LEN + 1] = { 0 };  /*+"\0"*/
    UINT16 length;

    switch (operaType)
    {
        case AT_TEST_REQ:         /* AT+QEDRXCFG=? */
        {
            ret = atcReply(atHandle, AT_RC_OK, 0, "+QEDRXCFG: (0,1,2,3),(0,5),(\"0000\"-\"1111\"),(\"0000\"-\"1111\")");
            break;
        }

        case AT_READ_REQ:         /* AT+QEDRXCFG? */
        {
            ret = mmGetPtwEdrx(atHandle);
            //QEDRXCFG cnf will call atcReply
            break;
        }

        case AT_SET_REQ:          /* AT+QEDRXCFG=[<mode>[,<AcT-type>[,<Requested_eDRX_value>[,<Requested_Paging_time_window>]]]] */
        {
            ret = CMS_RET_SUCC;

            /* Get mode. */
            if (atGetNumValue(pParamList, 0, &modeVal,
                              ATC_QEDRXCFG_0_MODE_VAL_MIN, ATC_QEDRXCFG_0_MODE_VAL_MAX, ATC_QEDRXCFG_0_MODE_VAL_DEFAULT) != AT_PARA_OK)
            {
                ret = CMS_FAIL;
            }

            /* Get actType. */
            if (atGetNumValue(pParamList, 1, &actType,
                              ATC_QEDRXCFG_1_VAL_MIN, ATC_QEDRXCFG_1_VAL_MAX, ATC_QEDRXCFG_1_VAL_DEFAULT) == AT_PARA_ERR)
            {
                ret = CMS_FAIL;
            }

            /* Get edrxValue. */
            if (ret == CMS_RET_SUCC)
            {
                if (atGetStrValue(pParamList, 2, edrxVal,
                                   ATC_QEDRXCFG_3_STR_MAX_LEN + 1, &length, ATC_QEDRXCFG_3_STR_DEFAULT) != AT_PARA_ERR)
                {
                    if (edrxVal[0] != 0 && strlen((CHAR *)edrxVal) != ATC_QEDRXCFG_3_STR_MAX_LEN)
                    {
                        ret = CMS_FAIL;
                    }
                    else if (FALSE == atCheckBitFormat(edrxVal))
                    {
                        ret = CMS_FAIL;
                    }
                }
                else
                {
                    ret = CMS_FAIL;
                }
            }

            /* Get ptw. */
            if (ret == CMS_RET_SUCC)
            {
                if (atGetStrValue(pParamList, 3, ptw,
                                   ATC_QEDRXCFG_2_STR_MAX_LEN + 1, &length, ATC_QEDRXCFG_2_STR_DEFAULT) != AT_PARA_ERR)
                {
                    if (ptw[0] != 0 && strlen((CHAR *)ptw) != ATC_QEDRXCFG_2_STR_MAX_LEN)
                    {
                        ret = CMS_FAIL;
                    }
                    else if (FALSE == atCheckBitFormat(ptw))
                    {
                        ret = CMS_FAIL;
                    }
                }
                else
                {
                    ret = CMS_FAIL;
                }
            }



            if (ret == CMS_RET_SUCC)
            {
                ret = mmSetPtwEdrx(atHandle, (UINT8)modeVal, (UINT8)actType, ptw, edrxVal);

                if(2 == modeVal)
                {
                    mwSetAndSaveAtChanConfigItemValue(pAtCmdReq->chanId, MID_WARE_AT_CHAN_PTW_EDRX_RPT_CFG, 1);
                }
                else
                {
                    mwSetAndSaveAtChanConfigItemValue(pAtCmdReq->chanId, MID_WARE_AT_CHAN_PTW_EDRX_RPT_CFG, 0);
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

// ******************************  MeiG KT add for BC260Y 2022.09.01  start ******************************
#if defined(FEATURE_BC260Y_AT_ENABLE)
CmsRetId dmQSREGENABLE(const AtCmdInputContext *pAtCmdReq)
{
	CmsRetId ret = CMS_FAIL;
	UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
	UINT32   operaType = (UINT32)pAtCmdReq->operaType;
	INT32 mode=0;
	CHAR RspBuf[QSREGENABLE_1_STR_LEN] = {0};
	INT32 autoRegEnableFlag = 0xff;
	
	switch (operaType)
   	{
		case AT_READ_REQ:			 /* AT+QSREGENABLE?  */
		{		
			autoRegEnableFlag = mwGetCtccAutoRegEnableFlag();
			if((autoRegEnableFlag == 1)||(autoRegEnableFlag == 0))
            {
           	 	mode = QSREGENABLE_AUTO_REG_DISABLE;
			}
			else if(autoRegEnableFlag == 2)
			{
				mode = QSREGENABLE_AUTO_REG_ENABLE;
			}
			sprintf((char*)RspBuf, "+QSREGENABLE: %d",mode);
		   	ret = atcReply(atHandle, AT_RC_OK, 0, RspBuf); 
		   	break;
		}

		case AT_SET_REQ: 			/* AT+QSREGENABLE=  */
		{
			if (atGetNumValue(pAtCmdReq->pParamList, 0, &mode, 0, 1, 0) != AT_PARA_OK)
			{
				ret = atcReply(atHandle, AT_RC_DM_ERROR, DM_GET_VAL_ERROR, NULL);
				break;
			}
			if(mode == QSREGENABLE_AUTO_REG_DISABLE)
			{
				autoRegEnableFlag = 1;
				mwSetEcAutoRegEnableFlag(autoRegEnableFlag);//all disenable
               	mwSetCtccAutoRegEnableFlag(autoRegEnableFlag);//ctcc disenable
			}
			else if(mode == QSREGENABLE_AUTO_REG_ENABLE)
			{
				//config custer info ?
				autoRegEnableFlag = 2;
				mwSetEcAutoRegEnableFlag(autoRegEnableFlag);//all enable
                mwSetCtccAutoRegFlag(1);//ctcc disenable
                mwSetCtccAutoRegEnableFlag(autoRegEnableFlag);
			}
			ret = atcReply(atHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
		   	break;
		}
		
		case AT_TEST_REQ:	
		default:
		{
		   	ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
		   	break;
		}
   	}  
	return ret;
}


/**
  \fn		   CmsRetId dmPCFG(const AtCmdInputContext *pAtCmdReq)
  \brief	   at cmd req function.check dm register status
  \param[in]   operaType
  \param[in]   pParamList
  \param[in]   paramMaxNum
  \param[in]   paramRealNum
  \param[in]   *handIdPtr
  \returns	   CmsRetId
*/
CmsRetId dmPCFG(const AtCmdInputContext *pAtCmdReq)
{
	CmsRetId ret = CMS_FAIL;
	CHAR *rspBuf = NULL;
	UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
	UINT32 operaType = (UINT32)pAtCmdReq->operaType;
	UINT16 length = 0;
	UINT16 lengthPort = 0;
	UINT16 lengthPeriod = 0;
	UINT16 lengthIf = 0;
	INT32 type;
	UINT32 DM_mode;
	UINT8 dm_mode[ECDMPCONFIG_1_MODE_STR_LEN] = {0};
	UINT8 *server_port = NULL;
	UINT32 update_Period;
	UINT8 update_period[ECDMPCONFIG_3_PERIOD_STR_LEN] = {0};
	UINT32 if_Type;
	UINT8 if_type[ECDMPCONFIG_3_IF_STR_LEN] = {0};
	UINT32 query_Opt;
	UINT8 query_opt[ECDMPCONFIG_1_QUERY_STR_LEN] = {0};
	UINT32 erase_Opt;
	UINT8 erase_opt[ECDMPCONFIG_1_ERASE_STR_LEN] = {0};
	UINT8 *server_IP = NULL;
	UINT8 *APP_key = NULL;
	UINT8 *passWord = NULL;
	UINT8 *tml_IMEI = NULL;
	UINT8 *PLMN1 = NULL;
	UINT8 *PLMN2 = NULL;
	UINT8 *PLMN3 = NULL;
	MidWareDmConfig *config = NULL;
	INT32 validParam = 0;
	CHAR rspBufTemp[16] = {0};
	INT8 stat = 0;

	switch (operaType)
	{
		case AT_TEST_REQ:			 /* AT+QDMPCFG=? */
			ret = atcReply(atHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+QDMPCFG: <type>[,[<parameter1>][,[<parameter2>][,[<parameter3>[,<parameter4>]]]]");
			break;
			
		case AT_READ_REQ:			 /* AT+QDMPCFG?  */
			rspBuf = malloc(ECDMPCONFIG_RSPBUFF_LEN);
			memset(rspBuf, 0, ECDMPCONFIG_RSPBUFF_LEN);

			config = malloc(sizeof(MidWareDmConfig));
			memset(config, 0, sizeof(MidWareDmConfig));
			
			mwGetAllDMConfig(config);
			if((config->serverIP[0] == 0)&&(config->appKey[0] == 0))
			{
				sprintf((char*)rspBuf, "+QDMPCFG: 0,%d",config->mode);
			}
			else if((config->serverIP[0] != 0)&&(config->appKey[0] != 0))
			{
				sprintf((char*)rspBuf, "+QDMPCFG: 0,%d\r\n+QDMPCFG: 1,%s,%s,%d\r\n+QDMPCFG: 2,%s,%s,%d,%s",config->mode,config->serverIP,config->serverPort,config->lifeTime
				,config->appKey,config->secret,config->ifType,config->tmlIMEI);
			}
			else
			{
				if((config->serverIP[0] != 0)&&(config->appKey[0] == 0))
				{
					sprintf((char*)rspBuf, "+QDMPCFG: 0,%d\r\n+QDMPCFG: 1,%s,%s,%d\r\n",config->mode,config->serverIP,config->serverPort,config->lifeTime);
				}
				else if((config->serverIP[0] == 0)&&(config->appKey[0] != 0))
				{
					sprintf((char*)rspBuf, "+QDMPCFG: 0,%d\r\n+QDMPCFG: 2,%s,%s,%d,%s",config->mode,config->appKey,config->secret,config->ifType,config->tmlIMEI);
				}
			}

			ret = atcReply(atHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)rspBuf);
			free(rspBuf);
			free(config);
			break;
	
		case AT_SET_REQ:			 /* AT+DMPCONFIG   */
		{
			config = malloc(sizeof(MidWareDmConfig));
			memset(config, 0, sizeof(MidWareDmConfig));
			mwGetAllDMConfig(config);
			
			if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &type, ECDMPCONFIG_0_TYPE_MIN, ECDMPCONFIG_0_TYPE_MAX, ECDMPCONFIG_0_TYPE_DEF)) == AT_PARA_OK)
			{
				switch(type)
				{
					case 0: 			/* AT+DMPCONFIG=0,mode	 */
					{
						if((ret = atGetStrValue(pAtCmdReq->pParamList, 1, dm_mode, ECDMPCONFIG_1_MODE_STR_LEN, &length , (CHAR *)ECDMPCONFIG_1_MODE_STR_DEF)) != AT_PARA_ERR)
						{
							cmsDecStrToUInt(&DM_mode, (const UINT8 *)dm_mode, length);
							if(DM_mode <2)
							{
								config->mode = DM_mode;
								mwSetAndSaveAllDMConfig(config);
								validParam = 1;
							}
						}
						break;
					}
						
					case 1: 			/* AT+DMPCONFIG=1,ip,port,period   */
					{
						server_IP = malloc(ECDMPCONFIG_1_IP_STR_LEN+1);
						memset(server_IP, 0, (ECDMPCONFIG_1_IP_STR_LEN+1));
						server_port = malloc(ECDMPCONFIG_2_PORT_STR_LEN+1);
						memset(server_port, 0, (ECDMPCONFIG_2_PORT_STR_LEN+1));
						
						if((ret = atGetStrValue(pAtCmdReq->pParamList, 1, server_IP, ECDMPCONFIG_1_IP_STR_LEN, &length , (CHAR *)ECDMPCONFIG_1_IP_STR_DEF)) != AT_PARA_ERR)
						{
							if((ret = atGetStrValue(pAtCmdReq->pParamList, 2, (UINT8 *)server_port, ECDMPCONFIG_2_PORT_STR_LEN, &lengthPort , (CHAR *)ECDMPCONFIG_2_PORT_STR_DEF)) != AT_PARA_ERR)
							{
								if((ret = atGetStrValue(pAtCmdReq->pParamList, 3, (UINT8 *)update_period, ECDMPCONFIG_3_PERIOD_STR_LEN, &lengthPeriod , (CHAR *)ECDMPCONFIG_3_PERIOD_STR_DEF)) != AT_PARA_ERR)
								{
									if(server_IP != NULL)
									{
										memset(config->serverIP, 0, strlen(config->serverIP));
										memcpy(config->serverIP, server_IP, length);
									}
									if(server_port != NULL)
									{
										memset(config->serverPort, 0, strlen(config->serverPort));
										memcpy(config->serverPort, server_port, lengthPort);
									}
									cmsDecStrToUInt(&update_Period, (const UINT8 *)update_period, lengthPeriod);
									config->lifeTime = update_Period;
									mwSetAndSaveAllDMConfig(config);
									validParam = 1;
								}
							}
						}
						free(server_IP);
						free(server_port);
						break;
					}
						
					case 2: 			/* AT+DMPCONFIG=2,key,pwd,imei	 */
					{
						APP_key = malloc(ECDMPCONFIG_1_KEY_STR_LEN+1);
						memset(APP_key, 0, (ECDMPCONFIG_1_KEY_STR_LEN+1));
						passWord = malloc(ECDMPCONFIG_2_PASSWD_STR_LEN+1);
						memset(passWord, 0, (ECDMPCONFIG_2_PASSWD_STR_LEN+1));
						tml_IMEI = malloc(ECDMPCONFIG_4_IMEI_STR_LEN+1);
						memset(tml_IMEI, 0, (ECDMPCONFIG_4_IMEI_STR_LEN+1));
						if((ret = atGetStrValue(pAtCmdReq->pParamList, 1, APP_key, ECDMPCONFIG_1_KEY_STR_LEN, &length , (CHAR *)ECDMPCONFIG_1_KEY_STR_DEF)) == AT_PARA_OK)
						{
							memset(config->appKey, 0, strlen(config->appKey));
							memcpy(config->appKey, APP_key, length);
							if((ret = atGetStrValue(pAtCmdReq->pParamList, 2, passWord, ECDMPCONFIG_2_PASSWD_STR_LEN, &length , (CHAR *)ECDMPCONFIG_2_PASSWD_STR_DEF)) == AT_PARA_OK)
							{
								memset(config->secret, 0, strlen(config->secret));
								memcpy(config->secret, passWord, length);
								if((ret = atGetStrValue(pAtCmdReq->pParamList, 3, if_type, ECDMPCONFIG_3_IF_STR_LEN, &lengthIf , (CHAR *)ECDMPCONFIG_3_IF_STR_DEF)) == AT_PARA_OK)
								{
									if((ret = atGetStrValue(pAtCmdReq->pParamList, 4, tml_IMEI, ECDMPCONFIG_4_IMEI_STR_LEN, &length , (CHAR *)ECDMPCONFIG_4_IMEI_STR_DEF)) == AT_PARA_OK)
									{
										memset(config->tmlIMEI, 0, strlen(config->tmlIMEI));
										memcpy(config->tmlIMEI, tml_IMEI, length);
										cmsDecStrToUInt(&if_Type, (const UINT8 *)if_type, lengthIf);
										config->ifType = if_Type;
										mwSetAndSaveAllDMConfig(config);
										validParam = 1;
									}
								}
							}
						}
						free(APP_key);
						free(passWord);
						free(tml_IMEI);
						break;
					}

					case 3: 			/* AT+DMPCONFIG=3,plmn,plmn,plmn   */
					{
						PLMN1 = malloc(ECDMPCONFIG_1_PLMM1_STR_LEN+1);
						memset(PLMN1, 0, (ECDMPCONFIG_1_PLMM1_STR_LEN+1));
						PLMN2 = malloc(ECDMPCONFIG_2_PLMM2_STR_LEN+1);
						memset(PLMN2, 0, (ECDMPCONFIG_2_PLMM2_STR_LEN+1));
						PLMN3 = malloc(ECDMPCONFIG_3_PLMM3_STR_LEN+1);
						memset(PLMN3, 0, (ECDMPCONFIG_3_PLMM3_STR_LEN+1));
						if((ret = atGetStrValue(pAtCmdReq->pParamList, 1, PLMN1, ECDMPCONFIG_1_PLMM1_STR_LEN, &length , (CHAR *)ECDMPCONFIG_1_PLMM1_STR_DEF)) == AT_PARA_OK)
						{
							memset(config->PLMN1, 0, strlen(config->PLMN1));
							memcpy(config->PLMN1, PLMN1, length);
							validParam = 1;
							if((ret = atGetStrValue(pAtCmdReq->pParamList, 2, PLMN2, ECDMPCONFIG_2_PLMM2_STR_LEN, &length , (CHAR *)ECDMPCONFIG_2_PLMM2_STR_DEF)) == AT_PARA_OK)
							{
								memset(config->PLMN2, 0, strlen(config->PLMN2));
								memcpy(config->PLMN2, PLMN2, length);
								validParam = 1;
								if((ret = atGetStrValue(pAtCmdReq->pParamList, 3, PLMN3, ECDMPCONFIG_3_PLMM3_STR_LEN, &length , (CHAR *)ECDMPCONFIG_3_PLMM3_STR_DEF)) == AT_PARA_OK)
								{
									memset(config->PLMN3, 0, strlen(config->PLMN3));
									memcpy(config->PLMN3, PLMN3, length);
									validParam = 1;
								}
							}
						}
						if(validParam == 1)
						{
							mwSetAndSaveAllDMConfig(config);
						}
						free(PLMN1);
						free(PLMN2);
						free(PLMN3);
						break;
					}
						
					case 4: 			/* AT+DMPCONFIG=4,(0-3)   */
					{
						if((ret = atGetStrValue(pAtCmdReq->pParamList, 1, query_opt, ECDMPCONFIG_1_QUERY_STR_LEN, &length , (CHAR *)ECDMPCONFIG_1_QUERY_STR_DEF)) == AT_PARA_OK)
						{
							cmsDecStrToUInt(&query_Opt, (const UINT8 *)query_opt, length);
							mwGetAllDMConfig(config);
							rspBuf = malloc(ECDMPCONFIG_RSPBUFF_LEN);
							memset(rspBuf, 0, ECDMPCONFIG_RSPBUFF_LEN);
							switch(query_Opt)
							{
								case 0:
									sprintf((char*)rspBuf, "%d,%d",query_Opt, config->mode);
									validParam = 2;
									break;
									
								case 1:
									sprintf((char*)rspBuf, "%d,%s,%s,%d",query_Opt, config->serverIP, config->serverPort, config->lifeTime);
									validParam = 2;
									break;

								case 2:
									sprintf((char*)rspBuf, "%d,%s,%04s***,%d,%s",query_Opt, config->appKey, config->secret, config->ifType, config->tmlIMEI);
									validParam = 2;
									break;

								case 3:
									if(config->PLMN1[0]!=0)
									{
										sprintf((char*)rspBuf, "%d,%s",query_Opt, config->PLMN1);
									}
									if(config->PLMN2[0]!=0)
									{
										sprintf((char*)rspBufTemp, ",%s",config->PLMN2);
										strcat(rspBuf, rspBufTemp);
									}	
									if(config->PLMN3[0]!=0)
									{
										memset(rspBufTemp, 0, 16);
										sprintf((char*)rspBufTemp, ",%s",config->PLMN3);
										strcat(rspBuf, rspBufTemp);
									}
									validParam = 2;
									break;
							}
						}
						break;
					}
						
					case 5: 			/* AT+DMPCONFIG=5,(0-4)   */
					{
						if((ret = atGetStrValue(pAtCmdReq->pParamList, 1, erase_opt, ECDMPCONFIG_1_ERASE_STR_LEN, &length , (CHAR *)ECDMPCONFIG_1_ERASE_STR_DEF)) == AT_PARA_OK)
						{
							cmsDecStrToUInt(&erase_Opt, (const UINT8 *)erase_opt, length);
							
							mwGetAllDMConfig(config);
							switch(erase_Opt)
							{
								case 0:
									config->mode = 0;
									mwSetAndSaveAllDMConfig(config);
									validParam = 1;
									break;
									
								case 1:
									memset(config->serverIP, 0, MID_WARE_IPV6_ADDR_LEN);
									memset(config->serverPort, 0, MID_WARE_DM_PORT_LEN);
									config->lifeTime = 0;
									mwSetAndSaveAllDMConfig(config);
									validParam = 1;
									break;

								case 2:
									memset(config->appKey, 0, MID_WARE_DM_APPKEY_LEN);
									memset(config->secret, 0, MID_WARE_DM_SECRET_LEN);
									config->ifType= 0;
									memset(config->tmlIMEI, 0, MID_WARE_DM_TML_IMEI_LEN);
									mwSetAndSaveAllDMConfig(config);
									validParam = 1;
									break;

								case 3:
									memset(config->PLMN1, 0, MID_WARE_DM_PLMN_LEN);
									memset(config->PLMN2, 0, MID_WARE_DM_PLMN_LEN);
									memset(config->PLMN3, 0, MID_WARE_DM_PLMN_LEN);
									mwSetAndSaveAllDMConfig(config);
									validParam = 1;
									break;

								case 4:
									config->mode = 0;
									memset(config->serverIP, 0, MID_WARE_IPV6_ADDR_LEN);
									memset(config->serverPort, 0, MID_WARE_DM_PORT_LEN);
									config->lifeTime = 0;
									memset(config->appKey, 0, MID_WARE_DM_APPKEY_LEN);
									memset(config->secret, 0, MID_WARE_DM_SECRET_LEN);
									config->ifType= 0;
									memset(config->tmlIMEI, 0, MID_WARE_DM_TML_IMEI_LEN);
									memset(config->PLMN1, 0, MID_WARE_DM_PLMN_LEN);
									memset(config->PLMN2, 0, MID_WARE_DM_PLMN_LEN);
									memset(config->PLMN3, 0, MID_WARE_DM_PLMN_LEN);
									mwSetAndSaveAllDMConfig(config);
									validParam = 1; 							
									break;
							}							
						}
						break;
					}

					case 6: 			/* AT+DMPCONFIG=6	*/
					{		
						rspBuf = malloc(16);
						memset(rspBuf, 0, 16);
						stat = cmccDmReadRegstat();
						sprintf((char*)rspBuf, "6,%d",stat);
						validParam = 2;
						break;
					}
				}
			}
			if(validParam == 1)
			{
				ret = atcReply(atHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
			}
			else if(validParam == 2)
			{
				ret = atcReply(atHandle, AT_RC_OK, ATC_SUCC_CODE, rspBuf);
				free(rspBuf);
			}
			else
			{
				ret = atcReply(atHandle, AT_RC_DM_ERROR, (DM_NOT_SUPPORT), NULL);
			}
			free(config);
			break;
		}

		default:
		{
			ret = atcReply(atHandle, AT_RC_DM_ERROR, (DM_NOT_SUPPORT), NULL);
			break;
		}
	}

	return ret;
}



/**
  \fn		   CmsRetId dmPCFGEX(const AtCmdInputContext *pAtCmdReq)
  \brief	   at cmd req function.check dm register status
  \param[in]   operaType
  \param[in]   pParamList
  \param[in]   paramMaxNum
  \param[in]   paramRealNum
  \param[in]   *handIdPtr
  \returns	   CmsRetId
*/
	CmsRetId dmPCFGEX(const AtCmdInputContext *pAtCmdReq)
	{
		CmsRetId ret = CMS_FAIL;
		CHAR *rspBuf = NULL;
		UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
		UINT32 operaType = (UINT32)pAtCmdReq->operaType;
		UINT16 length = 0;
		INT32 type;
		INT32 act;
		UINT8 *app_info = NULL;
		UINT8 *MAC = NULL;
		UINT8 *ROM = NULL;
		UINT8 *RAM = NULL;
		UINT8 *CPU = NULL;
		UINT8 *osSysVer = NULL;
		UINT8 *swVer = NULL;
		UINT8 *swName = NULL;
		UINT8 *VoLTE = NULL;
		UINT8 *net_type = NULL;
		UINT8 *account = NULL;
		UINT8 *phoneNum = NULL;
		UINT8 *location = NULL; 
		MidWareDmConfig *config = NULL;
		INT32 validParam = 0;
	
		switch (operaType)
		{
			case AT_TEST_REQ:			 /* AT+QDMPCFGEX=? */
				ret = atcReply(atHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+QDMPCFGEX: <type>,<act>[,[<parameter1>][,[<parameter2>][,[<parameter3>[,<parameter4>]]]]");
				break;
		
			case AT_SET_REQ:			 /* AT+QDMPCFGEX   */
			{
				config = malloc(sizeof(MidWareDmConfig));
				memset(config, 0, sizeof(MidWareDmConfig));
				mwGetAllDMConfig(config);
				if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &type, ECDMPCFGEX_0_TYPE_MIN, ECDMPCFGEX_0_TYPE_MAX, ECDMPCFGEX_0_TYPE_DEF)) == AT_PARA_OK)
				{
					if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &act, ECDMPCFGEX_1_ACT_MIN, ECDMPCFGEX_1_ACT_MAX, ECDMPCFGEX_1_ACT_DEF)) == AT_PARA_OK)
					{
						if(act == 1)/*read info*/
						{
							rspBuf = malloc(ECDMPCFGEX_RSPBUFF_LEN+18);
							memset(rspBuf, 0, ECDMPCFGEX_RSPBUFF_LEN+18);
							switch(type)
							{	
								case 0: 	 /* AT+QDMPCFGEX=0,1   */
									
									sprintf((char*)rspBuf, "+QDMPCFGEX: %d,%s",type,config->appInfo);
									break;
	
								case 1: 	 /* AT+QDMPCFGEX=1,1   */
									sprintf((char*)rspBuf, "+QDMPCFGEX: %d,%s",type,config->MAC);
									break;
									
								case 2: 	 /* AT+QDMPCFGEX=2,1   */
									sprintf((char*)rspBuf, "+QDMPCFGEX: %d,%s,%s,%s,%s",type, config->ROM, config->RAM, config->CPU, config->osSysVer);
									//sprintf((char*)rspBuf, "+QDMPCFGEX: %d,%s,%s,%s,%s",type, "4M", "256K", "Eigencomm", "freeRtos");
									break;
									
								case 3: 	 /* AT+QDMPCFGEX=3,1   */
									sprintf((char*)rspBuf, "+QDMPCFGEX: %d,%s,%s",type, config->swVer, config->swName);
									//sprintf((char*)rspBuf, "+QDMPCFGEX: %d,%s,%s",type, "V1.0", "EC");
									break;
									
								case 4: 	 /* AT+QDMPCFGEX=4,1   */
									sprintf((char*)rspBuf, "+QDMPCFGEX: %d,%s,%s,%s,%s",type, config->VoLTE, config->netType, config->account, config->phoneNum);
									//sprintf((char*)rspBuf, "+QDMPCFGEX: %d,%s,%s,%s,%s",type, "off", "NB-IOT", config->account, config->phoneNum);
									break;
	
								case 5: 	 /* AT+DMPCFGEX=5,1   */
									sprintf((char*)rspBuf, "+QDMPCFGEX: %d,%s",type,config->location);
									break;
							}
							ret = atcReply(atHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)rspBuf);
							free(rspBuf);
							free(config);
							break;
						}
						else if(act == 2)/*clean info*/
						{
							switch(type)
							{	
								case 0: 	 /* AT+QDMPCFGEX=0,2   */
									memset(config->appInfo, 0, MID_WARE_DM_APP_INFO_LEN);
									validParam = 1;
									break;
	
								case 1: 	 /* AT+QDMPCFGEX=1,2   */
									memset(config->MAC, 0, MID_WARE_DM_MAC_LEN);
									validParam = 1;
									break;
									
								case 2: 	 /* AT+QDMPCFGEX=2,2   */
									memset(config->ROM, 0, MID_WARE_DM_ROM_LEN);
									memset(config->RAM, 0, MID_WARE_DM_RAM_LEN);
									memset(config->CPU, 0, MID_WARE_DM_CPU_LEN);
									memset(config->osSysVer, 0, MID_WARE_DM_OSSYSVER_LEN);
									validParam = 1;
									break;
									
								case 3: 	 /* AT+QDMPCFGEX=3,2   */
									memset(config->swVer, 0, MID_WARE_DM_SWVER_LEN);
									memset(config->swName, 0, MID_WARE_DM_SWNAME_LEN);
									validParam = 1;
									break;
									
								case 4: 	 /* AT+QDMPCFGEX=4,2   */
									memset(config->VoLTE, 0, MID_WARE_DM_VOLTE_LEN);
									memset(config->netType, 0, MID_WARE_DM_NET_TYPE_LEN);
									memset(config->account, 0, MID_WARE_DM_ACCOUNT_LEN);
									memset(config->phoneNum, 0, MID_WARE_DM_PHONE_NUM_LEN);
									validParam = 1;
									break;
	
								case 5: 	 /* AT+QDMPCFGEX=5,2   */
									memset(config->location, 0, MID_WARE_DM_LOCATION_LEN);
									validParam = 1;
									break;
							}
							if(validParam == 0)
							{
								ret = atcReply(atHandle, AT_RC_ERROR, DM_NOT_SUPPORT, NULL);
							}
							else
							{
								mwSetAndSaveAllDMConfig(config);
								ret = atcReply(atHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
							}
							free(config);
							break;
						}
						else if(act == 0)/*act == 0, set info*/
						{
							switch(type)
							{
								case 0:
								{
									
									app_info = malloc(ECDMPCFGEX_2_APP_STR_LEN+1);
									memset(app_info, 0, (ECDMPCFGEX_2_APP_STR_LEN+1));
									if((ret = atGetStrValue(pAtCmdReq->pParamList, 2, app_info, ECDMPCFGEX_2_APP_STR_LEN, &length , (CHAR *)ECDMPCFGEX_2_APP_STR_DEF)) == AT_PARA_OK)
									{
										memcpy(config->appInfo, app_info, length);
										mwSetAndSaveAllDMConfig(config);
										validParam = 1;
									}
									free(app_info);
									
									break;
								}
									
								case 1:
								{
									
									MAC = malloc(ECDMPCFGEX_2_MAC_STR_LEN+1);
									memset(MAC, 0, (ECDMPCFGEX_2_MAC_STR_LEN+1));
									if((ret = atGetStrValue(pAtCmdReq->pParamList, 2, MAC, ECDMPCFGEX_2_MAC_STR_LEN, &length , (CHAR *)ECDMPCFGEX_2_MAC_STR_DEF)) == AT_PARA_OK)
									{
										memcpy(config->MAC, MAC, length);
										mwSetAndSaveAllDMConfig(config);
										validParam = 1;
									}
									free(MAC);
									
									break;
								}
									
								case 2:
								{
									
									ROM = malloc(ECDMPCFGEX_2_ROM_STR_LEN+1);
									memset(ROM, 0, (ECDMPCFGEX_2_ROM_STR_LEN+1));
									RAM = malloc(ECDMPCFGEX_3_RAM_STR_LEN+1);
									memset(RAM, 0, (ECDMPCFGEX_3_RAM_STR_LEN+1));
									CPU = malloc(ECDMPCFGEX_4_CPU_STR_LEN+1);
									memset(CPU, 0, (ECDMPCFGEX_4_CPU_STR_LEN+1));
									osSysVer = malloc(ECDMPCFGEX_5_OSSYSVER_STR_LEN+1);
									memset(osSysVer, 0, (ECDMPCFGEX_5_OSSYSVER_STR_LEN+1));
									if((ret = atGetStrValue(pAtCmdReq->pParamList, 2, ROM, ECDMPCFGEX_2_ROM_STR_LEN, &length , (CHAR *)ECDMPCFGEX_2_ROM_STR_DEF)) == AT_PARA_OK)
									{
										memcpy(config->ROM, ROM, length);
										if((ret = atGetStrValue(pAtCmdReq->pParamList, 3, RAM, ECDMPCFGEX_3_RAM_STR_LEN, &length , (CHAR *)ECDMPCFGEX_3_RAM_STR_DEF)) == AT_PARA_OK)
										{
											memcpy(config->RAM, RAM, length);
											if((ret = atGetStrValue(pAtCmdReq->pParamList, 4, CPU, ECDMPCFGEX_4_CPU_STR_LEN, &length , (CHAR *)ECDMPCFGEX_4_CPU_STR_DEF)) == AT_PARA_OK)
											{
												memcpy(config->CPU, CPU, length);
												if((ret = atGetStrValue(pAtCmdReq->pParamList, 5, osSysVer, ECDMPCFGEX_5_OSSYSVER_STR_LEN, &length , (CHAR *)ECDMPCFGEX_5_OSSYSVER_STR_DEF)) == AT_PARA_OK)
												{
													memcpy(config->osSysVer, osSysVer, length);
													mwSetAndSaveAllDMConfig(config);
													validParam = 1;
												}
											}
										}
									}
									free(ROM);
									free(RAM);
									free(CPU);
									free(osSysVer);
									
									break;
								}
							
								case 3:
								{
									
									swVer = malloc(ECDMPCFGEX_2_SWVER_STR_LEN+1);
									memset(swVer, 0, (ECDMPCFGEX_2_SWVER_STR_LEN+1));
									swName = malloc(ECDMPCFGEX_3_SWNAME_STR_LEN+1);
									memset(swName, 0, (ECDMPCFGEX_3_SWNAME_STR_LEN+1));
									if((ret = atGetStrValue(pAtCmdReq->pParamList, 2, swVer, ECDMPCFGEX_2_SWVER_STR_LEN, &length , (CHAR *)ECDMPCFGEX_2_SWVER_STR_DEF)) == AT_PARA_OK)
									{
										memcpy(config->swVer, swVer, length);
										if((ret = atGetStrValue(pAtCmdReq->pParamList, 3, swName, ECDMPCFGEX_3_SWNAME_STR_LEN, &length , (CHAR *)ECDMPCFGEX_3_SWNAME_STR_DEF)) == AT_PARA_OK)
										{
											memcpy(config->swName, swName, length);
											mwSetAndSaveAllDMConfig(config);
											validParam = 1;
										}
									}
									free(swVer);
									free(swName);
									
									break;
								}
									
								case 4:
								{
										
									VoLTE = malloc(ECDMPCFGEX_2_VOLTE_STR_LEN+1);
									memset(VoLTE, 0, (ECDMPCFGEX_2_VOLTE_STR_LEN+1));
									net_type = malloc(ECDMPCFGEX_3_NET_STR_LEN+1);
									memset(net_type, 0, (ECDMPCFGEX_3_NET_STR_LEN+1));
									account = malloc(ECDMPCFGEX_4_ACCOUNT_STR_LEN+1);
									memset(account, 0, (ECDMPCFGEX_4_ACCOUNT_STR_LEN+1));
									phoneNum = malloc(ECDMPCFGEX_5_PHONENUM_STR_LEN+1);
									memset(phoneNum, 0, (ECDMPCFGEX_5_PHONENUM_STR_LEN+1));
									if((ret = atGetStrValue(pAtCmdReq->pParamList, 2, VoLTE, ECDMPCFGEX_2_VOLTE_STR_LEN, &length , (CHAR *)ECDMPCFGEX_2_VOLTE_STR_DEF)) == AT_PARA_OK)
									{
										memcpy(config->VoLTE, VoLTE, length);
										if((ret = atGetStrValue(pAtCmdReq->pParamList, 3, net_type, ECDMPCFGEX_3_NET_STR_LEN, &length , (CHAR *)ECDMPCFGEX_3_NET_STR_DEF)) == AT_PARA_OK)
										{
											memcpy(config->netType, net_type, length);
											if((ret = atGetStrValue(pAtCmdReq->pParamList, 4, account, ECDMPCFGEX_4_ACCOUNT_STR_LEN, &length , (CHAR *)ECDMPCFGEX_4_ACCOUNT_STR_DEF)) == AT_PARA_OK)
											{
												memset(config->account, 0, strlen(config->account));
												memcpy(config->account, account, length);
												if((ret = atGetStrValue(pAtCmdReq->pParamList, 5, phoneNum, ECDMPCFGEX_5_PHONENUM_STR_LEN, &length , (CHAR *)ECDMPCFGEX_5_PHONENUM_STR_DEF)) == AT_PARA_OK)
												{
													memset(config->phoneNum, 0, strlen(config->phoneNum));
													memcpy(config->phoneNum, phoneNum, length);
													mwSetAndSaveAllDMConfig(config);
													validParam = 1;
												}
											}
										}
									}
									free(VoLTE);
									free(net_type);
									free(account);
									free(phoneNum);
									break;
								}
									
								case 5:
								{
									
									location = malloc(ECDMPCFGEX_2_LOCATION_STR_LEN+1);
									memset(location, 0, (ECDMPCFGEX_2_LOCATION_STR_LEN+1));
									if((ret = atGetStrValue(pAtCmdReq->pParamList, 2, location, ECDMPCFGEX_2_LOCATION_STR_LEN, &length , (CHAR *)ECDMPCFGEX_2_LOCATION_STR_DEF)) == AT_PARA_OK)
									{
										memcpy(config->location, location, length);
										mwSetAndSaveAllDMConfig(config);
										validParam = 1;
									}
									free(location);
									
									break;
								}
							}
						}
					}
				}
				if(validParam == 1)
				{
					ret = atcReply(atHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
				}
				else
				{
					ret = atcReply(atHandle, AT_RC_DM_ERROR, (DM_NOT_SUPPORT), NULL);
				}
				free(config);
				break;
			}
	
			default:
			{
				ret = atcReply(atHandle, AT_RC_DM_ERROR, ( DM_NOT_SUPPORT), NULL);
				break;
			}
		}
	
		return ret;
	}


#else
// ******************************  MeiG KT add for BC260Y 2022.09.01  mid ********************************
/**
  \fn          CmsRetId dmAUTOREG(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   pParamList
  \param[in]   paramMaxNum
  \param[in]   paramRealNum
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId dmQSREGENABLE(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    INT32 autoRegEnableFlag = 0xff;
    INT32 autoRegFlag = 0xff;
    INT32 autoRegRang = 0;
    INT32 autoRegLastTime = 0;
    CHAR RspBuf[QSREGENABLE_STR_LEN] = {0};
    UINT8 paraStr[QSREGENABLE_0_STR_LEN] = {0};
    MidWareDmConfig *config = NULL;
    CHAR *model = NULL;
    CHAR *swver = NULL;
    CHAR *regAck = NULL;
    UINT16 length = 0;

    switch (operaType)
    {
        case AT_TEST_REQ:            /* AT+AUTOREGCFG=? */
        case AT_READ_REQ:            /* AT+AUTOREGCFG?  */
        {
            autoRegEnableFlag = mwGetEcAutoRegEnableFlag();
            if((autoRegEnableFlag == 1)||(autoRegEnableFlag == 0))
            {
                sprintf((char*)RspBuf, "+QSREGENABLE: the switch of auto reg is closed");
            }
            else if(autoRegEnableFlag == 2)
            {
                sprintf((char*)RspBuf, "+QSREGENABLE: the switch of auto reg is opened");
            }
            else
            {
                sprintf((char*)RspBuf, "+QSREGENABLE: the switch of auto reg is unknown status");
            }
            atcReply(atHandle, AT_RC_CONTINUE, ATC_SUCC_CODE, RspBuf);

            memset(RspBuf, 0, QSREGENABLE_STR_LEN);
            autoRegEnableFlag = mwGetCuccAutoRegEnableFlag();
            autoRegFlag = mwGetCuccAutoRegFlag();
            autoRegRang = mwGetCuccAutoRegRang();
            autoRegLastTime = mwGetCuccAutoRegLastRegTime();
            if(autoRegRang > 0)
            {
                autoRegRang = autoRegRang/60;
            }

            if((autoRegEnableFlag == 1)||(autoRegEnableFlag == 0))
            {
                if((autoRegFlag == 1)||(autoRegFlag == 0)) /* no register */
                {
                    sprintf((char*)RspBuf, "+QSREGENABLE: CUCC,disable,non register,%d,%d",autoRegRang,autoRegLastTime);
                }
                else if(autoRegFlag == 2)
                {
                    sprintf((char*)RspBuf, "+QSREGENABLE: CUCC,disable,have register,%d,%d",autoRegRang,autoRegLastTime);
                }
                else
                {
                    ret = atcReply(atHandle, AT_RC_DM_ERROR, DM_GET_VAL_ERROR, NULL);
                    break;
                }
            }
            else if(autoRegEnableFlag == 2)
            {
                if((autoRegFlag == 1)||(autoRegFlag == 0)) /* no register */
                {
                    sprintf((char*)RspBuf, "+QSREGENABLE: CUCC,enable,non register,%d,%d",autoRegRang,autoRegLastTime);
                }
                else if(autoRegFlag == 2)
                {
                    sprintf((char*)RspBuf, "+QSREGENABLE: CUCC,enable,have register,%d,%d",autoRegRang,autoRegLastTime);
                }
                else
                {
                    ret = atcReply(atHandle, AT_RC_DM_ERROR, DM_GET_VAL_ERROR, NULL);
                    break;
                }
            }
            atcReply(atHandle, AT_RC_CONTINUE, ATC_SUCC_CODE, RspBuf);

            memset(RspBuf, 0, QSREGENABLE_STR_LEN);
            autoRegEnableFlag = mwGetCtccAutoRegEnableFlag();
            autoRegFlag = mwGetCtccAutoRegFlag();
            if((autoRegEnableFlag == 1)||(autoRegEnableFlag == 0))
            {
                if((autoRegFlag == 1)||(autoRegFlag == 0)) /* no register */
                {
                    sprintf((char*)RspBuf, "+QSREGENABLE: CTCC,disable,non register");
                }
                else if(autoRegFlag == 2)
                {
                    sprintf((char*)RspBuf, "+QSREGENABLE: CTCC,disable,have register");
                }
                else
                {
                    ret = atcReply(atHandle, AT_RC_DM_ERROR, DM_GET_VAL_ERROR, NULL);
                    break;
                }
            }
            else if(autoRegEnableFlag == 2)
            {
                if((autoRegFlag == 1)||(autoRegFlag == 0)) /* no register */
                {
                    sprintf((char*)RspBuf, "+QSREGENABLE: CTCC,enable,non register");
                }
                else if(autoRegFlag == 2)
                {
                    sprintf((char*)RspBuf, "+QSREGENABLE: CTCC,enable,have register");
                }
                else
                {
                    ret = atcReply(atHandle, AT_RC_DM_ERROR, DM_GET_VAL_ERROR, NULL);
                    break;
                }
            }

            atcReply(atHandle, AT_RC_CONTINUE, ATC_SUCC_CODE, RspBuf);

            memset(RspBuf, 0, QSREGENABLE_STR_LEN);
            config = malloc(sizeof(MidWareDmConfig));
            memset(config, 0, sizeof(MidWareDmConfig));
            
            mwGetAllDMConfig(config);
            autoRegEnableFlag = config->mode;
            autoRegFlag = config->test;
            if(autoRegEnableFlag == 0)
            {
                if(autoRegFlag == 0) /* commercial platform */
                {
                    sprintf((char*)RspBuf, "+QSREGENABLE: CMCC,disable,%d,%s,%s,commercial platform", config->lifeTime/60, config->appKey, config->secret);
                }
                else if(autoRegFlag == 1) /* test platform */
                {
                    sprintf((char*)RspBuf, "+QSREGENABLE: CMCC,disable,%d,%s,%s,test platform", config->lifeTime/60, config->appKey, config->secret);
                }
                else
                {
                    ret = atcReply(atHandle, AT_RC_DM_ERROR, DM_GET_VAL_ERROR, NULL);
                    free(config);
                    break;
                }
            }
            else if(autoRegEnableFlag == 1)
            {
                if(autoRegFlag == 0) /* commercial platform */
                {
                    sprintf((char*)RspBuf, "+QSREGENABLE: CMCC,enable,%d,%s,%s,commercial platform", config->lifeTime/60, config->appKey, config->secret);
                }
                else if(autoRegFlag == 1) /* test platform */
                {
                    sprintf((char*)RspBuf, "+QSREGENABLE: CMCC,enable,%d,%s,%s,test platform", config->lifeTime/60, config->appKey, config->secret);
                }
                else
                {
                    ret = atcReply(atHandle, AT_RC_DM_ERROR, DM_GET_VAL_ERROR, NULL);
                    free(config);
                    break;
                }
            }
            atcReply(atHandle, AT_RC_CONTINUE, ATC_SUCC_CODE, RspBuf);

            ret = atcReply(atHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
            free(config);
            break;
        }

        case AT_SET_REQ:              /* AT+AUTOREGCFG= */
        {
            if((ret = atGetStrValue(pAtCmdReq->pParamList, 0, paraStr, QSREGENABLE_0_STR_LEN, &length , (CHAR *)QSREGENABLE_0_STR_DEF)) != AT_PARA_ERR)
            {
                if(strncasecmp((const CHAR*)paraStr, "alldisable", strlen("alldisable")) == 0)
                {
                    mwSetEcAutoRegEnableFlag(1);
                }
                else if(strncasecmp((const CHAR*)paraStr, "allenable", strlen("allenable")) == 0)
                {
                    mwSetEcAutoRegEnableFlag(2);
                }
                else if(strncasecmp((const CHAR*)paraStr, "custinfo", strlen("custinfo")) == 0)
                {
                    model = (CHAR *)mwGetEcAutoRegModel();
                    swver = (CHAR *)mwGetEcAutoRegSwver();
                    regAck = (CHAR *)mwGetEcAutoRegAckPrint();
                    sprintf((char*)RspBuf, "+QSREGENABLE: %s, %s, %s",model,swver,regAck);
                    ret = atcReply(atHandle, AT_RC_OK, ATC_SUCC_CODE, RspBuf);
                    break;
                }
                else if(strncasecmp((const CHAR*)paraStr, "model", strlen("model")) == 0)
                {
                    memset(paraStr, 0, QSREGENABLE_0_STR_LEN);
                    if((ret = atGetStrValue(pAtCmdReq->pParamList, 1, paraStr, QSREGENABLE_1_STR_LEN, &length , (CHAR *)QSREGENABLE_1_STR_DEF)) != AT_PARA_ERR)
                    {
                        if(paraStr != NULL)
                        {
                            mwSetEcAutoRegModel((UINT8 *)paraStr);
                        }
                        else
                        {
                            ret = atcReply(atHandle, AT_RC_DM_ERROR, ( DM_PARAM_ERROR), NULL);
                            break;
                        }
                    }
                }
                else if(strncasecmp((const CHAR*)paraStr, "swver", strlen("swver")) == 0)
                {
                    memset(paraStr, 0, QSREGENABLE_0_STR_LEN);
                    if((ret = atGetStrValue(pAtCmdReq->pParamList, 1, paraStr, QSREGENABLE_1_STR_LEN, &length , (CHAR *)QSREGENABLE_1_STR_DEF)) != AT_PARA_ERR)
                    {
                        if(paraStr != NULL)
                        {
                            mwSetEcAutoRegSwver((UINT8 *)paraStr);
                        }
                        else
                        {
                            ret = atcReply(atHandle, AT_RC_DM_ERROR, ( DM_PARAM_ERROR), NULL);
                            break;
                        }
                    }
                }
                else if(strncasecmp((const CHAR*)paraStr, "ack", strlen("ack")) == 0)
                {
                    memset(paraStr, 0, QSREGENABLE_0_STR_LEN);
                    if((ret = atGetStrValue(pAtCmdReq->pParamList, 1, paraStr, QSREGENABLE_1_STR_LEN, &length , (CHAR *)QSREGENABLE_1_STR_DEF)) != AT_PARA_ERR)
                    {
                        if(paraStr != NULL)
                        {
                            mwSetEcAutoRegAckPrint((UINT8 *)paraStr);
                        }
                        else
                        {
                            ret = atcReply(atHandle, AT_RC_DM_ERROR, ( DM_PARAM_ERROR), NULL);
                            break;
                        }
                    }
                }
                else if(strncasecmp((const CHAR*)paraStr, "cucc", strlen("cucc")) == 0)
                {
                    memset(paraStr, 0, QSREGENABLE_0_STR_LEN);
                    if((ret = atGetStrValue(pAtCmdReq->pParamList, 1, paraStr, QSREGENABLE_1_STR_LEN, &length , (CHAR *)QSREGENABLE_1_STR_DEF)) != AT_PARA_ERR)
                    {
                        if(strncasecmp((const CHAR*)paraStr, "disable", strlen("disable")) == 0)
                        {
                            autoRegEnableFlag = 1;
                            mwSetCuccAutoRegEnableFlag(autoRegEnableFlag);
                        }
                        else if(strncasecmp((const CHAR*)paraStr, "enable", strlen("enable")) == 0)
                        {
                            autoRegEnableFlag = 2;
                            mwSetCuccAutoRegEnableFlag(autoRegEnableFlag);
                        }
                        else if(strncasecmp((const CHAR*)paraStr, "cleanFlag", strlen("cleanFlag")) == 0)
                        {
                            autoRegFlag = 1;
                            mwSetCuccAutoRegFlag(autoRegFlag);
                        }
                        else if(strncasecmp((const CHAR*)paraStr, "setFlag", strlen("setFlag")) == 0)
                        {
                            autoRegFlag = 2;
                            mwSetCuccAutoRegFlag(autoRegFlag);
                        }
                        else if(strncasecmp((const CHAR*)paraStr, "setRang", strlen("setRang")) == 0)
                        {
                            if((ret = atGetNumValue(pAtCmdReq->pParamList, 2, &autoRegRang, QSREGENABLE_2_MIN, QSREGENABLE_2_MAX, QSREGENABLE_2_DEF)) != AT_PARA_ERR)
                            {
                                mwSetCuccAutoRegRang(autoRegRang*60); /*autoRegRang is min, so it transt to secs */
                            }
                        }
                        else if(strncasecmp((const CHAR*)paraStr, "setLastRegTime", strlen("setLastRegTime")) == 0)
                        {
                            if((ret = atGetNumValue(pAtCmdReq->pParamList, 2, &autoRegLastTime, QSREGENABLE_2_MIN, QSREGENABLE_2_MAX, QSREGENABLE_2_DEF)) != AT_PARA_ERR)
                            {
                                mwSetCuccAutoRegLastRegTime(autoRegLastTime);
                            }
                        }
                        else
                        {
                            ret = atcReply(atHandle, AT_RC_DM_ERROR, ( DM_PARAM_ERROR), NULL);
                            break;
                        }
                    }
                }
                else if(strncasecmp((const CHAR*)paraStr, "ctcc", strlen("ctcc")) == 0)
                {
                    memset(paraStr, 0, QSREGENABLE_0_STR_LEN);
                    if((ret = atGetStrValue(pAtCmdReq->pParamList, 1, paraStr, QSREGENABLE_1_STR_LEN, &length , (CHAR *)QSREGENABLE_1_STR_DEF)) != AT_PARA_ERR)
                    {
                        if(strncasecmp((const CHAR*)paraStr, "disable", strlen("disable")) == 0)
                        {
                            autoRegEnableFlag = 1;
                            mwSetCtccAutoRegEnableFlag(autoRegEnableFlag);
                        }
                        else if(strncasecmp((const CHAR*)paraStr, "enable", strlen("enable")) == 0)
                        {
                            autoRegEnableFlag = 2;
                            mwSetCtccAutoRegEnableFlag(autoRegEnableFlag);
                        }
                        else if(strncasecmp((const CHAR*)paraStr, "cleanFlag", strlen("cleanFlag")) == 0)
                        {
                            autoRegFlag = 1;
                            mwSetCtccAutoRegFlag(autoRegFlag);
                        }
                        else if(strncasecmp((const CHAR*)paraStr, "setFlag", strlen("setFlag")) == 0)
                        {
                            autoRegFlag = 2;
                            mwSetCtccAutoRegFlag(autoRegFlag);
                        }
                        else
                        {
                            ret = atcReply(atHandle, AT_RC_DM_ERROR, ( DM_PARAM_ERROR), NULL);
                            break;
                        }
                    }
                }
                else if(strncasecmp((const CHAR*)paraStr, "cmcc", strlen("cmcc")) == 0)
                {
                    config = malloc(sizeof(MidWareDmConfig));
                    memset(config, 0, sizeof(MidWareDmConfig));
                    
                    mwGetAllDMConfig(config);
                    memset(paraStr, 0, QSREGENABLE_0_STR_LEN);
                    if((ret = atGetStrValue(pAtCmdReq->pParamList, 1, paraStr, QSREGENABLE_1_STR_LEN, &length , (CHAR *)QSREGENABLE_1_STR_DEF)) != AT_PARA_ERR)
                    {
                        if(strncasecmp((const CHAR*)paraStr, "disable", strlen("disable")) == 0)
                        {
                            config->mode = 0;
                            mwSetAndSaveAllDMConfig(config);
                        }
                        else if(strncasecmp((const CHAR*)paraStr, "enable", strlen("enable")) == 0)
                        {
                            config->mode = 1;
                            mwSetAndSaveAllDMConfig(config);
                        }
                        else if(strncasecmp((const CHAR*)paraStr, "lifeTime", strlen("lifeTime")) == 0)
                        {
                            if((ret = atGetNumValue(pAtCmdReq->pParamList, 2, &autoRegRang, QSREGENABLE_2_LIFETIME_MIN, QSREGENABLE_2_LIFETIME_MAX, QSREGENABLE_2_LIFETIME_DEF)) != AT_PARA_ERR)
                            {
                                config->lifeTime = autoRegRang*60;
                                mwSetAndSaveAllDMConfig(config);
                            }
                        }
                        else if(strncasecmp((const CHAR*)paraStr, "appKey", strlen("appKey")) == 0)
                        {
                            if((ret = atGetStrValue(pAtCmdReq->pParamList, 2, (UINT8 *)config->appKey, QSREGENABLE_2_APPKEY_STR_LEN, &length , (CHAR *)QSREGENABLE_2_APPKEY_STR_DEF)) != AT_PARA_ERR)
                            {
                                mwSetAndSaveAllDMConfig(config);
                            }
                        }
                        else if(strncasecmp((const CHAR*)paraStr, "secret", strlen("secret")) == 0)
                        {
                            if((ret = atGetStrValue(pAtCmdReq->pParamList, 2, (UINT8 *)config->secret, QSREGENABLE_2_SECRET_STR_LEN, &length , (CHAR *)QSREGENABLE_2_SECRET_STR_DEF)) != AT_PARA_ERR)
                            {
                                mwSetAndSaveAllDMConfig(config);
                            }
                        }
                        else if(strncasecmp((const CHAR*)paraStr, "platform", strlen("platform")) == 0)
                        {
                            if((ret = atGetNumValue(pAtCmdReq->pParamList, 2, &autoRegRang, QSREGENABLE_2_TEST_MIN, QSREGENABLE_2_TEST_MAX, QSREGENABLE_2_TEST_DEF)) != AT_PARA_ERR)
                            {
                                config->test = autoRegRang;
                                mwSetAndSaveAllDMConfig(config);
                            }
                        }
                        else
                        {
                            ret = atcReply(atHandle, AT_RC_DM_ERROR, ( DM_PARAM_ERROR), NULL);
                            free(config);
                            break;
                        }
                    }
                    free(config);
                }
                else
                {
                    ret = atcReply(atHandle, AT_RC_DM_ERROR, ( DM_PARAM_ERROR), NULL);
                    break;
                }
            }
            else
            {
                ret = atcReply(atHandle, AT_RC_DM_ERROR, ( DM_PARAM_ERROR), NULL);
                break;
            }
            ret = atcReply(atHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
            break;
        }

        default:
        {
            ret = atcReply(atHandle, AT_RC_DM_ERROR, ( DM_NOT_SUPPORT), NULL);
            break;
        }
    }

    return ret;
}
#endif
// ******************************  MeiG KT add for BC260Y 2022.09.01  end ********************************

CmsRetId  mmQCCLK(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;
    CHAR atRspBuf[32] = {0};
    CHAR utcTime[ATC_QCCLK_0_STR_MAX_LEN] = {0};
    UINT16  length = 0;
    OsaUtcTimeTValue *utcTimePtr = NULL;
    UINT32 Timer1 = 0;
    UINT32 Timer2 = 0;
    CHAR *timePtr = NULL;
    CHAR *timeTempPtr = NULL;
    UINT32 len = 0;
    UINT32 yy = 0;
    UINT32 MM = 0;
    UINT32 dd = 0;
    UINT32 hh = 0;
    UINT32 mm = 0;
    UINT32 ss = 0;
    INT32 zz = 0;
    INT32 zzFlag = 0xff;
    UINT32 i = 0;
    #ifdef FEATURE_REF_AT_ENABLE
    UINT8  atChanId = AT_GET_HANDLER_CHAN_ID(atHandle);
    UINT32 NITZ_Flag = 0;
    #endif
    switch (operaType)
    {
        case AT_TEST_REQ:          /* AT+QCCLK=? */
        {
            ret = atcReply(atHandle, AT_RC_OK, 0, NULL);
            break;
        }

        case AT_READ_REQ:             /* AT+QCCLK?  */
        {            
            utcTimePtr = OsaSystemTimeReadUtc();
            if(utcTimePtr != NULL)
            {                 
                sprintf(atRspBuf, "+QCCLK:%02d/%02d/%02d,%02d:%02d:%02d+%02d", ((utcTimePtr->UTCtimer1>>16)&0xffff)-2000, (utcTimePtr->UTCtimer1>>8)&0xff, utcTimePtr->UTCtimer1&0xff,
                          (utcTimePtr->UTCtimer2>>24)&0xff, (utcTimePtr->UTCtimer2>>16)&0xff, (utcTimePtr->UTCtimer2>>8)&0xff, (utcTimePtr->timeZone));                
              
                ret = atcReply(atHandle, AT_RC_OK, 0, atRspBuf);
            }
            else
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_BC26_OPERATION_NOT_ALLOWED, NULL);
            }

            break;
        }

        case AT_SET_REQ:             /* AT+QCCLK=  */
        {
            
            #ifdef FEATURE_REF_AT_ENABLE
            NITZ_Flag = mwAonGetAtChanConfigItemValue(atChanId, MID_WARE_AT_CHAN_NITZ_TIME_ZONE_CFG);
            if(NITZ_Flag == 1)  /* add for ref nitz cmd*/
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_BC26_OPERATION_NOT_ALLOWED, NULL);
                break;
            }
            #endif
           
            if(atGetStrValue(pParamList, 0, (UINT8 *)utcTime, ATC_QCCLK_0_STR_MAX_LEN, &length, ATC_QCCLK_0_STR_DEFAULT) != AT_PARA_ERR)
            {
                if(length != 0)
                {
                    timePtr = utcTime;
                    timeTempPtr = strchr(timePtr, '/');
                    len = timeTempPtr - timePtr;
                    if(len > 2)
                    {
                        ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_BC26_OPERATION_NOT_ALLOWED, NULL);
                        return ret;
                    }

                    for(i=0; i<len; i++)
                    {
                        if ((timePtr[i] >= '0') && (timePtr[i] <= '9'))
                        {
                            yy = (10 * yy) + (timePtr[i] - '0');
                        }
                        else
                        {
                            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_BC26_OPERATION_NOT_ALLOWED, NULL);
                            return ret;
                        }
                    }

                    yy += 2000;
                    
                    if((yy < 2000)||(yy > 2099))  /*smaller than 2000 year, or larger than 2099 year*/
                    {
                        ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_BC26_OPERATION_NOT_ALLOWED, NULL);
                        return ret;
                    }
                    
                    timePtr = timeTempPtr + 1;
                    timeTempPtr = strchr(timePtr, '/');
                    len = timeTempPtr - timePtr;
                    for(i=0; i<len; i++)
                    {
                        if ((timePtr[i] >= '0') && (timePtr[i] <= '9'))
                        {
                            MM = (10 * MM) + (timePtr[i] - '0');
                        }
                        else
                        {
                            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_BC26_OPERATION_NOT_ALLOWED, NULL);
                            return ret;
                        }
                    }
                    if(MM == 0 || MM > 12)
                    {
                        ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_BC26_OPERATION_NOT_ALLOWED, NULL);
                        return ret;
                    }
                    
                    timePtr = timeTempPtr + 1;
                    timeTempPtr = strchr(timePtr, ',');
                    len = timeTempPtr - timePtr;
                    for(i=0; i<len; i++)
                    {
                        if ((timePtr[i] >= '0') && (timePtr[i] <= '9'))
                        {
                            dd = (10 * dd) + (timePtr[i] - '0');
                        }
                        else
                        {
                            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_BC26_OPERATION_NOT_ALLOWED, NULL);
                            return ret;
                        }
                    }

                    /*case :20XX/2/30 is invalid*/
                    if((MM == 2 && dd >= 30) || dd == 0 || dd > 31)
                    {
                        ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_BC26_OPERATION_NOT_ALLOWED, NULL);
                        return ret;
                    }
                    /*case :2011/2/29 is invalid*/
                    if((yy%4 != 0) && (MM == 2) && (dd >= 29))
                    {
                        ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_BC26_OPERATION_NOT_ALLOWED, NULL);
                        return ret;
                    }
                   
                    timePtr = timeTempPtr + 1;
                    timeTempPtr = strchr(timePtr, ':');
                    len = timeTempPtr - timePtr;
                    for(i=0; i<len; i++)
                    {
                        if ((timePtr[i] >= '0') && (timePtr[i] <= '9'))
                        {
                            hh = (10 * hh) + (timePtr[i] - '0');
                        }
                        else
                        {
                            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_BC26_OPERATION_NOT_ALLOWED, NULL);
                            return ret;
                        }
                    }
                    if(hh > 23)
                    {
                        ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_BC26_OPERATION_NOT_ALLOWED, NULL);
                        return ret;
                    }
                   
                    timePtr = timeTempPtr + 1;
                    if(*timePtr == ' ')
                    {
                        timePtr++;
                    }
                    timeTempPtr = strchr(timePtr, ':');
                    len = timeTempPtr - timePtr;
                    for(i=0; i<len; i++)
                    {
                        if ((timePtr[i] >= '0') && (timePtr[i] <= '9'))
                        {
                            mm = (10 * mm) + (timePtr[i] - '0');
                        }
                        else
                        {
                            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_BC26_OPERATION_NOT_ALLOWED, NULL);
                            return ret;
                        }
                    }
                    if(mm > 59)
                    {
                        ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_BC26_OPERATION_NOT_ALLOWED, NULL);
                        return ret;
                    }

                    timePtr = timeTempPtr + 1;
                    if(strchr(timePtr, '+') != PNULL)
                    {
                        timeTempPtr = strchr(timePtr, '+');
                        zzFlag = 1;
                    }
                    else if(strchr(timePtr, '-') != PNULL)
                    {
                        timeTempPtr = strchr(timePtr, '-');
                        zzFlag = 0;
                    }
                    else
                    {
                        ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_BC26_OPERATION_NOT_ALLOWED, NULL);
                    }

                    len = timeTempPtr - timePtr;

                    for(i=0; i<len; i++)
                    {
                        if ((timePtr[i] >= '0') && (timePtr[i] <= '9'))
                        {
                            ss = (10 * ss) + (timePtr[i] - '0');
                        }
                        else
                        {
                            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_BC26_OPERATION_NOT_ALLOWED, NULL);
                            return ret;
                        }
                    }
                    if(ss > 59)
                    {
                        ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_BC26_OPERATION_NOT_ALLOWED, NULL);
                        return ret;
                    }

                    timePtr = timeTempPtr + 1;
                    len = strlen(utcTime) - (timePtr - utcTime);

                    for(i=0; i<len; i++)
                    {
                        if ((timePtr[i] >= '0') && (timePtr[i] <= '9'))
                        {
                            zz = (10 * zz) + (timePtr[i] - '0');
                        }
                        else
                        {
                            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_BC26_OPERATION_NOT_ALLOWED, NULL);
                            return ret;
                        }
                    }
                    if(zz > 96)
                    {
                        ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_BC26_OPERATION_NOT_ALLOWED, NULL);
                        return ret;
                    }
                    
                }
                Timer1 = ((yy<<16)&0xfff0000) | ((MM<<8)&0xff00) | ((dd)&0xff);
                Timer2 = ((hh<<24)&0xff000000) | ((mm<<16)&0xff0000) | ((ss<<8)&0xff00);
                if(zzFlag == 0)
                {
                    zz = 0 - zz;
                }
                ret = OsaTimerSync(0, SET_LOCAL_TIME, Timer1, Timer2, zz);
            }
            if(ret == CMS_RET_SUCC)
            {
                //OsaTimerSync has set the flag
                //if(mwGetTimeSyncFlag()==FALSE)
                //{
                //    mwSetTimeSyncFlag(TRUE);
                //}
                
                ret = atcReply(atHandle, AT_RC_OK, 0, atRspBuf);
            }
            else
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_BC26_OPERATION_NOT_ALLOWED, NULL);
            }
            break;
        }

        default:
        {
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_BC26_OPERATION_NOT_ALLOWED, NULL);
            break;
        }
    }

    return ret;
}

CmsRetId mmQVBATT(const AtCmdInputContext *pAtCmdReq)
{
   
    CmsRetId ret = CMS_FAIL;
    UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;
    CHAR atRspBuf[128] = {0};      
    INT32   type=-1;
    INT32   vol=0;
    INT32   onoff=-1;
    
    switch (operaType)
    {
        case AT_TEST_REQ:         /* AT+QVBATT=? */
        {
            ret = atcReply(atHandle, AT_RC_OK, 0, "+QVBATT: 0,(1900-2200),(0,1)\n+QVBATT: 2,(4600-4900),(0,1)");
            break;
        }

        case AT_READ_REQ:         /* AT+QVBATT? */
        {              
            /*read user_cfg file*/
            unsigned char rd[32]={0};
            rd[31]='\0';
            int len = 6;                    
            int i;
            enable_debug_set(false);
            ret = file_read(rd, len,2);          
            ret = file_read(&rd[6], len,8);           
            if(0 == ret)
           {
                if((rd[0]=='0')&&(rd[6]=='2'))
               {
                    sprintf(atRspBuf,"+QVBATT: %c,%c%c%c%c,%c\r\n+QVBATT: %c,%c%c%c%c,%c\r\n",
                        rd[0],rd[1],rd[2],rd[3],rd[4],rd[5],rd[6],rd[7],rd[8],rd[9],rd[10],rd[11]);
                    ret = atcReply(atHandle, AT_RC_OK, 0,atRspBuf); 
                   
                   
               }
                else
               {
                    char b1[]={"020000247000"};
                    file_write(b1, strlen(b1), 2);   
                    ret = atcReply(atHandle, AT_RC_OK, 0, "+QVBATT: 0,2000,0\n+QVBATT: 2,4700,0\r\n");
                    
                }
            }
            else if(1 == ret)
            {
                    char b1[]={"020000247000"};                  
                    ret=file_write(b1, strlen(b1), 2);   
                    if(0 != ret)
                    {
                        ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_BC26_OPERATION_NOT_ALLOWED, NULL);
                        
                     }
                    else
                   {
                        ret = atcReply(atHandle, AT_RC_OK, 0, "+QVBATT: 0,2000,0\r\n+QVBATT: 2,4700,0\r\n");                        
                    }
                    
             }
            else
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_BC26_OPERATION_NOT_ALLOWED, NULL);
                
             }   
            
            break;
        }

        case AT_SET_REQ:         /* AT+QVBATT= */
        {
            char b1[6]={0};

             if(atGetNumValue(pParamList, 0, &type,  ATC_QVBATT_0_DEF_MIN, ATC_QVBATT_0_DEF_MAX, ATC_QVBATT_0_DEF_DEFAULT)!=AT_PARA_ERR)
                {
                    if((type !=0)&&(type!=2))
                    {
                         ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_BC26_OPERATION_NOT_ALLOWED, NULL);
                         break;
                    }
                }
             else
             {
                         ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_BC26_OPERATION_NOT_ALLOWED, NULL);
                         break;
             }
            
             if(atGetNumValue(pParamList, 1, &vol,  ATC_QVBATT_1_DEF_MIN, ATC_QVBATT_1_DEF_MAX, ATC_QVBATT_1_DEF_DEFAULT)!=AT_PARA_ERR)
                {
                   if(type == 0)
                    {            
                        if((vol <1900)||(vol>2200))
                        {
                             ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_BC26_OPERATION_NOT_ALLOWED, NULL);
                             break;
                        }
                    }
                   else if(type == 2)
                   {
                        if((vol <4600)||(vol>4900))
                        {
                             ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_BC26_OPERATION_NOT_ALLOWED, NULL);
                             break;
                        }
                   }
                }
               
             if(atGetNumValue(pParamList, 2, &onoff,  ATC_QVBATT_0_DEF_MIN, ATC_QVBATT_0_DEF_MAX, ATC_QVBATT_0_DEF_DEFAULT)!=AT_PARA_ERR)
                {
                    if((onoff !=0)&&(onoff!=1))
                    {
                         ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_BC26_OPERATION_NOT_ALLOWED, NULL);
                         break;
                    }
                }
                
            b1[0]=type+'0';
            b1[1]=vol/1000+'0';
            b1[2]=vol%1000/100+'0';
            b1[3]=vol%1000%100/10+'0';
            b1[4]=vol%1000%100%10+'0';
            b1[5]=onoff+'0';
           
            if(type == 0)
            {
                ret = file_write(b1, 6, 2);
             }
            else
            {
                ret = file_write(b1, 6, 8);
             }
            
            if (ret != CMS_RET_SUCC)
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_BC26_OPERATION_NOT_ALLOWED, NULL);
            }
            else
           {
                ret = atcReply(atHandle, AT_RC_OK, 0, NULL);    
            }
            break;
        }
       
        default:
        {
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_BC26_OPERATION_NOT_ALLOWED, NULL);
            break;
        }
    }
    
    return ret;
}

CmsRetId pdevQPOWD(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_RET_SUCC;
    UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;
    INT32 paramNumb = pAtCmdReq->paramRealNum;
    UINT8 paraStr[16] = {0};

    UINT16  paraLen = 0;
    INT32   paraValue = 0;
    UINT8   paraIdx = 0;
    UINT32 RstDelayValid = 0;

    extern void atCmdUartResetChip(UINT32 delay_ms);

    switch (operaType)
    {
        case AT_TEST_REQ:           /* AT+QPOWD*/
        {
            ret = atcReply(atHandle, AT_RC_OK, 0, "+QPOWD: 2");
            break;
        }
       case AT_SET_REQ:          
           
        if(atGetNumValue(pParamList, paraIdx, &paraValue,
                         2, 2, NULL) == AT_PARA_OK)
        {         
            ret = atcReply(atHandle, AT_RC_OK, 0, NULL);
            atCmdUartResetChip(0);        
        }
        else
       {
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_BC26_INVALID_INPUT_VALUE, NULL);
        }
        break;            
            

        default:
        {
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_BC26_OPERATION_NOT_ALLOWED, NULL);
            break;
        }
    }
    return ret;
}


CmsRetId pdevQRST(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_RET_SUCC;
    UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;
    INT32 paramNumb = pAtCmdReq->paramRealNum;
    UINT8 paraStr[16] = {0};

    UINT16  paraLen = 0;
    INT32   paraValue = 0;
    UINT8   paraIdx = 0;
    UINT32 RstDelayValid = 0;

    extern void atCmdUartResetChip(UINT32 delay_ms);

    switch (operaType)
    {
        case AT_TEST_REQ:           /* AT+QRST=?*/
        {
            ret = atcReply(atHandle, AT_RC_OK, 0, "+QRST: (1)");
            break;
        }
       case AT_SET_REQ:          
           
        if(atGetNumValue(pParamList, paraIdx, &paraValue,
                         1, 1, NULL) == AT_PARA_OK)
        {    
            ret = atcReply(atHandle, AT_RC_OK, 0, NULL);
            atCmdUartResetChip(0);        
        }
        else
       {
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_BC26_INVALID_INPUT_VALUE, NULL);
        }
        break;            
            

        default:
        {
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_BC26_OPERATION_NOT_ALLOWED, NULL);
            break;
        }
    }
    return ret;
}

CmsRetId  devQCFG(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32  atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32  operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;
    INT32   paramNumb = pAtCmdReq->paramRealNum;
    BOOL    cmdValid = TRUE;
    UINT8   paraStr[ATC_QCFG_0_MAX_PARM_STR_LEN] = {0};  //max STR parameter length is 32;
    UINT16  paraLen = 0;
    INT32   paraValue = -1;
    CmiDevSetExtCfgReq setExtCfgReq;
    UINT8   paraIdx = 0;
    INT32  result=0;

    memset(&setExtCfgReq, 0x00, sizeof(CmiDevSetExtCfgReq));
    setExtCfgReq.bRefAT = FALSE;

  

    switch (operaType)
    {        

        case AT_SET_REQ :
        {
#if 1        
            /*
             * AT+QCFG="(\"epco\",(0-1),\"autopdn\",(0-1),\"initlocktime\",(1-30),\"disevent\",(0-1),\"atlocktime\",(0-10)");
             */
            if ((paramNumb > 0) && (paramNumb <= QCFG_MAX_SET_PARAMS_NUM) && (paramNumb & 0x01) == 0)
            {
                for (paraIdx = 0; paraIdx < paramNumb; paraIdx++)
                {
                    memset(paraStr, 0x00, ATC_QCFG_0_MAX_PARM_STR_LEN);

                    if (atGetStrValue(pParamList, paraIdx, paraStr,
                                       ATC_QCFG_0_MAX_PARM_STR_LEN, &paraLen, ATC_QCFG_0_MAX_PARM_STR_DEFAULT) == AT_PARA_ERR)
                    {
                        ECOMM_TRACE(UNILOG_ATCMD_EXEC, devQCFG_1, P_WARNING, 0, "AT+QCFG, invalid input string parameter");
                        cmdValid = FALSE;
                        break;
                    }

                    // next parameters
                    paraIdx++;                   
                    if (strcasecmp((const CHAR*)paraStr, "initlocktime") == 0)
                    {
                        if (atGetNumValue(pParamList, paraIdx, &paraValue,
                                          ATC_QCFG_1_T3324_VAL_MIN, ATC_QCFG_1_T3324_VAL_MAX, ATC_QCFG_1_T3324_VAL_DEFAULT) == AT_PARA_OK)
                        {
                            setExtCfgReq.t3324MaxValuePresent = TRUE;
                            setExtCfgReq.t3324MaxValueS = (UINT32)paraValue;
                        }
                        else
                        {
                            ECOMM_TRACE(UNILOG_ATCMD_EXEC, devQCFG_t3324MaxValue, P_WARNING, 0, "AT+QCFG, invalid input 'T3324MaxValueS' value");
                            cmdValid = FALSE;
                            break;
                        }
                    }                    
                    else if (strcasecmp((const CHAR*)paraStr, "epco") == 0)
                    {
                        if (atGetNumValue(pParamList, paraIdx, &paraValue,
                                          ATC_QCFG_1_EPCO_VAL_MIN, ATC_QCFG_1_EPCO_VAL_MAX, ATC_QCFG_1_EPCO_VAL_DEFAULT) == AT_PARA_OK)
                        {
                            setExtCfgReq.epcoPresent    = TRUE;
                            setExtCfgReq.enableEpco     = (BOOL)paraValue;
                        }
                        else
                        {
                            ECOMM_TRACE(UNILOG_ATCMD_EXEC, devQCFG_16, P_WARNING, 0, "AT+QCFG, invalid input 'Epco' value");
                            cmdValid = FALSE;
                            break;
                        }
                    }                
                    else if (strlen((const CHAR*)paraStr) > 0)   // other string
                    {
                        ECOMM_TRACE(UNILOG_ATCMD_EXEC, devQCFG_18, P_WARNING, 0, "AT+QCFG, invalid input parameters");
                        cmdValid = FALSE;
                        break;
                    }
                }
            }
            else
            {
                ECOMM_TRACE(UNILOG_ATCMD_EXEC, devQCFG_19, P_WARNING, 1, "AT+QCFG, invalid parameters number: %d", paramNumb);
                cmdValid = FALSE;
            }

            if (cmdValid)
            {
                ret = devSetExtCfg(atHandle, &setExtCfgReq);
            }

            if (ret != CMS_RET_SUCC)
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
            }

            
#endif            
            break;
        }

        case AT_TEST_REQ:
        {
            /*
             * AT+QCFG=? test command
             * +QCFG: ("AutoApn","TauForSms","")
             *\"GcfTest\",%d,\"AutoApn\",%d,\"SimTest\",%d,\"Rohc\",%d,\"Ipv6RsForTestSim\",%d,\"SupportSms\",%d,\"TauForSms\",%d,\"PlmnSearchPowerLevel\",%d,\"Epco\",%d,\"MultiCarrier\",%d,\"MultiTone\",%d,\"SupportUpRai\",%d,\"DataInactTimer\",%d,\"RelaxMonitorDeltaP\",%d,\"DisableNCellMeas\",%d",\"NbCategory\",%d",\"RelVersion\",%d"
            */
            ret = atcReply(atHandle, AT_RC_OK, 0,
                             (CHAR*)"(\"epco\",(0-1),\"initlocktime\",(1-1677725))");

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

UINT8 ReqParaIdx = 0;	//MG 20221008 add by LGF : for response for AT+QCFG="xxx"
INT32 statisr=0;
INT32 dsevent=0;
CmsRetId  BC260Y_devQCFG(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32  atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32  operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;
    INT32   paramNumb = pAtCmdReq->paramRealNum;
    BOOL    cmdValid = FALSE;
	BOOL    GetValid = FALSE;
    UINT8   paraStr[ATC_QCFG_0_MAX_PARM_STR_LEN] = {0};  //max STR parameter length is 32;
    UINT8   outStr[ATC_QCFG_0_MAX_PARM_STR_LEN] = {0};
    UINT16  paraLen = 0;
    INT32   paraValue = -1;
    CmiDevSetExtCfgReq setExtCfgReq;
    UINT8   paraIdx = 0;
    INT32   periodS=0;
    INT32  result=0;
    INT32 waitBeforeSlp = 0;

    memset(&setExtCfgReq, 0x00, sizeof(CmiDevSetExtCfgReq));

    setExtCfgReq.bRefAT = FALSE;

    INT32 baudrate=0;
    INT32 slptime=0;
    
    INT32 wakeRXD=0;
    
    plat_config_fs_t* fsPlatConfigPtr = NULL;
    if(mwGetAtChanConfigItemValue(pAtCmdReq->chanId, MID_WARE_AT_CHAN_ECPURC_HIB_RPT_CFG) == 1)
    {
       dsevent = 1;
    }
    else
    {
       dsevent = 0;
    }

    baudrate = BSP_GetPlatConfigItemValue(PLAT_CONFIG_ITEM_LOG_BAUDRATE);

    wakeRXD = mwGetWakeUpEnableFlag();

    fsPlatConfigPtr = BSP_GetFsPlatConfig();

    slptime = pmuGetWaitSlpCfg(fsPlatConfigPtr->slpWaitTime)/1000;    
    
    switch (operaType)
    { 
        case AT_SET_REQ :
        {       
            /*
             * AT+QCFG="(\"epco\",(0-1),\"autopdn\",(0-1),\"initlocktime\",(1-30),\"disevent\",(0-1),\"atlocktime\",(0-10)");
             */
            ReqParaIdx = 0;
            if ((paramNumb > 0) && (paramNumb <= QCFG_MAX_SET_PARAMS_NUM))
            {
                for (paraIdx = 0; paraIdx < paramNumb; paraIdx++)
                {
                    memset(paraStr, 0x00, ATC_QCFG_0_MAX_PARM_STR_LEN);

                    if (atGetStrValue(pParamList, paraIdx, paraStr,
                                       ATC_QCFG_0_MAX_PARM_STR_LEN, &paraLen, ATC_QCFG_0_MAX_PARM_STR_DEFAULT) == AT_PARA_ERR)
                    {
                        ECOMM_TRACE(UNILOG_ATCMD_EXEC, devQCFG_1, P_WARNING, 0, "AT+QCFG, invalid input string parameter");
                        cmdValid = FALSE;
                        break;
                    }

                    // next parameters
                    paraIdx++;   
                                       
                    if (strcasecmp((const CHAR*)paraStr, "initlocktime") == 0)
                    {

                        result =atGetNumValue(pParamList, paraIdx, &paraValue,  ATC_QCFG_1_T3324_VAL_MIN, ATC_QCFG_1_T3324_VAL_MAX, ATC_QCFG_1_T3324_VAL_DEFAULT);                                       
                        if (result == AT_PARA_OK)
                        {
                        	cmdValid = TRUE;
                            setExtCfgReq.t3324MaxValuePresent = TRUE;
                            setExtCfgReq.t3324MaxValueS = (UINT32)paraValue;
                        }
                        else if(result == AT_PARA_DEFAULT)
                        {
                        	GetValid = TRUE;
                            ReqParaIdx = BC260Y_QCFG_CFG_INITLOCKTIME;	
                        }                   
                        //break;
                    }                    
                    else if (strcasecmp((const CHAR*)paraStr, "epco") == 0)
                    {
                        result = atGetNumValue(pParamList, paraIdx, &paraValue,
                                          ATC_QCFG_1_EPCO_VAL_MIN, ATC_QCFG_1_EPCO_VAL_MAX, ATC_QCFG_1_EPCO_VAL_DEFAULT);
                        
                        if (result == AT_PARA_OK)
                        {		
                        	cmdValid = TRUE;
                            setExtCfgReq.epcoPresent    = TRUE;
                            setExtCfgReq.enableEpco     = (BOOL)paraValue;   
                        }
                        else if(result == AT_PARA_DEFAULT)
                        {		
                        	GetValid = TRUE;
							ReqParaIdx = BC260Y_QCFG_CFG_EPCO;
                        }
                    	//break;   
                    } 
                    else if (strcasecmp((const CHAR*)paraStr, "wakeupRXD") == 0)
                    {

                        result = atGetNumValue(pParamList, paraIdx, &paraValue,
									  ATC_QCFG_1_wakeupRXD_VAL_MIN, ATC_QCFG_1_wakeupRXD_VAL_MAX, ATC_QCFG_1_wakeupRXD_VAL_DEFAULT);
                    
						if ( result == AT_PARA_OK)
						{
							if(paraValue==1)
							{
								NVIC_EnableIRQ(PadWakeup0_IRQn);
    							
							}
							else if(paraValue==0)
							{
								NVIC_DisableIRQ(PadWakeup0_IRQn);
							}
							mwSetAndSaveAtChanConfigItemValue(pAtCmdReq->chanId,MID_WARE_AT_CHAN_WAKEUP_RXD_CFG,paraValue);
							ret = atcReply(atHandle, AT_RC_OK, 0, NULL);
						}
                        else if(result == AT_PARA_DEFAULT)
                        {
                            sprintf(outStr,"+QCFG: \"wakeupRXD\",%d",wakeRXD);
                            ret = atcReply(atHandle, AT_RC_OK, 0, (CHAR *)outStr); ;
                        }   
						//break;
					}					
                    if (strcasecmp((const CHAR*)paraStr, "autoapn") == 0)
                    {
                        result = atGetNumValue(pParamList, paraIdx, &paraValue,
                                          ATC_QCFG_1_AUTOAPN_VAL_MIN, ATC_QCFG_1_AUTOAPN_VAL_MAX, ATC_QCFG_1_AUTOAPN_VAL_DEFAULT);
                        if (result == AT_PARA_OK)
                        {	
                        	cmdValid = TRUE;
                            setExtCfgReq.autoApnPresent = TRUE;
                            setExtCfgReq.bAutoApn = (BOOL)paraValue;
                        }
                         else if(result == AT_PARA_DEFAULT)
                        {		
                       		GetValid = TRUE;
							ReqParaIdx = BC260Y_QCFG_CFG_AUTOAPN;                  
                        }
                        //break;
                    }
                    else if (strcasecmp((const CHAR*)paraStr, "rohc") == 0)
                    {
                        result = atGetNumValue(pParamList, paraIdx, &paraValue,
                                          ATC_QCFG_1_ROHC_VAL_MIN, ATC_QCFG_1_ROHC_VAL_MAX, ATC_QCFG_1_ROHC_VAL_DEFAULT);
                        if ( result == AT_PARA_OK)
                        {	
                        	cmdValid = TRUE;
                            setExtCfgReq.rohcPresent    = TRUE;
                            setExtCfgReq.bRohc          = (BOOL)paraValue;
                        }
                        else if(result == AT_PARA_DEFAULT)
                        {	
                        	GetValid = TRUE;
							ReqParaIdx = BC260Y_QCFG_CFG_ROHC;                         
                        }
						//break;
                    }
                    else if(strcasecmp((const CHAR*)paraStr, "DataInactTimer") == 0)
                    {
                        result = atGetNumValue(pParamList, paraIdx, &paraValue,
                                          ATC_QCFG_1_DIT_VAL_MIN, ATC_QCFG_1_DIT_VAL_MAX, ATC_QCFG_1_DIT_VAL_DEFAULT);
                        if (result  == AT_PARA_OK)
                        {	
                        	cmdValid = TRUE;
                            setExtCfgReq.dataInactTimerPresent  = TRUE;
                            setExtCfgReq.dataInactTimerS        = (UINT8)paraValue;
                        }
                        else if(result == AT_PARA_DEFAULT)
                        {	
                        	GetValid = TRUE;
							ReqParaIdx = BC260Y_QCFG_CFG_DATAINACTIMER;	                       
                        }
                        //break;
                    }
                     else if(strcasecmp((const CHAR*)paraStr, "OOSScheme") == 0)
                    {
                        result = atGetNumValue(pParamList, paraIdx, &paraValue,
                                          ATC_QCFG_1_POWERLEVEL_VAL_MIN, ATC_QCFG_1_POWERLEVEL_VAL_MAX, ATC_QCFG_1_POWERLEVEL_VAL_DEFAULT);
                        if (result == AT_PARA_OK)
                        {	
                        	cmdValid = TRUE;
                            setExtCfgReq.powerLevelPresent      = TRUE;
                            setExtCfgReq.plmnSearchPowerLevel   = (UINT8)paraValue;
                        }
                        else if(result == AT_PARA_DEFAULT)
                        {	
                        	GetValid = TRUE;
							ReqParaIdx = BC260Y_QCFG_CFG_OOSSCHEME;                   
                        }
						//break; 
                    }
                    else if(strcasecmp((const CHAR*)paraStr, "relVersion") == 0)
                    {
                        result = atGetNumValue(pParamList, paraIdx, &paraValue,
                                          ATC_QCFG_1_REL_VERSION_VAL_MIN, ATC_QCFG_1_REL_VERSION_VAL_MAX, ATC_QCFG_1_REL_VERSION_VAL_DEFAULT);
                        if (result  == AT_PARA_OK)
                        {
                        	cmdValid = TRUE;
                            setExtCfgReq.relVersionPresent  = TRUE;
                            setExtCfgReq.relVersion         = (UINT8)paraValue;
                        }
                        else if(result == AT_PARA_DEFAULT)
                        {
                        	GetValid = TRUE;
                            ReqParaIdx = BC260Y_QCFG_CFG_RELVERSION;                          
                        }
                        //break;
                    }
					else if(strcasecmp((const CHAR*)paraStr, "MacRAI") == 0)
                    {
                        result = atGetNumValue(pParamList, paraIdx, &paraValue,0, 1, 0);
                        if (result  == AT_PARA_OK)
                        {
                        	cmdValid = TRUE;
                            setExtCfgReq.upRaiPresent  = TRUE;
                            setExtCfgReq.supportUpRai         = (UINT8)paraValue;
                        }
                        else if(result == AT_PARA_DEFAULT)
                        {
                        	GetValid = TRUE;
                            ReqParaIdx = BC260Y_QCFG_CFG_MACRAI;                            
                        }
                        //break; 
                    }
					else if(strcasecmp((const CHAR*)paraStr, "NBcategory") == 0)
                    {
                        result = atGetNumValue(pParamList, paraIdx, &paraValue,1, 2, 1);
                        if (result  == AT_PARA_OK)
                        {
                        	cmdValid = TRUE;
                            setExtCfgReq.nbCategoryPresent  = TRUE;
                            setExtCfgReq.nbCategory         = (UINT8)paraValue;
                        }
                        else if(result == AT_PARA_DEFAULT)
                        {
                        	GetValid = TRUE;
                            ReqParaIdx = BC260Y_QCFG_CFG_NBCATEGORY;                         
                        }
                        //break;
                        
                    }
                    else if(strcasecmp((const CHAR*)paraStr, "dsevent") == 0)   
                    {
                         result = atGetNumValue(pParamList, paraIdx, &paraValue,
                                          ATC_QCFG_1_DS_VAL_MIN, ATC_QCFG_1_DS_VAL_MAX, ATC_QCFG_1_DS_VAL_DEFAULT);
                         if ( result == AT_PARA_OK)                    
                         {
                            mwSetAndSaveAtChanConfigItemValue(pAtCmdReq->chanId, MID_WARE_AT_CHAN_ECPURC_HIB_RPT_CFG, paraValue);
                            ret = CMS_RET_SUCC;
                            if (paraValue == ATC_NPSMR_DISABLE)
                            {
                                slpManAPPSetAONFlag1(FALSE);
                            }
                            else
                            {                          
                                slpManAPPSetAONFlag1(TRUE);
                            }
                            ret = atcReply(atHandle, AT_RC_OK, 0, NULL);
                        }
	                    else if(result == AT_PARA_DEFAULT)
	                    {
	                         sprintf(outStr,"+QCFG: \"dsevent\",%d",dsevent);
	                         ret = atcReply(atHandle, AT_RC_OK, 0, (CHAR *)outStr);
	                    }
                      	//break;   
                   }
                    else if(strcasecmp((const CHAR*)paraStr, "statisr") == 0)   
                    {
                        result = atGetNumValue(pParamList, paraIdx, &periodS,
                              ATC_QCFG_1_STA_VAL_MIN, ATC_QCFG_1_STA_VAL_MAX, ATC_QCFG_1_STA_VAL_DEFAULT);
                        if (result == AT_PARA_OK)
                        {
                            if((periodS>=1)&&(periodS<=4))
                            {
                               ret = atcReply(atHandle, AT_RC_ERROR, CME_INCORRECT_PARAM, NULL);
                               break;
                            }
							if(periodS != 0)
							{
                            	ret = devSetESTATIS(atHandle, 0);
								osDelay(200);
							}
                            ret = devSetESTATIS(atHandle, periodS);
                            if(ret == CMS_RET_SUCC)
                            {
                                statisr = periodS;
                                ret = atcReply(atHandle, AT_RC_OK, 0, NULL);
                            }                            
                       }
                       else if(result == AT_PARA_DEFAULT)
                       {
                            sprintf(outStr,"+QCFG: \"statisr\",%d",statisr);
                            ret = atcReply(atHandle, AT_RC_OK, 0, (CHAR *)outStr);
                       }
                       //break;
                    }        
                    else if(strncasecmp((const CHAR*)paraStr, "logbaudrate", strlen("logbaudrate")) == 0)
                    {
                        result = atGetNumValue(pParamList, paraIdx, &paraValue,
                                          ATC_QCFG_LOG_BAUDRATE_VAL_MIN, ATC_QCFG_LOG_BAUDRATE_VAL_MAX, ATC_QCFG_LOG_BAUDRATE_VAL_DEFAULT);
                        if( result == AT_PARA_OK)
                        {
                           
                            BSP_SetPlatConfigItemValue(PLAT_CONFIG_ITEM_LOG_BAUDRATE, paraValue);                            
                            BSP_SavePlatConfigToFs();                          
                            BSP_SavePlatConfigToRawFlash();                         

                            ret = atcReply(atHandle, AT_RC_OK, 0, NULL);
                        }
                       else if(result == AT_PARA_DEFAULT)
                       {
                            sprintf(outStr,"+QCFG: \"logbaudrate\",%d",baudrate);
                            ret = atcReply(atHandle, AT_RC_OK, 0, (CHAR *)outStr);
                       }
                       //break;
                    }         
                    else if (strcasecmp((const CHAR*)paraStr, "slplocktimes") == 0)
                    {
                         result = atGetNumValue(pParamList, paraIdx, &paraValue,
                               ATC_QCFG_1_slplocktimes_VAL_MIN, ATC_QCFG_1_slplocktimes_VAL_MAX, ATC_QCFG_1_slplocktimes_VAL_DEFAULT);                         
                          if (result == AT_PARA_OK)
                          {
                               waitBeforeSlp = pmuBuildWaitSlpCfg(paraValue*1000);
                               BSP_SetPlatConfigItemValue(PLAT_CONFIG_ITEM_WAIT_SLEEP, waitBeforeSlp);
                               BSP_SavePlatConfigToFs();
                               ret = atcReply(atHandle, AT_RC_OK, 0, NULL);

                          }
                          else if(result == AT_PARA_DEFAULT)
                         {
                            sprintf(outStr,"+QCFG: \"slplocktimes\",%d",slptime);
                            ret = atcReply(atHandle, AT_RC_OK, 0, (CHAR *)outStr);
                         }
                         //break;
                    }    
					else if (strcasecmp((const CHAR*)paraStr, "faultAction") == 0)
                    {
                         result = atGetNumValue(pParamList, paraIdx, &paraValue,
                               0, 4, 4);                         
                          if (result == AT_PARA_OK)
                          {
                          	BSP_SetPlatConfigItemValue(PLAT_CONFIG_ITEM_FAULT_ACTION, paraValue);
							//kt add
							BSP_SavePlatConfigToFs();                          
                            BSP_SavePlatConfigToRawFlash();
							ret = atcReply(atHandle, AT_RC_OK, 0, NULL);

                          }
                          else if(result == AT_PARA_DEFAULT)
                          {
                            sprintf(outStr,"+QCFG: \"faultAction\",%d",BSP_GetPlatConfigItemValue(PLAT_CONFIG_ITEM_FAULT_ACTION));
                            ret = atcReply(atHandle, AT_RC_OK, 0, (CHAR *)outStr);
                          }
                          //break;
                    }   
                    /*else if (strlen((const CHAR*)paraStr) > 0)   // other string
                    {
                        ECOMM_TRACE(UNILOG_ATCMD_EXEC, devQCFG_11, P_WARNING, 0, "AT+QCFG, invalid input parameters");
                        break;
                    }*/
                    
                }
                 
            }
            else
            {
                ECOMM_TRACE(UNILOG_ATCMD_EXEC, devQCFG_12, P_WARNING, 1, "AT+QCFG, invalid parameters number: %d", paramNumb);
				break;
            }
			
			if (cmdValid)
            {
                ret = devSetExtCfg(atHandle, &setExtCfgReq);
				break;
            }
			
           	if(ReqParaIdx != 0 && GetValid == TRUE)
			{
				ret = devGetExtCfg(atHandle);	
				break;
			}
			
            if (ret != CMS_RET_SUCC)
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
            }           
           
            break;
        }

        case AT_TEST_REQ:
        {
            /*
             * AT+QCFG=? test command
             * +QCFG: ("AutoApn","TauForSms","")
             *\"GcfTest\",%d,\"AutoApn\",%d,\"SimTest\",%d,\"Rohc\",%d,\"Ipv6RsForTestSim\",%d,\"SupportSms\",%d,\"TauForSms\",%d,\"PlmnSearchPowerLevel\",%d,\"Epco\",%d,\"MultiCarrier\",%d,\"MultiTone\",%d,\"SupportUpRai\",%d,\"DataInactTimer\",%d,\"RelaxMonitorDeltaP\",%d,\"DisableNCellMeas\",%d",\"NbCategory\",%d",\"RelVersion\",%d"
            */
            #ifdef FEATURE_BC260Y_AT_ENABLE
            ret = atcReply(atHandle, AT_RC_OK, 0,   \
                             (CHAR*)    \
           // "\r\n+QCFG: \"epco\",(0,1)\r\n+QCFG: \"autoapn\",(0,1)\r\n+QCFG: \"rohc\",(0,1)\r\n+QCFG: \"DataInactTimer\",(0,40-254)\r\n+QCFG: \"OOSScheme\",(0-3)\r\n+QCFG: \"logbaudrate\",(921600-6000000)\r\n+QCFG: \"slplocktimes\",(0-30)\r\n+QCFG: \"dsevent\",(0,1)\r\n+QCFG: \"statisr\",(0,5-600)\r\n+QCFG: \"MacRAI\",(0,1)\r\n+QCFG: \"relversion\",(13,14)\r\n+QCFG: \"NBcategory\",(1,2)\r\n+QCFG: \"wakeupRXD\",(0,1)\r\n+QCFG: \"faultaction\",(0-4)\r\n");
            "\r\n+QCFG: \"epco\",(0,1)\r\n+QCFG: \"autoapn\",(0,1)\r\n+QCFG: \"rohc\",(0,1)\r\n+QCFG: \"DataInactTimer\",(0,40-254)\r\n+QCFG: \"OOSScheme\",(0-3)\r\n+QCFG: \"logbaudrate\",(921600-6000000)\r\n+QCFG: \"slplocktimes\",(0-30)\r\n+QCFG: \"dsevent\",(0,1)\r\n+QCFG: \"statisr\",(0,5-600)\r\n+QCFG: \"wakeupRXD\",(0,1)\r\n");
            #else
            
            ret = atcReply(atHandle, AT_RC_OK, 0,
                             (CHAR*)"(\"epco\",(0-1),\"initlocktime\",(1-1677725),\"wakeupRXD\",(0-1))");
            #endif
            break;
        }

       case AT_READ_REQ:            /* AT+QCFG?  */
        {
            ret = devGetExtCfg(atHandle);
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


CmsRetId nmQCGDEFCONT(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;	
    INT32   pdnType = 0, eitf = 0, ipv4alloc = 0, nslpi = 0, ipv4mtu = 0, noipmtu = 0, authPro = 1;
    UINT8   apnStr[CMI_PS_MAX_APN_LEN+1] = {0};
    UINT8   authUserName[CMI_PS_MAX_AUTH_STR_LEN+1] ={0};
    UINT8   authPassword[CMI_PS_MAX_AUTH_STR_LEN+1] ={0};
	UINT8	type[10]={0};
    UINT16  length = 0;
    AttachedBearCtxPreSetParam attBrParam;	
    memset(&attBrParam, 0, sizeof(AttachedBearCtxPreSetParam));
    MtErrorResultCode cmeErr = CME_SUCC;	
	switch (operaType)
    {
        case AT_TEST_REQ:    /* AT+QCGDEFCONT=? */
        {
            //ret = atcReply(atHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *) "+QCGDEFCONT:(\"IPv4\",\"IPv6\")");
            

            ret = atcReply(atHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+QCGDEFCONT: (\"IP\",\"IPV6\",\"IPV4V6\",\"Non-IP\")");

            break;
        }
		
        case AT_READ_REQ:    /* AT+QCGDEFCONT? */
        {
            ret = psGetATTBEAR(atHandle);
            break;
        }
		case AT_SET_REQ:
		{
            if (atGetStrValue(pParamList, 0, type,
                   10, &length, NULL) == AT_PARA_ERR)
            {
            	ret = atcReply(atHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_PARAM_ERROR), NULL);				
                break;
            }
				   
			if(0 == strcasecmp((const CHAR*)type,"IP"))
			{
				pdnType = 1;
			}
			else if(0 == strcasecmp((const CHAR*)type,"IPV6"))
			{
				pdnType = 2;
			}
			else if(0 == strcasecmp((const CHAR*)type,"IPV4V6"))
			{
				pdnType = 3;
			}
			else if(0 == strcasecmp((const CHAR*)type,"Non-IP"))
			{
				pdnType = 5;
			}
			else
			{
                ret = atcReply(atHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_PARAM_ERROR), NULL);				
                break;
			}
			
			attBrParam.pdnType = (UINT8)pdnType;

            /*<apn>*/
            if (cmeErr == CME_SUCC)
            {
                if (pParamList[1].bDefault)
                {
                    attBrParam.apnLength = 0;
                }
                else if (atGetStrValue(pParamList, 1, apnStr,
                                        100, &length, NULL) == AT_PARA_OK)
                {
                    attBrParam.apnLength = (length < 100 ? length : 100);
                    strncpy((CHAR *)(attBrParam.apnStr), (CHAR *)apnStr, attBrParam.apnLength);
                }
                else
                {
                    cmeErr = CME_INCORRECT_PARAM;
                }
            }		
			if(pAtCmdReq->paramRealNum > 2)
			{
				attBrParam.authProPresent = TRUE;
                attBrParam.authProtocol = (BOOL)authPro;
	            if (atGetStrValue(pParamList, 2, authUserName,
	                                    20 + 1 , &length, NULL) == AT_PARA_OK)
	            {
	                attBrParam.authUserNameLength = (length < 20 ? length : 20);
	                strncpy((CHAR *)(attBrParam.authUserName), (CHAR *)authUserName, attBrParam.authUserNameLength);
					user_printf(attBrParam.authUserName);
	            }
	            else
	            {
	                cmeErr = CME_INCORRECT_PARAM;
	            }

	            /*auth password*/
	            if (atGetStrValue(pParamList, 3, authPassword,
	                                    20 + 1, &length, NULL) == AT_PARA_OK)
	            {
	                attBrParam.authPasswordLength = (length < 20 ? length : 20);
	                strncpy((CHAR *)(attBrParam.authPassword), (CHAR *)authPassword, attBrParam.authPasswordLength);
					user_printf(attBrParam.authPassword);
	            }
	            else
	            {
	                cmeErr = CME_INCORRECT_PARAM;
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
		default:
        {
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
	}
	
    return ret;
}
CmsRetId nmQBANDSL(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    INT32 pdpState;
    INT32 cid;
    UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;	
	switch (operaType)
    {
        case AT_TEST_REQ:    /* AT+QBANDSL=? */
        {
            ret = atcReply(atHandle, AT_RC_OK, 0, NULL);
            break;
        }
	}

	
    return ret;	
}
	
CmsRetId nmQLOCKF(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    INT32 pdpState;
    INT32 cid;
    INT32   mode = 0, cellId = 0;
    INT32   freqList[CMI_DEV_SUPPORT_MAX_FREQ_NUM] = {0};
    UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;		
    INT32   paramNumb = pAtCmdReq->paramRealNum;
    UINT8   tmpIdx = 0;
	
    CHAR    rspBuf[ATEC_IND_RESP_256_STR_LEN] = {0};
	switch (operaType)
    {
    	case AT_READ_REQ:
    	{
			ret = devGetCiotFreqReq(atHandle);
    		break;
    	}
        case AT_TEST_REQ:    /* AT+QLOCKF=? */
        {
#ifdef FEATURE_BC260Y_AT_ENABLE                    
            ret = atcReply(atHandle, AT_RC_OK, 0, (CHAR *)"+QLOCKF: (0-2)");
#else
            ret = atcReply(atHandle, AT_RC_OK, 0, NULL);
#endif
            break;
        }
		case AT_SET_REQ:		 /* AT+QLOCKF= */
		{
#ifdef FEATURE_BC260Y_AT_ENABLE 
        if (atGetNumValue(pParamList, 0, &mode,
	        	ATC_QLOCKF_0_NW_MODE_VAL_MIN, ATC_QLOCKF_0_NW_MODE_VAL_MAX, ATC_QLOCKF_0_NW_MODE_VAL_DEFAULT) == AT_PARA_OK)
	    	{
	    		
	    		if(mode == CMI_DEV_UNLOCK_FREQ_INFO && paramNumb == 1)
	    		{
					ret = devSetCiotFreqReq(atHandle, mode, PNULL, 0, -1, FALSE);
	    		}
				else if(mode == CMI_DEV_SET_PREFER_FREQ && paramNumb > 1)
				{				    
                     for (tmpIdx = 1; tmpIdx < paramNumb && tmpIdx < CMI_DEV_SUPPORT_MAX_FREQ_NUM+1; tmpIdx++)
                    {
                        if (atGetNumValue(pParamList, tmpIdx, &freqList[tmpIdx-1],
                                          ATC_QLOCKF_1_EARFCN_VAL_MIN, ATC_QLOCKF_1_EARFCN_VAL_MAX, ATC_QLOCKF_1_EARFCN_VAL_DEFAULT) != AT_PARA_OK)
                        {
                            break;
                        }
                    }
                    mode = 1;
                    if (tmpIdx > 1)
                    {
                        ret = devSetCiotFreqReq(atHandle, mode, freqList, tmpIdx-1, -1, FALSE);
                    }
					
				}
                else if (CMI_DEV_LOCK_CELL == mode && (paramNumb == 2 || paramNumb == 3))
                {
                    user_printf("mode=%d 3557\n",mode);  
                    mode = 2;
                    if (atGetNumValue(pParamList, 1, &freqList[0],
                                      ATC_QLOCKF_1_EARFCN_VAL_MIN, ATC_QLOCKF_1_EARFCN_VAL_MAX, ATC_QLOCKF_1_EARFCN_VAL_DEFAULT) == AT_PARA_OK)
                    {
                        if (pParamList[2].bDefault)
                        {
                            ret = devSetCiotFreqReq(atHandle, mode, freqList, 1, -1, FALSE);
                        }
                        else if(atGetNumValue(pParamList, 2, &cellId,
                                              ATC_QLOCKF_2_PHYCELL_VAL_MIN, ATC_QLOCKF_2_PHYCELL_VAL_MAX, ATC_QLOCKF_2_PHYCELL_VAL_DEFAULT) == AT_PARA_OK)
                        {
                            ret = devSetCiotFreqReq(atHandle, mode, freqList, 1, cellId, FALSE);
                        }
                    }
                }
	        }
#else
	        if (atGetNumValue(pParamList, 0, &mode,
	        	ATC_QLOCKF_0_NW_MODE_VAL_MIN, ATC_QLOCKF_0_NW_MODE_VAL_MAX, ATC_QLOCKF_0_NW_MODE_VAL_DEFAULT) == AT_PARA_OK)
	    	{
	    		
	    		if(mode == CMI_DEV_UNLOCK_FREQ_INFO && paramNumb == 1)
	    		{
					ret = devSetCiotFreqReq(atHandle, mode, PNULL, 0, -1, FALSE);
	    		}
				else if(mode == CMI_DEV_SET_PREFER_FREQ && paramNumb > 1)
				{				    
                    if (atGetNumValue(pParamList, 1, &freqList[0],
                                      ATC_QLOCKF_1_EARFCN_VAL_MIN, ATC_QLOCKF_1_EARFCN_VAL_MAX, ATC_QLOCKF_1_EARFCN_VAL_DEFAULT) == AT_PARA_OK)
                    {

                        if(atGetNumValue(pParamList, 3, &cellId,
                                              ATC_QLOCKF_2_PHYCELL_VAL_MIN, ATC_QLOCKF_2_PHYCELL_VAL_MAX, ATC_QLOCKF_2_PHYCELL_VAL_DEFAULT) != AT_PARA_OK)
                        {
                        	cellId = -1;
                        }
                        mode = 2;
										  
						ret = devSetCiotFreqReq(atHandle, mode, freqList, 1, cellId, FALSE);

					    //sprintf((char*)rspBuf, "mode :%d, EARFCN:%d   cellid:%d", mode,freqList[0],cellId); 
            			//ret = atcReply(atHandle, AT_RC_OK, ATC_SUCC_CODE, rspBuf);
                    }					
				}                   
	        }
#endif				
			break;
		}
        case AT_EXEC_REQ:           /* AT+QLOCKF */
        default:
        {
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
            break;
        }

		
	}
	
    return ret;	
}

CmsRetId nmQCSEARFCN(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    INT32 pdpState;
    INT32 cid;
    UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;	
	switch (operaType)
    {
        case AT_TEST_REQ:    /* AT+QCSEARFCN=? */
        {
            ret = atcReply(atHandle, AT_RC_OK, 0, NULL);
            break;
        }
		case AT_EXEC_REQ:
		{
			ret = devSetCiotFreqReq(atHandle, 3, PNULL, 0, -1, FALSE);
			break;
		}
        case AT_READ_REQ:           /* AT+QCSEARFCN */
        default:
        {
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
            break;
        }

	}

	
    return ret;		
}

CmsRetId nmCPLS(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    INT32 pdpState;
    INT32 cid;
    UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;	
	switch (operaType)
    {
        case AT_TEST_REQ:    /* AT+QCPLS=? */
        {
            ret = atcReply(atHandle, AT_RC_OK, 0, NULL);
            break;
        }
	}

	
    return ret;		
}
CmsRetId nmCPOL(const AtCmdInputContext *pAtCmdReq)
{
	CmsRetId ret = CMS_FAIL;
    INT32 pdpState;
    INT32 cid;
    UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;	
	switch (operaType)
    {
        case AT_TEST_REQ:    /* AT+QCPOL=? */
        {
            ret = atcReply(atHandle, AT_RC_OK, 0, NULL);
            break;
        }
	}	
    return ret;	
}
CmsRetId nmQENG(const AtCmdInputContext *pAtCmdReq)
{
	CmsRetId ret = CMS_FAIL;
    INT32   paraValue = -1;
    UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;	

	CmiDevGetBasicCellListInfoReq   bcInfoReq;
    INT32       mode = 0, maxTimeOutS = 0, saveForLater = 0, reqCellNum = 0, rptMode = 0;

    /* set the default value */
    bcInfoReq.mode      = CMI_DEV_GET_BASIC_CELL_MEAS;
    bcInfoReq.needSave  = FALSE;
    bcInfoReq.maxTimeoutS   = ATC_QENG_1_VAL_DEFAULT;   //8s
    bcInfoReq.reqMaxCellNum = 5;    //1 serving cell + 4 neighber cells
    bcInfoReq.rptMode       = CMI_DEV_BCINFO_SYN_RPT;
    bcInfoReq.rsvd          = 0;
	switch (operaType)
    {
        case AT_TEST_REQ:    /* AT+QENG=? */
        {
            ret = atcReply(atHandle, AT_RC_OK, 0, (CHAR *)"+QENG: (0,3)");
            break;
        }
		case AT_SET_REQ:	/* AT+QENG= */
		{
	        if (atGetNumValue(pParamList, 0, &paraValue,
	              ATC_QENG_0_STATE_VAL_MIN, 3, ATC_QENG_0_STATE_VAL_DEFAULT) == AT_PARA_OK)
	        {
	        	if(paraValue == 0)
	        	{
	        		
                	//ret = devGetECBCINFO(atHandle, &bcInfoReq);
                	ret =devGetESTATUS(atHandle, CMI_DEV_GET_NUESTATS);
	        	}
				else if(paraValue == 3)
				{
					atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_2_ID, pAtCmdReq->chanId);					
                	ret =devGetESTATUS(atHandle, CMI_DEV_GET_ECSTATUS);
				}
				else if(paraValue ==2)
				{
					
				}
	        }
			break;
		}
        case AT_READ_REQ:           /* AT+QENG? */
        default:
        {
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
            break;
        }

		
	}

	
    return ret;		
}

CmsRetId nmQGACT(const AtCmdInputContext *pAtCmdReq)
{
     CmsRetId ret = CMS_FAIL;
    INT32 pdpState;
    INT32 cid;
    UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;

    switch (operaType)
    {
        #if 0
        /*QGACT 只有设置命令*/
        case AT_TEST_REQ:    /* AT+QGACT=? */
        {
            ret = atcReply(atHandle, AT_RC_OK, 0, (CHAR *)"+CGACT: (0,1)");
            break;
        }
        
        case AT_READ_REQ:    /* AT+QGACT?  */
        {
            ret = psGetGPRSContextActivatedList(atHandle);
            break;
        }
        #endif
        case AT_SET_REQ:      /* AT+QGACT= */
        {
            /*
            **  Parse the state.
            */
            if(atGetNumValue(pParamList, 0, &pdpState, ATC_QGACT_0_STATE_VAL_MIN, ATC_QGACT_0_STATE_VAL_MAX, ATC_QGACT_0_STATE_VAL_DEFAULT) != AT_PARA_ERR)
            {
                /* get the <cid> parameter */
                if(atGetNumValue(pParamList, 1, &cid, ATC_QGACT_1_CID_VAL_MIN, ATC_QGACT_1_CID_VAL_MAX, ATC_QGACT_1_CID_VAL_DEFAULT) != AT_PARA_ERR)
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
                    //ret = psSetGPRSContextActivated(atHandle, cid, pdpState);
                    ret = CMS_FAIL;
                }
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

        case AT_EXEC_REQ:   /* AT+QGACT */
        default:
        {
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
    }

    return ret;
}


CmsRetId psQNBIOTEVENT(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32   atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;
    CHAR    respStr[ATEC_IND_RESP_128_STR_LEN] = {0};
    INT32   rptMode;
	
    INT32   rptPSM ;

    switch (operaType)
    {
        case AT_TEST_REQ:            /* AT+QATWAKEUP=? */
        {
            //sprintf((char*)respStr, "+QATWAKEUP: (0,1)\r\n");

            ret = atcReply(atHandle, AT_RC_OK, 0, NULL);
            break;
        }
        case AT_READ_REQ:             /* AT+QATWAKEUP? */
        {
            UINT8   n;
            CHAR    atRspBuf[40] = {0};
            n = mwGetAtChanConfigItemValue(pAtCmdReq->chanId, MID_WARE_AT_CHAN_PSM_RPT_CFG);            
            if (ATC_NPSMR_DISABLE == n)
            {
                sprintf(atRspBuf, "+QNBIOTEVENT: 0,1");
            }
            else
            {                
                
                sprintf(atRspBuf, "+QNBIOTEVENT: 1,1");
            }            

            ret = atcReply(atHandle, AT_RC_OK, 0, atRspBuf);

            break;

        }
        case AT_SET_REQ:             /* AT+QATWAKEUP= */
        {      
            bool status = FALSE;
            if (atGetNumValue(pParamList, 0, &rptMode,
                              ATC_NPSMR_0_VAL_MIN, ATC_NPSMR_0_VAL_MAX, ATC_NPSMR_0_VAL_DEFAULT) == AT_PARA_OK)
            {
            	if(atGetNumValue(pParamList, 1, &rptPSM,
                              ATC_NPSMR_0_VAL_MAX, ATC_NPSMR_0_VAL_MAX, ATC_NPSMR_0_VAL_MAX) == AT_PARA_ERR)
            	{
            		
                	ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_BC26_INVALID_INPUT_VALUE, NULL);
					break;
            	}
                if (rptMode >= ATC_NPSMR_DISABLE && rptMode <= ATC_NPSMR_ENABLE)
                {                                             
//******kt change bug for bc260y 2022-10-20********start****/				
#ifndef FEATURE_BC260Y_AT_ENABLE
                    mwSetAndSaveAtChanConfigItemValue(pAtCmdReq->chanId, MID_WARE_AT_CHAN_ECPURC_HIB_RPT_CFG, rptMode);
#endif
//******kt change bug for bc260y 2022-10-20********end****/
                    mwSetAndSaveAtChanConfigItemValue(pAtCmdReq->chanId, MID_WARE_AT_CHAN_PSM_RPT_CFG, rptMode);
                    ret = CMS_RET_SUCC;

                    if (rptMode == ATC_NPSMR_DISABLE)
                    {
                        atCmdURCReportInPMUFlow(FALSE);
//******kt change bug for bc260y 2022-10-20********start****/				
#ifndef FEATURE_BC260Y_AT_ENABLE
                        slpManAPPSetAONFlag1(FALSE);
#endif
//******kt change bug for bc260y 2022-10-20********end****/

                    }
                    else
                    {
                        atCmdURCReportInPMUFlow(TRUE);
//******kt change bug for bc260y 2022-10-20********start****/				
#ifndef FEATURE_BC260Y_AT_ENABLE
                        slpManAPPSetAONFlag1(TRUE);
#endif
//******kt change bug for bc260y 2022-10-20********end****/

                    }
                    ret = CMS_RET_SUCC;
                }
            }

            if (ret == CMS_RET_SUCC)
            {
                ret = atcReply(atHandle, AT_RC_OK, 0, NULL);
            }
            else
            {
                ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_BC26_INVALID_INPUT_VALUE, NULL);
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


CmsRetId  mmQPLMNS(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;

    switch (operaType)
    {
        case AT_TEST_REQ:          /* AT+QPLMNS=? */
        {
            /*OK*/
            ret = atcReply(atHandle, AT_RC_OK, 0, PNULL);
            break;
        }


        case AT_READ_REQ:             /* AT+QPLMNS?  */
        {
            ret = mmGetEcplmns(atHandle);
            break;
        }      
       
        case AT_EXEC_REQ:             /* AT+QPLMNS  */
        {
          	//ret = mmExecEcplmns(atHandle);
            ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
            break;
        }

        default:
        {
            ret = atcReply(atHandle, AT_RC_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
    }

    return ret;
}


CmsRetId QADC(const AtCmdInputContext *pAtCmdReq)
{
   // CmsRetId rc = CMS_FAIL;
    INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;
    INT32   rptMode=0;

    switch (operaType)
    {
        case AT_TEST_REQ:          /* AT+QADC=? */
        { 	
           // ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+CBC: <voltage>\r\n");
       		ret = atcReply(reqHandle, AT_RC_OK, 0, (CHAR *)"+QADC: (0)\r\n");
            break;
        }
		case AT_EXEC_REQ:      /*AT+QADC*/
		{
			ret = atAdcTaskInit();
			//strncasecmp((const CHAR*)outValueStr, "vbat", strlen("vbat"));
			ret = adcSendMsg(reqHandle, atAdcMsgHandle, AT_ADC_REQ_BITMAP_VIN);
			break;
		}

        case AT_SET_REQ:      /*AT+QADC=*/
		{
             if (atGetNumValue(pParamList, 0, &rptMode,   0, 0, 0) == AT_PARA_OK)
            {                
			    ret = atAdcTaskInit();
			    //strncasecmp((const CHAR*)outValueStr, "vbat", strlen("vbat"));
			    ret = adcSendMsg(reqHandle, atAdcMsgHandle, AT_ADC_REQ_BITMAP_VIN);
            }
            else
           {
                ret = atcReply(reqHandle, AT_RC_CME_ERROR, CME_BC26_INVALID_INPUT_VALUE, NULL);

            }
			break;
		}

        default:
        {
            ret = atcReply(reqHandle, AT_RC_ADC_ERROR, ADC_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
    }

    return ret;
}



CmsRetId N23_GMR_req(const AtCmdInputContext *pAtCmdReq)
{
	CmsRetId ret = CMS_FAIL;
	UINT32	 atHandle = CMS_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
	UINT32	 operaType = (UINT32)pAtCmdReq->operaType;
	AtParamValueCP	pParamList = pAtCmdReq->pParamList;
	CHAR	 reply[128] = {0};
	switch (operaType)
	{
		case AT_EXEC_REQ:
		{
			unsigned char   compTime[9]={0};
			memcpy(compTime, (char*)getNewBuildInfo(),9);
			sprintf((char*)reply, "+GMR: %s_T%sS%c%c%c%c",MODLE_TYPE ,VERSION_INFO_NEW,compTime[4],compTime[5],compTime[6],compTime[7]);
			ret = atcReply(atHandle, AT_RC_OK, CME_SUCC, (CHAR *)reply);
			break;
		}
        default:
        {     	
			ret = atcReply(atHandle, AT_RC_OK, CME_SUCC, NULL);
            break;
        }
	}
    return ret;
}

CmsRetId N23_TUESTATS_req(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId    ret = CMS_FAIL;
    UINT32   atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_REF_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    INT32 paramNumb = pAtCmdReq->paramRealNum;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;
    UINT8   paraStr[ATC_NUESTATS_0_MAX_PARM_STR_LEN] = {0};
    UINT16   paraLen = 0;
    UINT8   statusType = CMI_DEV_GET_ECSTATUS;
    switch (operaType)
    {
        case AT_TEST_REQ:           /* AT+TUESTATS=? */
        {
        	ret = atcReply(atHandle, AT_RC_OK, CME_SUCC, "TUESTATS:(RADIO,CELL,BLER,THP,ALL)\r\n");
            break;
        }
        case AT_SET_REQ:           /* AT+TUESTATS= */
        {
            if (paramNumb == 1)
            {
                memset(paraStr, 0x00, ATC_NUESTATS_0_MAX_PARM_STR_LEN);
                if (atGetStrValue(pParamList, 0, paraStr, ATC_NUESTATS_0_MAX_PARM_STR_LEN, &paraLen, ATC_NUESTATS_0_MAX_PARM_STR_DEFAULT) == AT_PARA_ERR)
                {
                    ECOMM_TRACE(UNILOG_ATCMD_EXEC, N23_TUESTATS_req_1, P_WARNING, 0, "AT+TUESTATS, invalid input string parameter");
                    break;
                }

                if (strcasecmp((const CHAR*)paraStr, "RADIO") == 0)
                {
                    statusType = CMI_DEV_GET_NUESTATS_RADIO;
                }
                else if (strcasecmp((const CHAR*)paraStr, "CELL") == 0)
                {
                    statusType = CMI_DEV_GET_NUESTATS_CELL;
                }
                else if (strcasecmp((const CHAR*)paraStr, "BLER") == 0)
                {
                    statusType = CMI_DEV_GET_NUESTATS_BLER;
                }
                else if (strcasecmp((const CHAR*)paraStr, "THP") == 0)
                {
                    statusType = CMI_DEV_GET_NUESTATS_THP;
                }
                else if (strcasecmp((const CHAR*)paraStr, "ALL") == 0)
                {
                    statusType = CMI_DEV_GET_NUESTATS_ALL;
                }
                else
                {
                    break;
                }

                ret = devGetESTATUS(atHandle, statusType);

                if (ret != CMS_RET_SUCC)
                {
                    ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
                }
                break;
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

CmsRetId N23_NVSETBAND_req(const AtCmdInputContext *pAtCmdReq)
{
	CmsRetId ret = CMS_FAIL;
	INT32	nwMode = CMI_DEV_NB_MODE;
	INT32	band = 0;
	UINT32	atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
	UINT32	 operaType = (UINT32)pAtCmdReq->operaType;
	AtParamValueCP	pParamList = pAtCmdReq->pParamList;
	INT32	getValueRet = AT_PARA_ERR;
	UINT8	i = 0;
	CmiDevSetCiotBandReq	cmiSetBandReq = {0};  //20 bytes

	switch (operaType)
	{
		case AT_READ_REQ:		  /* AT+NVSETBAND? */
		{
			ret = devGetCiotBandModeReq(atHandle);
			break;
		}
		case AT_TEST_REQ:		  /* AT+NVSETBAND=? */
		{
			ret = devGetSupportedCiotBandModeReq(atHandle);
			break;
		}
		case AT_SET_REQ:		 /* AT+NVSETBAND= */
		{
			memset(&cmiSetBandReq, 0x00, sizeof(CmiDevSetCiotBandReq));

			if (atGetNumValue(pParamList, 0, &nwMode,
							  ATC_ECBAND_0_NW_MODE_VAL_MIN, ATC_ECBAND_0_NW_MODE_VAL_MAX, ATC_ECBAND_0_NW_MODE_VAL_DEFAULT) == AT_PARA_OK)
			{
				cmiSetBandReq.nwMode = 0;

				if( nwMode + 1 != pAtCmdReq->paramRealNum )
				{
					goto error;
				}

				for (i = 1; i < pAtCmdReq->paramRealNum; i++)
				{
					getValueRet = atGetNumValue(pParamList, i, &band,
												ATC_ECBAND_1_BAND_VAL_MIN, ATC_ECBAND_1_BAND_VAL_MAX, ATC_ECBAND_1_BAND_VAL_DEFAULT);

					if (getValueRet == AT_PARA_OK)
					{
						if (cmiSetBandReq.bandNum >= CMI_DEV_SUPPORT_MAX_BAND_NUM)
						{
							OsaDebugBegin(FALSE, cmiSetBandReq.bandNum, CMI_DEV_SUPPORT_MAX_BAND_NUM, 0);
							OsaDebugEnd();

							cmiSetBandReq.bandNum++;	//invalid AT CMD
							break;
						}
						cmiSetBandReq.orderedBand[cmiSetBandReq.bandNum] = band;
						cmiSetBandReq.bandNum++;
					}
					else if (getValueRet == AT_PARA_ERR)
					{
						OsaDebugBegin(FALSE, getValueRet, band, i);
						OsaDebugEnd();

						cmiSetBandReq.bandNum = CMI_DEV_SUPPORT_MAX_BAND_NUM+1; //invalid
					}
					else
					{
						break;	//done
					}
				}

				if (cmiSetBandReq.bandNum > 0 && cmiSetBandReq.bandNum <= CMI_DEV_SUPPORT_MAX_BAND_NUM)
				{
					cmiSetBandReq.bRefAT = FALSE;
					ret = devSetCiotBandModeReq(atHandle, &cmiSetBandReq);
				}
			}

			if (ret != CMS_RET_SUCC)
			{
error:			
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

CmsRetId N23_ERA_req(const AtCmdInputContext *pAtCmdReq)
{
	UINT32	 atHandle = CMS_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    return atcReply(atHandle, 0, 0, NULL);
}

#endif

