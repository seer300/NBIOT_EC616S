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
#include <stdlib.h>
#include <string.h>
#include "cmsis_os2.h"
#include "atc_decoder.h"
#include "at_util.h"
#include "ctype.h"
#include "cmicomm.h"
#include "cms_comm.h"
#include "task.h"
#include "queue.h"
#include "bsp.h"
#include "atec_cust_dev.h"
#include "nvram.h"
#include "ps_lib_api.h"
#include "plat_config.h"



extern UINT8* getBuildInfo(void);


#define _DEFINE_AT_REQ_FUNCTION_LIST_

/**
  \fn          CmsRetId ccCGMI(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   pAtCmdReq
  \returns     CmsRetId
*/
CmsRetId ccCGMI(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    CHAR RspBuf[64] = {0};

    switch (operaType)
    {
        case AT_TEST_REQ:         /* AT+CGMI=? */
        {
        	//******kt change bug for bc260y 2022-10-8********start****/
			#ifdef FEATURE_BC260Y_AT_ENABLE
			ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
			#elif (FEATURE_SLM130F_BC28F_ENABLE || FEATURE_SLM190_ENABLE)
			ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
			#else
            ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+CGMI:<manufacturer_ID>");
			#endif
			//******kt change bug for bc260y 2022-10-8********end****/
            break;
        }

        case AT_EXEC_REQ:          /* AT+CGMI */
        {
			#ifdef FEATURE_SLM100_ENABLE  //BC260Y
				sprintf(RspBuf, "MeiG\r\nMeiG_%s\r\nRevision: %s\r\n",MODLE_TYPE,BOARD_TYPE);
			#elif FEATURE_SLM130F_BC28F_ENABLE   //BC28-F
				//sprintf(RspBuf, "+CGMI:MeiG\r\n");
				sprintf(RspBuf, "MeiG\r\n");
			#elif FEATURE_SLM190_ENABLE
			    sprintf(RspBuf, "+CGMI:MeiG\r\n");
			#endif

			ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, RspBuf);	
			break;
        }

        default:
        {
            ret = atcReply(reqHandle, AT_RC_CME_ERROR, ( CME_OPERATION_NOT_SUPPORT), NULL);
            break;
        }
    }

    return ret;
}

/**
  \fn          CmsRetId ccCGMM(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   pAtCmdReq
  \returns     CmsRetId
*/
CmsRetId ccCGMM(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    CHAR RspBuf[64] = {0};

    switch (operaType)
    {
        case AT_TEST_REQ:         /* AT+CGMM=? */
        {
            #if (defined(FEATURE_BC26_AT_ENABLE) || defined(FEATURE_SLM130F_BC28F_ENABLE))  //MG 20220905 add by CJH
            ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
			#else
            ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+CGMM:<list of supported technologies>,<model>");
			#endif
            break;
        }

        case AT_EXEC_REQ:          /* AT+CGMM */
        {
			#ifdef FEATURE_SLM100_ENABLE
				//sprintf(RspBuf, "\"MeiG_%s\"\r\n",MODLE_TYPE);
				sprintf(RspBuf, "MeiG_%s\r\n",MODLE_TYPE);//******kt change bug for bc260y 2022-11-04
			#elif FEATURE_SLM130F_BC28F_ENABLE
				sprintf(RspBuf, "%s\r\n",MODLE_TYPE);
			#elif FEATURE_SLM190_ENABLE
			    sprintf(RspBuf, "%s\r\n",MODLE_TYPE);
			#endif
			
            ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, RspBuf);
            break;
        }

        default:
        {
            ret = atcReply(reqHandle, AT_RC_CME_ERROR, ( CME_OPERATION_NOT_SUPPORT), NULL);
            break;
        }
    }

    return ret;
}

/**
  \fn          CmsRetId ccCGMR(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   pAtCmdReq
  \returns     CmsRetId
*/
CmsRetId  ccCGMR(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32  reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32  operaType = (UINT32)pAtCmdReq->operaType;
    CHAR RspBuf[300] = {0};
	/********MG 20220831 add ****BC260Y*******/
		unsigned char   compTime[9]={0};
		memcpy(compTime, (char*)getNewBuildInfo(),9);
	/********MG 20220831 end ****BC260Y*******/


    switch (operaType)
    {
        case AT_TEST_REQ:            /* AT+CGMR=? */
        {
            ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
            break;
        }

        case AT_EXEC_REQ:         /* AT+CGMR */
        {
#if 0 // added by LGF 20230609134611   
        /********MG 20220831 add ****BC260Y*******/
				#ifdef FEATURE_SLM100_ENABLE
					sprintf((char*)RspBuf, "Revision: %s_T%sS%c%c%c%c",MODLE_TYPE ,VERSION_INFO_NEW,compTime[4],compTime[5],compTime[6],compTime[7]); 
				#elif FEATURE_SLM130F_BC28F_ENABLE
					sprintf((char*)RspBuf, "Revision:%s_T%sS%c%c%c%c",MODLE_TYPE ,VERSION_INFO_NEW,compTime[4],compTime[5],compTime[6],compTime[7]);
				#elif FEATURE_SLM190_ENABLE
				    sprintf((char*)RspBuf, "Revision:%s_T%sS%c%c%c%c",MODLE_TYPE ,VERSION_INFO_NEW,compTime[4],compTime[5],compTime[6],compTime[7]);
				#endif
#else
			sprintf((char*)RspBuf, "+CGMR: %s_T%sS%c%c%c%c",MODLE_TYPE ,VERSION_INFO_NEW,compTime[4],compTime[5],compTime[6],compTime[7]);
#endif
			ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, RspBuf);
			break;
		/********MG 20220831 end ****BC260Y*******/
        }

        default:
        {
            ret = atcReply(reqHandle, AT_RC_CME_ERROR, ( CME_OPERATION_NOT_SUPPORT), NULL);
            break;
        }
    }

    return ret;
}

/**
  \fn          CmsRetId ccCGSN(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   pAtCmdReq
  \returns     CmsRetId
*/
CmsRetId  ccCGSN(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId    ret = CMS_FAIL;
    UINT32  reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32  operaType = (UINT32)pAtCmdReq->operaType;
    CHAR    rspBuf[ATEC_IND_RESP_128_STR_LEN] = {0};
    CHAR    rspBufTemp[8] = {0};
    CHAR    imeiBuf[18] = {0};
    CHAR    snBuf[32] = {0};
    INT32   snt;

    switch (operaType)
    {
        case AT_TEST_REQ:            /* AT+CGSN=? */
        {
            sprintf(rspBuf, "+CGSN: (0,1,2,3)");
            ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, rspBuf);
            break;
        }

        case AT_SET_REQ:            /* AT+CGSN=<snt> */
        {
            if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &snt, CC_CGSN_VALUE_MIN, CC_CGSN_VALUE_MAX, CC_CGSN_VALUE_DEF)) != AT_PARA_ERR)
            {
                ret = CMS_RET_SUCC;

                if (snt == 1)
                {
                    /*
                     * returns the IMEI (International Mobile station Equipment Identity)
                     */
                    memset(imeiBuf, 0, sizeof(imeiBuf));
                    appGetImeiNumSync(imeiBuf);
					#ifdef FEATURE_SLM130F_BC28F_ENABLE  //MG 20220902 add by CJH
                    snprintf(rspBuf, ATEC_IND_RESP_128_STR_LEN, "+CGSN: %s", imeiBuf);
					#elif FEATURE_BC260Y_AT_ENABLE
					snprintf(rspBuf, ATEC_IND_RESP_128_STR_LEN, "+CGSN: %s", imeiBuf);
                    #else
					snprintf(rspBuf, ATEC_IND_RESP_128_STR_LEN, "+CGSN: \"%s\"", imeiBuf);
					#endif
                }
                else if (snt == 0)
                {
                    /*
                     * returns <sn>
                     */
                    memset(snBuf, 0, sizeof(snBuf));

                    if (!appGetSNNumSync(snBuf))
                    {
                        /*
                         * <sn>: one or more lines of information text determined by the MT manufacturer. Typically,
                         *  the text will consist of a single line containing the IMEI number of the MT, but manufacturers
                         *  may choose to provide more information if desired.
                         * If SN not set, return IMEI
                         */
                        memset(snBuf, 0, sizeof(snBuf));
                        appGetImeiNumSync(snBuf);
                    }
                    #ifdef FEATURE_SLM130F_BC28F_ENABLE  //MG 20220902 add by CJH
                    //snprintf(rspBuf, ATEC_IND_RESP_128_STR_LEN, "+CGSN: %s", snBuf);
					snprintf(rspBuf, ATEC_IND_RESP_128_STR_LEN, "%s", snBuf); //kt add 2022-11-21
					#elif FEATURE_BC260Y_AT_ENABLE  //kt add 2022-10-21
						snprintf(rspBuf, ATEC_IND_RESP_128_STR_LEN, "%s", snBuf);
					#else
					snprintf(rspBuf, ATEC_IND_RESP_128_STR_LEN, "+CGSN: \"%s\"", snBuf);
					#endif
                }
                else if (snt == 2)
                {
                    /*
                     * returns the IMEISV (International Mobile station Equipment Identity and Software Version number)
                     */
                    memset(imeiBuf, 0, sizeof(imeiBuf));
                    appGetImeiNumSync(imeiBuf);

                    snprintf(rspBufTemp, 8, "%s", SDK_MAJOR_VERSION);

                    /* get 2 bytes SN */
                    rspBufTemp[0] = rspBufTemp[1];
                    rspBufTemp[1] = rspBufTemp[2];
                    rspBufTemp[2] = 0;

                    imeiBuf[14] = 0;      //delete CD
                    #ifdef FEATURE_SLM130F_BC28F_ENABLE  //MG 20220902 add by CJH 
                    snprintf(rspBuf, ATEC_IND_RESP_128_STR_LEN, "+CGSN: %s%s", imeiBuf, rspBufTemp);
					#elif FEATURE_BC260Y_AT_ENABLE  
						snprintf(rspBuf, ATEC_IND_RESP_128_STR_LEN, "+CGSN: %s%s", imeiBuf, rspBufTemp);
					#else
                    snprintf(rspBuf, ATEC_IND_RESP_128_STR_LEN, "+CGSN: \"%s%s\"", imeiBuf, rspBufTemp);
					#endif
                }
                else if (snt == 3)
                {
                    /*
                     * returns the SVN (Software Version Number)
                    */
                    snprintf(rspBufTemp, 8, "%s", SDK_MAJOR_VERSION);

                    /* get 2 bytes SN */
                    rspBufTemp[0] = rspBufTemp[1];
                    rspBufTemp[1] = rspBufTemp[2];
                    rspBufTemp[2] = 0;
					#ifdef FEATURE_SLM130F_BC28F_ENABLE  //MG 20220902 add by CJH
                    snprintf(rspBuf, ATEC_IND_RESP_128_STR_LEN, "+CGSN: %s", rspBufTemp);
					#elif FEATURE_BC260Y_AT_ENABLE 
					snprintf(rspBuf, ATEC_IND_RESP_128_STR_LEN, "+CGSN: %s", rspBufTemp);
					#else
                    snprintf(rspBuf, ATEC_IND_RESP_128_STR_LEN, "+CGSN: \"%s\"", rspBufTemp);
					#endif
                }
                else
                {
                    //should not arrive here
                    OsaDebugBegin(FALSE, snt, 0, 0);
                    OsaDebugEnd();

                    ret = atcReply(reqHandle, AT_RC_CME_ERROR, ( CME_INCORRECT_PARAM), NULL);
                }
            }

            if (ret == CMS_RET_SUCC)
            {
                ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, rspBuf);
            }
            else
            {
                ret = atcReply(reqHandle, AT_RC_CME_ERROR, ( CME_INCORRECT_PARAM), NULL);
            }
            break;
        }

        case AT_EXEC_REQ:            /* AT+CGSN */
        {
            /*
             * To get <sn> which returns IMEI of the MT
             * AT+CGSN
             * 490154203237518
             * OK
            */
           ret = CMS_RET_SUCC;
           memset(snBuf, 0, sizeof(snBuf));
           if (!appGetSNNumSync(snBuf))
           {
               /*
                * <sn>: one or more lines of information text determined by the MT manufacturer. Typically,
                *  the text will consist of a single line containing the IMEI number of the MT, but manufacturers
                *  may choose to provide more information if desired.
                * If SN not set, return IMEI
                */
               memset(snBuf, 0, sizeof(snBuf));
               appGetImeiNumSync(snBuf);
           }
#if 0 // added by LGF 20230609 for N23		   
           snprintf(rspBuf, ATEC_IND_RESP_128_STR_LEN, "%s", snBuf);
#else
		   snprintf(rspBuf, ATEC_IND_RESP_128_STR_LEN, "+CGSN: %s", snBuf);
#endif
           ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, rspBuf);
           break;
        }

        default:
        {
            ret = atcReply(reqHandle, AT_RC_CME_ERROR, ( CME_OPERATION_NOT_SUPPORT), NULL);
            break;
        }
    }

    return ret;
}


/**
  \fn          CmsRetId ccATI(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   pAtCmdReq
  \returns     CmsRetId
*/
CmsRetId ccATI(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32  reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32  operaType = (UINT32)pAtCmdReq->operaType;
    CHAR    rspBuf[ATEC_IND_RESP_256_STR_LEN] = {0};
	/********MG 20220831 add ****BC260Y*******/
		unsigned char   compTime[9]={0};
		memcpy(compTime, (char*)getNewBuildInfo(),9);
	/********MG 20220831 end ****BC260Y*******/

    switch (operaType)
    {
        case AT_EXEC_REQ:         /* ATI */
        {
        /********MG 20220831 add ****BC260Y*******/
				#ifdef FEATURE_SLM100_ENABLE
						sprintf((char*)rspBuf, "MeiG\r\n%s\r\nRevision: %s_T%sS%c%c%c%c", MODLE_TYPE, MODLE_TYPE,VERSION_INFO_NEW,compTime[4],compTime[5],compTime[6],compTime[7]); 
				#elif FEATURE_SLM130F_BC28F_ENABLE
					sprintf((char*)rspBuf, "MeiG\r\n%s\r\nRevision:%s_T%sS%c%c%c%c",MODLE_TYPE,MODLE_TYPE, VERSION_INFO_NEW,compTime[4],compTime[5],compTime[6],compTime[7]);
				#elif FEATURE_SLM190_ENABLE
				    sprintf((char*)rspBuf, "MeiG\r\n%s\r\nRevision:%s_T%sS%c%c%c%c",MODLE_TYPE,MODLE_TYPE, VERSION_INFO_NEW,compTime[4],compTime[5],compTime[6],compTime[7]);
				#endif

			ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, rspBuf);
			break;
		/********MG 20220831 end ****BC260Y*******/
		}

        default:
        {
            ret = atcReply(reqHandle, AT_RC_CME_ERROR, (CME_OPERATION_NOT_SUPPORT), NULL);
            break;
        }
    }

    return ret;
}

/**
  \fn          CmsRetId cdevATANDF(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   pAtCmdReq
  \returns     CmsRetId
*/
CmsRetId cdevATANDF(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId    ret = CMS_FAIL;
    UINT32      reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32      operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;
    INT32       param0 = 0;

    switch (operaType)
    {
        case AT_EXEC_REQ:       /* AT&F */
        {
            //snprintf((char*)rspBuf, ATEC_IND_RESP_256_STR_LEN, "Eigencomm %s", getBuildInfo());
            ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, "&F: EXEC not support now");

            break;
        }

        case AT_SET_REQ:            /* AT&F0 */
        case AT_BASIC_EXT_SET_REQ:  /* AT&F=0 */
        {
            if (atGetNumValue(pParamList, 0, &param0,
                              CC_DEV_ATF_0_VAL_MIN, CC_DEV_ATF_0_VAL_MAX, CC_DEV_ATF_0_VAL_DEFAULT) == AT_PARA_OK)
            {
                ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, "&F0: not support now");
            }
            else
            {
                ret = atcReply(reqHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
            }
            break;
        }

        case AT_TEST_REQ:       /* AT&F=? */
        {
            ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, "&F: (0)");
            break;
        }

        case AT_READ_REQ:       /* AT&F?, not support */
        default:
        {
            ret = atcReply(reqHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
    }

    return ret;
}

/********MG 20220831 add ****BC260Y*******/
CmsRetId ccSGSW(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32  reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32  operaType = (UINT32)pAtCmdReq->operaType;
    CHAR    rspBuf[ATEC_IND_RESP_256_STR_LEN] = {0};
    unsigned char compTime[9]={0};

    memcpy(compTime, (char*)getNewBuildInfo(),9);
    switch (operaType)
    {
        case AT_EXEC_REQ:         /* AT+SGSW*/
        {   
				#ifdef FEATURE_SLM100_ENABLE  //BC260Y
	          		sprintf((char*)rspBuf, "%s.1.39.%sT%sS%c%c%c%c_%s",MODLE_TYPE,BOARD_PATCH,VERSION_INFO_NEW,compTime[4],compTime[5],compTime[6],compTime[7],VERSION_DEV_TYPE); 		
				#elif FEATURE_SLM130F_BC28F_ENABLE    //BC28-F
					sprintf((char*)rspBuf, "%s.1.39.%sT%sS%c%c%c%c_%s",MODLE_TYPE,BOARD_PATCH,VERSION_INFO_NEW,compTime[4],compTime[5],compTime[6],compTime[7],VERSION_DEV_TYPE);
                #elif FEATURE_SLM190_ENABLE
				    sprintf((char*)rspBuf, "%s.1.39.%sT%sS%c%c%c%c_%s",MODLE_TYPE,BOARD_PATCH,VERSION_INFO_NEW,compTime[4],compTime[5],compTime[6],compTime[7],VERSION_DEV_TYPE);
				#endif
				ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, rspBuf);		
            break;
        }

        default:
        {
            ret = atcReply(reqHandle, AT_RC_CME_ERROR, (CME_OPERATION_NOT_SUPPORT), NULL);
            break;
        }
    }

    return ret;
}
/********MG 20220831 end ****BC260Y*******/

#define RESET_TIME_MIN 1
#define RESET_TIME_MAX 6
#define RESET_TIME_DEFAULT 6
/********MG 20230323 add ****BC260Y*******/
CmsRetId ccRSTCTL(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32  reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32  operaType = (UINT32)pAtCmdReq->operaType;
    CHAR    rspBuf[ATEC_IND_RESP_256_STR_LEN] = {0};
    UINT32   reset_time = 6;
	
    switch (operaType)
    {
        case AT_SET_REQ:        
        {
        	if(atGetNumValue(pAtCmdReq->pParamList, 0, &reset_time, RESET_TIME_MIN, RESET_TIME_MAX, RESET_TIME_DEFAULT) != AT_PARA_ERR)
        	{
				if(mwGetRstctlTime() != reset_time)
					mwSetRstctlTime((UINT8)reset_time);
				
				ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);		
        	}

			else
            	ret = atcReply(reqHandle, AT_RC_CME_ERROR, (CME_OPERATION_NOT_SUPPORT), NULL);
			
            break;
        }

		case AT_TEST_REQ:
		{
		    sprintf((char*)rspBuf, "\r\n+RSTCTL: (1-6)");		
			ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, rspBuf); 	
		    break;
		}

		case AT_READ_REQ:
		{
		    sprintf((char*)rspBuf, "\r\n+RSTCTL: %d", mwGetRstctlTime());
			ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, rspBuf); 	
            break;
		}

        default:
        {
            ret = atcReply(reqHandle, AT_RC_CME_ERROR, (CME_OPERATION_NOT_SUPPORT), NULL);
            break;
        }
    }

    return ret;
}
/********MG 20230323 end ****BC260Y*******/

//kt add
char EnableMode;

char GetEnableMODE(void)
{
	return EnableMode;
}

void MGModeFileInit(void)
{
	INT32 ret = -1;
	OSAFILE fp = PNULL;
	fp = OsaFopen("MG_mode.nvm", "wb+");
    if (fp != PNULL)
    {
        if(OsaFsize(fp) == 0)
		{
			EnableMode = 0;	
			if(OsaFseek(fp, 0, SEEK_SET) != 0)
			{
				OsaFwrite(&EnableMode, sizeof(EnableMode), 1, fp);
			}	
		}
		else
		{		
			OsaFread(&EnableMode, sizeof(EnableMode), 1, fp);
		}
		OsaFclose(fp);
    }	
}

CmsRetId  ccMGMode(const AtCmdInputContext *pAtCmdReq)
{
	CmsRetId ret = CMS_FAIL;
    UINT32   atHandle = CMS_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_REF_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
	CHAR     reply[128] = {0};
    switch (operaType)
    {
        case AT_TEST_REQ:	//AT+MGMODE=?
        {
        	ret = atcReply(atHandle, AT_RC_OK, CME_SUCC, "+MGMODE:(DebugMode,NormalMode)\r\n");
            break;
        }
        case AT_READ_REQ:	//AT+MGMODE?
		{
			if(GetEnableMODE() == true)
			{
				sprintf((char*)reply, "+MGMODE:DebugMode\r\n");
			}
			else if(GetEnableMODE() == false)
			{
				sprintf((char*)reply, "+MGMODE:NormalMode\r\n");
			}
			ret = atcReply(atHandle, AT_RC_OK, CME_SUCC, (CHAR *)reply);
            break;
		}
        case AT_SET_REQ:
        {
			UINT8 str_mode[32]={0};
			UINT16 length = 0;
			
			if(atGetStrValue(pAtCmdReq->pParamList, 0, str_mode, 32,  &length, (CHAR *)NULL) != AT_PARA_ERR)
            {
				if(strncasecmp(str_mode,"DebugMode",strlen("DebugMode")) == 0)
				{
					EnableMode = 1;
					BSP_SetPlatConfigItemValue(PLAT_CONFIG_ITEM_SLEEP_MODE, LP_STATE_ACTIVE);
					BSP_SetPlatConfigItemValue(PLAT_CONFIG_ITEM_ENABLE_PM, PMU_ENABLE_MAGIC);
					pmuSetDeepestSleepMode(LP_STATE_ACTIVE);
					BSP_SavePlatConfigToFs();
				}
				else if(strncasecmp(str_mode,"NormalMode",strlen("NormalMode")) == 0)
				{
					EnableMode = 0;
					BSP_SetPlatConfigItemValue(PLAT_CONFIG_ITEM_SLEEP_MODE, LP_STATE_HIBERNATE);
					BSP_SetPlatConfigItemValue(PLAT_CONFIG_ITEM_ENABLE_PM, PMU_ENABLE_MAGIC);
					pmuSetDeepestSleepMode(LP_STATE_HIBERNATE);
					BSP_SavePlatConfigToFs();
				}
				else
				{
					ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
					break;
				}
			
				OSAFILE fp = PNULL;
				fp = OsaFopen("MG_mode.nvm", "wb+");
				if (fp != PNULL)
				{
					if(OsaFseek(fp, 0, SEEK_SET) == 0)
					{
						OsaFwrite(&EnableMode, sizeof(EnableMode), 1, fp);
					}
					else
					{
						ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
						break;
					}
					OsaFclose(fp);
				}
				else
				{
					ret = atcReply(atHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
					break;
				}
				
				ret = atcReply(atHandle, AT_RC_OK, CME_SUCC, NULL);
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

