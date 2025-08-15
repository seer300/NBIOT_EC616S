#include <at_util.h>

// AT+NEONBIOTCFG
CmsRetId  atNEONBIOTCFG(const AtCmdInputContext *pAtCmdReq)
{
	CmsRetId ret = CMS_FAIL;
    UINT32   atHandle = CMS_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_REF_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
	CHAR     reply[128] = {0};
	INT32 var1=-1,var2=-1,var3=-1,var4=-1;
    switch (operaType)
    {
        case AT_READ_REQ:
        {
        	sprintf((char*)reply, "+NEONBIOTCFG: %d,%d,%d,%d\r\n", mwGetAtChanConfigItemValue(pAtCmdReq->chanId, MID_WARE_AT_CHAN_ECPADDR_RPT_CFG), (mwGetAtChanConfigItemValue(pAtCmdReq->chanId, MID_WARE_AT_CHAN_TIME_ZONE_REP_CFG) == 0) ? 0 : 1, mwGetAtChanConfigItemValue(pAtCmdReq->chanId, MID_WARE_AT_CHAN_PSM_RPT_CFG), mwGetAtChanConfigItemValue(pAtCmdReq->chanId, MID_WARE_AT_CHAN_CSCON_RPT_CFG));
            ret = atcReply(atHandle, AT_RC_OK, CME_SUCC, (CHAR *)reply);
        	break;
        }
        case AT_TEST_REQ:
        {
        	ret = atcReply(atHandle, AT_RC_OK, CME_SUCC, "+NEONBIOTCFG: (0,1),(0,1),(0,1),(0,1)\r\n");
            break;
        }
        case AT_SET_REQ:    
        {
            if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &var1, 0, 1, -1)) != AT_PARA_ERR)
	        {
                if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &var2, 0, 1, -1)) != AT_PARA_ERR)
		        {
                    if((ret = atGetNumValue(pAtCmdReq->pParamList, 2, &var3, 0, 1, -1)) != AT_PARA_ERR)
			        {
                         if((ret = atGetNumValue(pAtCmdReq->pParamList, 3, &var4, 0, 1, -1)) != AT_PARA_ERR)
				        {
				        	if(var1 == 0 || var1 == 1 || var2 == 0 || var2 == 1 || var3 == 0 || var3 == 1 || var4 == 0 || var4 == 1)
				        	{
								ret = CMS_RET_SUCC;
								mwSetAndSaveAtChanConfigItemValue(pAtCmdReq->chanId, MID_WARE_AT_CHAN_ECPADDR_RPT_CFG, var1);
								mwSetAndSaveAtChanConfigItemValue(pAtCmdReq->chanId, MID_WARE_AT_CHAN_TIME_ZONE_REP_CFG, (var2 == 0) ? 0 : 3);
								mwSetAndSaveAtChanConfigItemValue(pAtCmdReq->chanId, MID_WARE_AT_CHAN_PSM_RPT_CFG, var3);
								mwSetAndSaveAtChanConfigItemValue(pAtCmdReq->chanId, MID_WARE_AT_CHAN_CSCON_RPT_CFG, var4);
							}
				        }   
			        }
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

