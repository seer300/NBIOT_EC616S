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



extern UINT8* getBuildInfo(void);
/*****MG 0726 add******/
extern UINT8* getBuildInfoFull(void);
/*****MG 0726 end******/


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
				
            ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+CGMI: <manufacturer_ID>");
        
        }

        case AT_EXEC_REQ:          /* AT+CGMI */
        {
/*****MG 0726 add******/        
          //  sprintf(RspBuf, "+CGMI:\"eigencomm\"");
          /*matching BC95*/
            sprintf(RspBuf, "+CGMI: \""VENDOR_NAME"\"");
          /**/
/*****MG 0726 end******/			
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
			if(Get_Enable_M001())
			ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+CGMM:<list of supported technologies>,<model>");
			else
            ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+CGMM: <list of supported technologies>,<model>");
            break;
        }

        case AT_EXEC_REQ:          /* AT+CGMM */
        {
/*****MG 0726 add******/        
            /*
            #if defined CHIP_EC616 || defined CHIP_EC616_Z0
            sprintf(RspBuf, "+CGMM:\"eigencomm\",\"EC616\"");
            #elif defined CHIP_EC616S
            sprintf(RspBuf, "+CGMM:\"eigencomm\",\"EC616S\"");
            #endif
            */
            /*matching BC95*/
            sprintf(RspBuf, MODULE_NAME);
            /**/
/*****MG 0726 end******/			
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
/*****MG 0726 add******/
CmsRetId  ccCGMR(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32  reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32  operaType = (UINT32)pAtCmdReq->operaType;
    CHAR RspBuf[300] = {0};

    switch (operaType)
    {
        case AT_TEST_REQ:            /* AT+CGMR=? */
        {
            ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
            break;
        }

        case AT_EXEC_REQ:         /* AT+CGMR */
        {
           // sprintf((char*)RspBuf, "+CGMR: %s", getBuildInfo());                    
            //sprintf((char*)RspBuf, "+CGMR: SLM130_T%sS%c%c%c%c", VERSION_INFO_NEW,compTime[4],compTime[5],compTime[6],compTime[7]); 
			//sprintf((char*)RspBuf, "+CGMR:\r\n--Board: EC616_EVK --\r\n--SDK Version: SLM130_T%sS%c%c%c%c --\r\n--EVB Version: EC616_HW_V1.0 --\r\n--Compiled: Dec %c%c 2022 10:00:00 --",
			//VERSION_INFO_NEW,compTime[4],compTime[5],compTime[6],compTime[7],compTime[6],compTime[7]);

			#if 1
			if(Get_Enable_M001())
			    sprintf((char*)RspBuf, "+CGMR:"MODULE_NAME"_T%sS%s", VERSION_INFO_NEW,RELEASE_DATE); 
			else
		   	    snprintf((char*)RspBuf, ATEC_IND_RESP_256_STR_LEN, "+CGMR: %s", getBuildInfoFull());
            #else
                sprintf((char*)RspBuf, "+CGMR:%0x", getChipIdInfuse()); 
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
                    snprintf(rspBuf, ATEC_IND_RESP_128_STR_LEN, "+CGSN: \"%s\"", imeiBuf);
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

                    snprintf(rspBuf, ATEC_IND_RESP_128_STR_LEN, "+CGSN: \"%s\"", snBuf);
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

                    snprintf(rspBuf, ATEC_IND_RESP_128_STR_LEN, "+CGSN: \"%s%s\"", imeiBuf, rspBufTemp);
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
                    snprintf(rspBuf, ATEC_IND_RESP_128_STR_LEN, "+CGSN: \"%s\"", rspBufTemp);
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
if(!Get_Enable_M001())
{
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
           snprintf(rspBuf, ATEC_IND_RESP_128_STR_LEN, "%s", snBuf);
}	   
else
{
             ret = CMS_RET_SUCC;
            memset(imeiBuf, 0, sizeof(imeiBuf));
            appGetImeiNumSync(imeiBuf);
            snprintf(rspBuf, ATEC_IND_RESP_128_STR_LEN, "%s", imeiBuf);
}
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

    switch (operaType)
    {
        case AT_EXEC_REQ:         /* ATI */
        {
			if(Get_Enable_M001() == 1)
          	{
          		sprintf((char*)rspBuf, VENDOR_NAME" \r\n"MODULE_NAME"\r\n"MODULE_NAME"_T%sS%s", VERSION_INFO_NEW,RELEASE_DATE); 
			}
			else
			{
				sprintf((char*)rspBuf, MODULE_NAME_EX"_T%sS%s_"VENDOR_NAME, VERSION_INFO_NEW,RELEASE_DATE);
			}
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

/*****MG 0726 add******/
CmsRetId ccSGSW(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32  reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32  operaType = (UINT32)pAtCmdReq->operaType;
    CHAR    rspBuf[ATEC_IND_RESP_256_STR_LEN] = {0};

    switch (operaType)
    {
        case AT_EXEC_REQ:         /* AT+SGSW*/
        {   

		/*
         #ifdef CUSTOMER_DAHUA
            sprintf((char*)rspBuf, "SLM130.1.37.1.6T%sS%c%c%c%c_%s", VERSION_INFO_NEW,compTime[4],compTime[5],compTime[6],compTime[7],VERSION_DEV_TYPE); 
         #else
            sprintf((char*)rspBuf, "SLM_130_1.0.1_EQ00A_%s%s", VERSION_INFO_NEW,getNewBuildInfo());
         #endif  
          */
          sprintf((char*)rspBuf, MODULE_NAME".%sT%sS%s_%s",BOARD_PATCH,VERSION_INFO_NEW,RELEASE_DATE,VERSION_DEV_TYPE); 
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


CmsRetId ccECVER(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId    ret = CMS_FAIL;
    UINT32  reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32  operaType = (UINT32)pAtCmdReq->operaType;
    CHAR    rspBuf[ATEC_IND_RESP_256_STR_LEN] = {0};  
    INT32   snt;

    switch (operaType)
    {
        case AT_TEST_REQ:            /* AT+ECVER=? */
        {
            sprintf(rspBuf, "+ECVER: (1)");
            ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, rspBuf);
            break;
        }

        case AT_SET_REQ:            /* AT+ECVER=<snt> */
        {
            if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &snt, ATC_ECVER_VAL_MIN, ATC_ECVER_VAL_MAX, ATC_ECVER_VAL_DEFAULT)) != AT_PARA_ERR)
            {
                ret = CMS_RET_SUCC;

                if (snt == 1)
                {                    
                    snprintf((char*)rspBuf, ATEC_IND_RESP_256_STR_LEN, "+ECVER: \"\r\n%s\"\r\n", getBuildInfoFull());                    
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

        default:
        {
            ret = atcReply(reqHandle, AT_RC_CME_ERROR, ( CME_OPERATION_NOT_SUPPORT), NULL);
            break;
        }
    }

    return ret;
}


/*****MG 0726 end******/

//char Enable_M001;

inline int Get_Enable_M001(void)
{
	// defalut value is 0 , AT+VerChange set 1 mean changing from M013 into M001
	return 0;//Enable_M001;
}
#if 0
void verchange_fileinit(void)
{
	INT32 ret = -1;
	OSAFILE fp = PNULL;
	fp = OsaFopen("verchange", "wb+");
    if (fp == PNULL)
    {
        ECOMM_TRACE(UNILOG_EXCEP_PRINT, T01, P_SIG, 0, "Can't open/create 'verchange' file");
        return;
    }
	if(OsaFsize(fp) == 0)
	{
		Enable_M001 = 0;	// defalut value is 0 , AT+VerChange set 1 mean changing from M013 into M001
		ret = OsaFseek(fp, 0, SEEK_SET);
		if(ret != 0)
		{
			ECOMM_TRACE(UNILOG_EXCEP_PRINT, T02, P_SIG, 0, "Seek 'verchange' file failed");
			OsaFclose(fp);
			return;
		}
		ret = OsaFwrite(&Enable_M001, sizeof(Enable_M001), 1, fp);
	    if (ret != 1)
		{
			ECOMM_TRACE(UNILOG_EXCEP_PRINT, T03, P_SIG, 0, "Write 'verchange' file failed");
		}
	}
	else
	{		
		ret = OsaFread(&Enable_M001, sizeof(Enable_M001), 1, fp);
        if(ret != 1)
        {
            ECOMM_TRACE(UNILOG_EXCEP_PRINT, T04, P_SIG, 0, "Can't read 'verchange' file");
        }
	}
	OsaFclose(fp);
	ECOMM_TRACE(UNILOG_EXCEP_PRINT, T00, P_SIG, 1, "[verchange]init[%d]", Enable_M001);
}

CmsRetId  ccVerChange(const AtCmdInputContext *pAtCmdReq)
{
	CmsRetId ret = CMS_FAIL;
    UINT32   atHandle = CMS_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_REF_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
	CHAR     reply[128] = {0};
    switch (operaType)
    {
        case AT_TEST_REQ:	//AT+VerChange=?
        {
        	ret = atcReply(atHandle, AT_RC_OK, CME_SUCC, "+VERCHANGE: (0,1)\r\n");
            break;
        }
        case AT_READ_REQ:	
		{
			sprintf((char*)reply, "+VERCHANGE: %d\r\n", Enable_M001);
			ret = atcReply(atHandle, AT_RC_OK, CME_SUCC, (CHAR *)reply);
            break;
		}
        case AT_SET_REQ:
        {
			INT32 snt;
			if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &snt, 0, 1, -1)) != AT_PARA_ERR)
            {
            	if( snt == 0 || snt == 1)
            	{
					Enable_M001 = snt;
					OSAFILE fp = PNULL;
					fp = OsaFopen("verchange", "wb+");
					if (fp == PNULL)
					{
						ECOMM_TRACE(UNILOG_EXCEP_PRINT, T05, P_SIG, 0, "Can't open/create 'verchange' file");
						goto error;
					}
					ret = OsaFseek(fp, 0, SEEK_SET);
					if(ret != 0)
					{
						ECOMM_TRACE(UNILOG_EXCEP_PRINT, T06, P_SIG, 0, "Seek 'verchange' file failed");
						OsaFclose(fp);
						goto error;
					}
					ret = OsaFwrite(&Enable_M001, sizeof(Enable_M001), 1, fp);
					if (ret != 1)
					{
						ECOMM_TRACE(UNILOG_EXCEP_PRINT, T07, P_SIG, 0, "Write 'verchange' file failed");
						OsaFclose(fp);
						goto error;
					}
					ret = 0;
					OsaFclose(fp);            		
            	}
				else
				{
error:				
					ret = -1;
				}
			}
            if (ret == CMS_RET_SUCC)
            {
                ret = atcReply(atHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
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
#endif
