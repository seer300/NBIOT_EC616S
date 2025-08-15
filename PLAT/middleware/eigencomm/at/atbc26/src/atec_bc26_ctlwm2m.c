/****************************************************************************
 *
 * Copy right:   2017-, Copyrigths of EigenComm Ltd.
 * File name:    atec_ctlwm2m.c
 * Description:  at entry for ctlwm2m source file
 * History:      Rev1.0   2018-08-06
 *
 ****************************************************************************/
#include "bsp.h"
#include "at_util.h"
#include "ps_lib_api.h"
#include "atec_bc26_ctlwm2m.h"
#include "ctiot_lwm2m_sdk.h"
#include "atec_bc26_ctlwm2m_cnf_ind.h"
#include "ec_ctlwm2m_api.h"
//#include "../../ct_internals.h"
#include "at_ctlwm2m_task.h"
#include "ctiot_NV_data.h"

static INT32 g_seq_num = 0;

static bool atParserCheckHexstr(const UINT8* hexStr)
{
    int len = strlen((const char *)hexStr);
    int i = 0;
    if(len % 2 != 0)
        return 0;
    for(i = 0; i < len; i ++)
    {
        if(!((hexStr[i] >= '0' && hexStr[i] <= '9')
            ||(hexStr[i] >= 'a' && hexStr[i] <= 'f')
            || (hexStr[i] >= 'A' && hexStr[i] <= 'F')))
            return 0;
    }
    return 1;
}





/**
  \fn          CmsRetId ctm2mSETPM(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   pParamList
  \param[in]   paramNumb
  \param[in]   *infoPtr
  \param[in]   *xidPtr
  \param[in]   *argPtr
  \returns     CmsRetId
*/
CmsRetId  ctm2mQLWSERV(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    CHAR rspBuf[MAX_RSP_LEN] = {0};
    UINT16 ret = 0, length = 0;
    UINT8 serverIP[MAX_SERVER_LEN+1]={0};
    INT32 lifeTime = 86400, port = 0;

    switch (operaType)
    {
        case AT_TEST_REQ:         /* AT+QLWSERV =? */
        {
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)"+QLWSERV: \"<IP_address>\",(1-65535)");
            break;
        }
        case AT_SET_REQ:      /* AT+QLWSERV= */
        {
            if(atGetStrValue(pAtCmdReq->pParamList, 0, serverIP, MAX_SERVER_LEN+1, &length, (CHAR *)NULL) == AT_PARA_ERR)
            {
                rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, CTIOT_EB_PARAMETER_VALUE_ERROR, NULL);
                break;
            }
            if(atGetNumValue(pAtCmdReq->pParamList, 1, &port, CTM2MSETPM_1_PORT_MIN, CTM2MSETPM_1_PORT_MAX, CTM2MSETPM_1_PORT_DEF) == AT_PARA_ERR)
            {
                rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, CTIOT_EB_PARAMETER_VALUE_ERROR, NULL);
                break;
            }
            /*
            if(atGetNumValue(pAtCmdReq->pParamList, 2, &lifeTime, CTM2MSETPM_2_LIFETIME_MIN, CTM2MSETPM_2_LIFETIME_MAX, CTM2MSETPM_2_LIFETIME_DEF) == AT_PARA_ERR)
            {
                rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, CTIOT_ED_LIFETIME_ERROR, NULL);
                break;
            }
            */
            
            ret = ctiot_Bc26_at_set_pm(NULL, (CHAR *)serverIP, port, lifeTime, reqHandle);
            if(ret != CTIOT_NB_SUCCESS)
            {
                rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, CTIOT_EB_PARAMETER_VALUE_ERROR, NULL);
            }
            else
            {
                rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
            }
            break;
        }

        case AT_READ_REQ:        /* AT+QLWSERV? */
        {
            ctiot_Bc26_at_get_pm(NULL, (CHAR *)serverIP, (UINT16 *)&port, (uint32_t *)&lifeTime);

            if(strlen((const CHAR*)serverIP) == 0)
                snprintf(rspBuf, MAX_RSP_LEN, "+QLWSERV: 0");
            else
                snprintf(rspBuf, MAX_RSP_LEN, "+QLWSERV: \"%s\",%d", serverIP, port);

            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)rspBuf);
            break;
        }

        default:
        {
            rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, CTIOT_EE_OPERATOR_NOT_SUPPORTED, NULL);
            break;
        }
    }

    return rc;
}



/**
  \fn          CmsRetId ctm2mREG(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   paramValueList
  \param[in]   paramNumb
  \param[in]   *infoPtr
  \param[in]   *xidPtr
  \param[in]   *argPtr
  \returns     CmsRetId
*/
CmsRetId  ctm2mQLWOPEN(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32 operaType = (UINT32)pAtCmdReq->operaType;
    UINT16 ret = 0;
    CHAR rspBuf[MAX_RSP_LEN] = {0};
    UINT32 mode=0;

    switch (operaType)
    {        
        case AT_SET_REQ:           /* AT+QLWOPEN=*/
        {

            if(atGetNumValue(pAtCmdReq->pParamList, 0, &mode, CTM2MQLWOPEN_0_MODE_DEF, CTM2MQLWOPEN_0_MODE_DEF, CTM2MQLWOPEN_0_MODE_DEF) == AT_PARA_ERR)
            {
                rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, CTIOT_EB_PARAMETER_VALUE_ERROR, NULL);
                break;
            }
        
            ret = ctiot_Bc26_at_reg(NULL);
            if(ret != CTIOT_NB_SUCCESS)
            {
                rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, ret, NULL);
            }
            else
            {
                rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
            }
            break;
        }
/*
        case AT_READ_REQ:
        {
            int login_status = ctiot_at_get_loginstatus();
            snprintf(rspBuf, MAX_RSP_LEN, "+QLWREG=: %d", login_status);
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)rspBuf);
            break;
        }
*/
        default:
        {
            rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, CTIOT_EE_OPERATOR_NOT_SUPPORTED, NULL);
            break;
        }
    }

    return rc;
}

/**
  \fn          CmsRetId ctm2mUPDATE(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   paramValueList
  \param[in]   paramNumb
  \param[in]   *infoPtr
  \param[in]   *xidPtr
  \param[in]   *argPtr
  \returns     CmsRetId
*/
CmsRetId  ctm2mQLWUPDATE(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32 operaType = (UINT32)pAtCmdReq->operaType;
    
    UINT16 ret = 0;
    UINT32 lifetime = 0;
    
    switch (operaType)
    {
      case AT_SET_REQ:           /* AT+QLWUPDATE=*/
        {
            if(atGetNumValue(pAtCmdReq->pParamList, 0, &lifetime, CTM2MQLWUPDATE_0_LIFTIME_MIN, CTM2MQLWUPDATE_0_LIFTIME_MAX, CTM2MQLWUPDATE_0_LIFTIME_DEF) == AT_PARA_ERR)
            {
                rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, CTIOT_EB_PARAMETER_VALUE_ERROR, NULL);
                break;
            }           

            ctiot_funcv1_set_lifetime(NULL, (UINT32)lifetime);                
            ctiot_funcv1_boot_flag_e bootflag = ctiot_at_get_bootflag();
            if(bootflag != BOOT_LOCAL_BOOTUP){
                rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, CTIOT_EE_OPERATOR_NOT_SUPPORTED, NULL);
            }else{
                ret = ctlwm2m_client_create();
                if(ret != CTIOT_NB_SUCCESS)
                {
                    rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, ret, NULL);
                }
                else
                {
                    rc = ctlwm2m_client_update(reqHandle);
                }
            }
            break;
        }

      case AT_EXEC_REQ:
            lifetime = 86400;
            ctiot_funcv1_set_lifetime(NULL, (UINT32)lifetime);                
            ctiot_funcv1_boot_flag_e bootflag = ctiot_at_get_bootflag();
            if(bootflag != BOOT_LOCAL_BOOTUP){
                rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, CTIOT_EE_OPERATOR_NOT_SUPPORTED, NULL);
            }else{
                ret = ctlwm2m_client_create();
                if(ret != CTIOT_NB_SUCCESS)
                {
                    rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, ret, NULL);
                }
                else
                {
                    rc = ctlwm2m_client_update(reqHandle);
                }
            }

      break;


      case AT_READ_REQ:        /* AT+QLWUPDATE=? */
          {               
              rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)"+QLWUPDATE: 0-2147483647");
              break;
          }


        default:
        {
            rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, CTIOT_EE_OPERATOR_NOT_SUPPORTED, NULL);
            break;
        }
    }

    return rc;
}

/**
  \fn          CmsRetId ctm2mDEREG(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   paramValueList
  \param[in]   paramNumb
  \param[in]   *infoPtr
  \param[in]   *xidPtr
  \param[in]   *argPtr
  \returns     CmsRetId
*/
CmsRetId  ctm2mQLWCLOSE(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32 operaType = (UINT32)pAtCmdReq->operaType;
    UINT16 ret = 0;

    switch (operaType)
    {
        case AT_EXEC_REQ:           /* AT+QLWCLOSE *///TODO AT_EXEC_REQ
        {
            ctiot_funcv1_boot_flag_e bootflag = ctiot_Bc26_at_get_bootflag();
            if(bootflag != BOOT_LOCAL_BOOTUP){
                rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, CTIOT_EA_OPERATION_FAILED_NOSESSION, NULL);
            }else{
                ret = ctlwm2m_client_create();
                if(ret != CTIOT_NB_SUCCESS)
                {
                    rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, ret, NULL);
                }
                else
                {
                    rc = ctlwm2m_client_dereg(reqHandle);
                }
            }
            break;
        }

        default:
        {
            rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, CTIOT_EE_OPERATOR_NOT_SUPPORTED, NULL);
            break;
        }
    }

    return rc;
}

/**
  \fn          CmsRetId ctm2mSEND(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   paramValueList
  \param[in]   paramNumb
  \param[in]   *infoPtr
  \param[in]   *xidPtr
  \param[in]   *argPtr
  \returns     CmsRetId
*/
CmsRetId  ctm2mQLWDATASEND(const AtCmdInputContext *pAtCmdReq)
{

    CmsRetId rc = CMS_FAIL;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    UINT8 *data = NULL;
    INT32 mode = 1;
    UINT32 length = 0;
    UINT16 strlength = 0;
    UINT16 ret = 0;

    INT32 obj = 0;    
    INT32 ins = 0;
    INT32 res = 0;
    
    UINT8 getmode[20] = {0};
    UINT16 modelength = 0;   
 
    switch (operaType)
    {
        case AT_TEST_REQ:         /* AT+QLWDATASEND =? */
        {
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)"+QLWDATASEND: 19,0,0,1-1024,\"<Data>\",(0x0000,0x0100)");
            break;
        }
        case AT_SET_REQ:      /* AT+QLWDATASEND= */
        {
            
            if(atGetNumValue(pAtCmdReq->pParamList, 0, &obj, CTM2MQLWSEND_0_OBJ_DEF, CTM2MQLWSEND_0_OBJ_DEF, CTM2MQLWSEND_0_OBJ_DEF) == AT_PARA_ERR)
                {
                    rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, CTIOT_EB_PARAMETER_VALUE_ERROR, NULL);
                    break;
                }

            if(atGetNumValue(pAtCmdReq->pParamList, 1, &ins, CTM2MQLWSEND_1_INS_DEF, CTM2MQLWSEND_1_INS_DEF, CTM2MQLWSEND_1_INS_DEF) == AT_PARA_ERR)
                {
                    rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, CTIOT_EB_PARAMETER_VALUE_ERROR, NULL);
                    break;
                }


            if(atGetNumValue(pAtCmdReq->pParamList, 2, &res, CTM2MQLWSEND_2_RES_DEF, CTM2MQLWSEND_2_RES_DEF, CTM2MQLWSEND_2_RES_DEF) == AT_PARA_ERR)
                {
                    rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, CTIOT_EB_PARAMETER_VALUE_ERROR, NULL);
                    break;
                }


            if(atGetNumValue(pAtCmdReq->pParamList, 3, &length, CTM2MQLWSEND_3_LEN_MIN, CTM2MQLWSEND_3_LEN_MAX, CTM2MQLWSEND_3_LEN_DEF) == AT_PARA_ERR)
                {
                    rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, CTIOT_EB_PARAMETER_VALUE_ERROR, NULL);
                    break;
                }

            
        /*
            atGetStrLength(pAtCmdReq->pParamList, 0, &length);
            if(length > MAX_CONTENT_LEN || length == 0)
            {
                rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, CTIOT_EB_DATA_LENGTH_OVERRRUN, NULL);
                break;
            }
            if (length%2 != 0)
            {
                rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, CTIOT_EB_DATA_LENGTH_NOT_EVEN, NULL);
                break;
            }
          */  
           
            data = malloc(length*2+1);
            memset(data,0,length*2+1);
            if(atGetStrValue(pAtCmdReq->pParamList, 4, data, MAX_CONTENT_LEN+1, &strlength, (CHAR *)NULL) == AT_PARA_ERR)
            {
                free(data);
                rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, CTIOT_EB_DATA_LENGTH_OVERRRUN, NULL);
                break;
            }
            
            if(atGetStrValue(pAtCmdReq->pParamList, 5, getmode, 20+1, &modelength, (CHAR *)NULL) == AT_PARA_ERR)
            {
                free(data);
                rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, CTIOT_EB_DATA_LENGTH_OVERRRUN, NULL);
                break;
            }


            if((strncasecmp((const CHAR*)getmode, "0X0000", strlen("0X0000")) != 0) &&
                    (strncasecmp((const CHAR*)getmode, "0X0100", strlen("0X0100")) != 0))

                {
                     free(data);
                     rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, CTIOT_EB_PARAMETER_VALUE_ERROR, NULL);
                }

                
                 if(strncasecmp((const CHAR*)getmode, "0X0000", strlen("0X0000")) == 0)
                 {
                        mode = 1;
                 }
                 else  if(strncasecmp((const CHAR*)getmode, "0X0100", strlen("0X0100")) == 0)
                 {
                         mode = 0;
                 }
            
            if(!atParserCheckHexstr(data))
            {
                free(data);
                rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, CTIOT_EB_PARAMETER_VALUE_ERROR, NULL);
                break;
            }
            
            ctiot_funcv1_boot_flag_e bootflag = ctiot_at_get_bootflag();
            if(bootflag != BOOT_LOCAL_BOOTUP){
                free(data);
                rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, CTIOT_EA_OPERATION_FAILED_NOSESSION, NULL);
            }else
                {
                ret = ctlwm2m_client_create();
                
                if(ret != CTIOT_NB_SUCCESS)
                {
                    free(data);
                    rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, ret, NULL);
                }
                else
                {                    
                    rc = ctlwm2m_client_send(reqHandle, (CHAR *)data, mode, 0/* seqNum for extend later*/);                    
                }
            }
            break;
            
        }
        
        default:
        {
            rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, CTIOT_EE_OPERATOR_NOT_SUPPORTED, NULL);
            break;
        }
    }
   
    return rc;
    
}





/**
  \fn          CmsRetId ctm2mREAD(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   paramValuePtr
  \param[in]   paramNumb
  \param[in]   *infoPtr
  \param[in]   *xidPtr
  \param[in]   *argPtr
  \returns     CmsRetId
*/
CmsRetId  ctm2mQLWRD(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    UINT16 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    UINT8* data = NULL;
    UINT16 datalen = 0;
    CHAR* rspBuf = NULL;
    CHAR* dataBuf = NULL;
    UINT32 readlen = 0;
    
    switch (operaType)
    {

         case AT_TEST_REQ:      /* AT+QLWRD=?*/
        {
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)"+QLWRD: 1-512");

            break;
            }
    
        case AT_SET_REQ:      /* AT+QLWRD= */
        {

             if(atGetNumValue(pAtCmdReq->pParamList, 0, &readlen, 1, 512, 1) == AT_PARA_ERR)
                {
                    rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, CTIOT_EB_PARAMETER_VALUE_ERROR, NULL);
                    break;
                }
          
            ret = ctiot_funcv1_get_recvData(NULL, &datalen, &data);
            if(ret == CTIOT_EB_NO_RECV_DATA)
            {
                rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)"+QLWRD: 0");
            }
            else
            {                
                rspBuf = malloc(datalen*2 + 10);
                dataBuf = malloc(datalen*2 + 1);
                memset(rspBuf, 0, datalen*2 + 10);
                memset(dataBuf, 0, datalen*2 + 1);
                
                BOOL result = FALSE;
                result = atDataToHexString((UINT8*)dataBuf,data,datalen);
                if(result){ 
                    if(readlen<=datalen)
                    {
                        snprintf(rspBuf, datalen*2 + 6, "+QWLRD:%d,%d\r\n%s", readlen,datalen-readlen, dataBuf);
                     }
                    else
                    {
                        snprintf(rspBuf, datalen*2 + 6, "+QWLRD:%d,%d\r\n%s", readlen,0, dataBuf);
                    }
                    rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)rspBuf);
                }else{
                    ret = CTIOT_EB_OTHER;
                    rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, ret, NULL);
                }
                free(rspBuf);
                free(dataBuf);
                free(data);
            }
            break;
        }

        default:
        {
            rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, CTIOT_EE_OPERATOR_NOT_SUPPORTED, NULL);
            break;
        }
    }

    return rc;
}

CmsRetId  ctm2mQLWCONF(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    CHAR rspBuf[MAX_RSP_LEN] = {0};
    UINT8 typeStr[20] = {0};
    UINT8 endpointname[ENDPOINT_NAME_SIZE+1]={0};
    UINT8 setendpointname[ENDPOINT_NAME_SIZE+1]={0};
   
    uint32_t contextLifetime = 0;
    CHAR bindingmode = 0;
    UINT16 length = 0;

    ctiot_funcv1_get_ep(NULL, (CHAR*)endpointname);   

    switch (operaType)
    {
        case AT_SET_REQ:      /* AT+QLWCONF= */
        {            
            ret = atGetStrValue(pAtCmdReq->pParamList, 0, setendpointname, ENDPOINT_NAME_SIZE, &length , (CHAR *)NULL);
             if(ret == AT_PARA_OK){                
                 if(strncasecmp((const CHAR*)setendpointname, endpointname, strlen(endpointname)) == 0)
                 {
                    rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
                  }
                 else
                 {
                    rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, CME_INCORRECT_PARAM, NULL);
                 }
            }else{
                rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, CME_INCORRECT_PARAM, NULL);
            }           
            break;
        }

        case AT_READ_REQ:        /* AT+QLWCONF? */
        {
             snprintf(rspBuf, MAX_RSP_LEN, "+QLWCONF: %s", endpointname);
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)rspBuf);
            break;
        }
        
        case AT_TEST_REQ:        /* AT+QLWCONF=? */
        {
            
            snprintf(rspBuf, MAX_RSP_LEN, "+QLWCONF: %s", endpointname);
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)rspBuf);
            break;
        }

        default:
        {
            rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, CME_INCORRECT_PARAM, NULL);
            break;
        }
    }

    return rc;
}

CmsRetId  ctm2mQLWADDOBJ(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    CHAR rspBuf[MAX_RSP_LEN] = {0};
   
     INT32 sub = 0;
     INT32 insid = 0;
     INT32 resnum = 0;    
     UINT8 resid[20] = {0};
     UINT16 length=0;
     
    switch (operaType)
    {
        case AT_SET_REQ:      /* AT+QLWADDOBJ= */
        {        
            if(atGetNumValue(pAtCmdReq->pParamList, 0, &sub, CTM2MQLWADDOBJ_0_OBJ_DEF, CTM2MQLWADDOBJ_0_OBJ_DEF, CTM2MQLWADDOBJ_0_OBJ_DEF) == AT_PARA_ERR)
            {
                rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, CTIOT_EB_PARAMETER_VALUE_ERROR, NULL);
                break;
            }
            if(atGetNumValue(pAtCmdReq->pParamList, 1, &insid, CTM2MQLWADDOBJ_1_INS_DEF, CTM2MQLWADDOBJ_2_NUM_DEF, CTM2MQLWADDOBJ_1_INS_DEF) == AT_PARA_ERR)
            {
                rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, CTIOT_EB_PARAMETER_VALUE_ERROR, NULL);
                break;
            }
            if(atGetNumValue(pAtCmdReq->pParamList, 2, &resnum, CTM2MQLWADDOBJ_2_NUM_DEF, CTM2MQLWADDOBJ_2_NUM_DEF, CTM2MQLWADDOBJ_2_NUM_DEF) == AT_PARA_ERR)
            {
                rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, CTIOT_EB_PARAMETER_VALUE_ERROR, NULL);
                break;
            }

            if(atGetStrValue(pAtCmdReq->pParamList, 0, resid, 20,  &length, (CHAR *)NULL) != AT_PARA_ERR)            
            {
                rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, CTIOT_EB_PARAMETER_VALUE_ERROR, NULL);
                break;
            }
            
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
                  
            break;
        }

        case AT_READ_REQ:        /* AT+QLWADDOBJ? */
        {            
            rc = atcReply(reqHandle, AT_RC_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
        
        case AT_TEST_REQ:        /* AT+QLWADDOBJ=? */
        {           
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)"+QLWADDOBJ:<obj_id>,<ins_id>[,<res_num>,\"res_id\"]");
            break;
        }

        default:
        {
            rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, CME_INCORRECT_PARAM, NULL);
            break;
        }
    }

    return rc;
}


CmsRetId  ctm2mQLWDATASTATUS(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    AtCmdReqType operaType = (AtCmdReqType)(pAtCmdReq->operaType);
    CHAR rspBuf[MAX_RSP_LEN] = {0};
    UINT8 status=0,seqNum = 0;
    UINT8 regMode = 0;
    switch (operaType)
    {
        case AT_READ_REQ:              /* AT+QLWDATASTATUS? */
        {
            ctiot_funcv1_get_regswt_mode(NULL,(uint8_t*)&regMode);
            if(regMode == 3)//at+qrerswt=2 and has reset
            {
                rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, CME_OPERATION_NOT_SUPPORT, NULL);
                break;
            }

            ctiot_funcv1_get_data_status(NULL, &status, &seqNum);
            if(seqNum == 0)
                snprintf(rspBuf, MAX_RSP_LEN, "+QLWDATASTATUS: %d", 4);
            else
                snprintf(rspBuf, MAX_RSP_LEN, "+QLWDATASTATUS: %d", status);
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)rspBuf);
            break;
        }

        default:
        {
            rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, CME_INCORRECT_PARAM, NULL);
            break;
        }
    }

    return rc;
}


CmsRetId  ctm2mQLWCFG(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    CHAR rspBuf[MAX_RSP_LEN+100] = {0};
    UINT8 typeStr[20] = {0};

    INT32 lifeTime = 0;
    UINT16 length = 0;
    INT32 sendformat = 0;
    INT32 recvformat = 0;
    uint32_t contextLifetime=0;
    
    switch (operaType)
    {
        case AT_SET_REQ:      /* AT+QLWCFG= */
        {
            if(atGetStrValue(pAtCmdReq->pParamList, 0, typeStr, 20,  &length, (CHAR *)NULL) != AT_PARA_ERR)
            {
                if(strncasecmp((const CHAR*)typeStr, "dataformat", strlen("dataformat")) == 0)
                {
                    ret = atGetNumValue(pAtCmdReq->pParamList, 1, &sendformat, 1, 1, 1);                     
                    if(ret == AT_PARA_DEFAULT)
                    {
                        
                        snprintf(rspBuf, MAX_RSP_LEN, "+QLWCFG: \"dataformat\",%d,%d", 1,1);
                        rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)rspBuf);
                    }
                    else  if(ret == AT_PARA_OK)
                    {                      
                        ret = atGetNumValue(pAtCmdReq->pParamList, 2, &sendformat, 1, 1, 1);
                        if(ret != AT_PARA_ERR)
                        {                      
                            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
                        }
                        else
                        {
                            rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, CME_INCORRECT_PARAM, NULL);
                        }
                    }
                    else
                    {
                        rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, CME_INCORRECT_PARAM, NULL);
                    }                    
                }
                
                if(strncasecmp((const CHAR*)typeStr, "lifetime", strlen("lifetime")) == 0)
                {
                    ret = atGetNumValue(pAtCmdReq->pParamList, 1, &lifeTime, 0, 30*86400, 86400);
                    if(ret == AT_PARA_DEFAULT){
                        ctiot_funcv1_get_lifetime(NULL, &contextLifetime);
                        snprintf(rspBuf, MAX_RSP_LEN, "+QLWCFG: \"lifetime\",%d", contextLifetime);
                        rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)rspBuf);
                    }else if(ret == AT_PARA_OK){
                        ctiot_funcv1_set_lifetime(NULL, (UINT32)lifeTime);
                        rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
                    }
                }
                
                
            }
            break;
        }

        case AT_READ_REQ:        /* AT+QLWCFG? */
        {
            ctiot_funcv1_get_lifetime(NULL, &contextLifetime);
            snprintf(rspBuf, MAX_RSP_LEN, "+QLWCFG: \"dataformat\",1,1\r\n+QLWCFG:\"lifetime\",%d", contextLifetime);
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)rspBuf);
            break;
        }
        
        case AT_TEST_REQ:        /* AT+QLWCFG=? */
        {
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+QWLCFG: \"dataformat\",1,1\r\n+QWLCFG: \"lifetime\",0-2147483647");
            break;
        }

        default:
        {
            rc = atcReply(reqHandle, AT_RC_CTM2M_ERROR, CME_INCORRECT_PARAM, NULL);
            break;
        }
    }

    return rc;
}



CmsRetId  ctm2mQLWDEL(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32 operaType = (UINT32)pAtCmdReq->operaType;
    UINT16 ret = 0;
    CHAR rspBuf[MAX_RSP_LEN] = {0};
    UINT32 mode=0;

    switch (operaType)
    {         
        case AT_EXEC_REQ:   
        default:
        {
            rc = atcReply(reqHandle, AT_RC_OK, 0, NULL);
            break;
        }
    }

    return rc;
}



