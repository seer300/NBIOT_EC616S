/******************************************************************************

*(C) Copyright 2018 EIGENCOMM International Ltd.

* All Rights Reserved

******************************************************************************
*  Filename: atec_tcpip.c
*
*  Description: Process packet switched service related AT commands
*
*  History:
*
*  Notes:
*
******************************************************************************/
#include <stdio.h>
#include "debug_trace.h"
#include "cmsis_os2.h"
#include "at_util.h"
#include "atec_bc26_tcpip.h"
#include "ec_tcpip_api.h"
#include "cmicomm.h"
#include "atec_bc26_tcpip_cnf_ind.h"
#include "ps_nm_if.h"
#include "def.h"
#include "inet.h"
#include "sockets.h"
#include "task.h"
#include "netmgr.h"
#include "at_sock_entity.h"
#include "debug_log.h"
#include "mw_config.h"
#include "mw_aon_info.h"
#include "cmidev.h"
#include "app_user_atcmd.h"
#define _DEFINE_AT_REQ_FUNCTION_LIST_

static AtSocketSendInfo *pSocketSendInfo = PNULL;

/**
  \fn          CmsRetId nmQIDNSCFG(const AtCmdInputContext *pAtCmdReq)
  \brief       Set/Get default DNS config
  \param[in]   pAtCmdReq
  \returns     CmsRetId
*/
CmsRetId  nmQIDNSCFG(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32              reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32     operaType = (UINT32)pAtCmdReq->operaType;
    MidWareDefaultDnsCfg    dnsCfg; //40 bytes
    NmNetIfDnsCfg dnsServer;
	UINT32 		contextID;

    memset(&dnsCfg, 0x00, sizeof(MidWareDefaultDnsCfg));
    memset(&dnsServer, 0x00, sizeof(NmNetIfDnsCfg));

    /*AT+QIDNSCFG=<dns_1>[,<dns_2>[,<dns_3>[,<dns_4>]]]*/
    switch (operaType)
    {
        case AT_SET_REQ:      /* AT+QIDNSCFG= */
        {
#ifdef FEATURE_BC260Y_AT_ENABLE            
       		if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &contextID, 0, 0, 0)) == AT_PARA_ERR)
#else
			if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &contextID, QIDNSCFG_0_MODE_MIN, QIDNSCFG_0_MODE_MAX, QIDNSCFG_0_MODE_DEF)) == AT_PARA_ERR)
#endif
			{
				ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_PARAM_ERROR), NULL);
				break;
        	}
        	if(pAtCmdReq->paramRealNum == 1)
        	{
				CHAR	*pRspStr = PNULL;
				CHAR	  tmpStr[ATEC_QIDNSCFG_GET_CNF_TMP_STR_LEN];
				UINT8   tmpIdx = 0;
				
				pRspStr = (CHAR *)OsaAllocZeroMemory(ATEC_QIDNSCFG_GET_CNF_STR_LEN);
				
				if (pRspStr == PNULL)
				{
					OsaDebugBegin(FALSE, ATEC_QIDNSCFG_GET_CNF_STR_LEN, 0, 0);
					OsaDebugEnd();
			
					ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_UE_FAIL), NULL);
				}
				else
				{
					mwGetDefaultDnsConfig(&dnsCfg);
					
				  //snprintf(pRspStr, ATEC_ECDNSCFG_GET_CNF_STR_LEN, "+ECDNSCFG: ");
		
				  /*ipv4 DNS*/
				  for (tmpIdx = 0; tmpIdx < MID_WARE_DEFAULT_DNS_NUM; tmpIdx++)
				  {
					  if (dnsCfg.ipv4Dns[tmpIdx][0] != 0)
					  {
						  if (strlen(pRspStr) == 0)
						  {
							  snprintf(pRspStr, ATEC_QIDNSCFG_GET_CNF_STR_LEN, "+QIDNSCFG: %d,\"%d.%d.%d.%d\"",contextID,
									   dnsCfg.ipv4Dns[tmpIdx][0], dnsCfg.ipv4Dns[tmpIdx][1], dnsCfg.ipv4Dns[tmpIdx][2], dnsCfg.ipv4Dns[tmpIdx][3]);
						  }
						  else
						  {
							  memset(tmpStr, 0x00, ATEC_QIDNSCFG_GET_CNF_TMP_STR_LEN);							 						  
							  snprintf(tmpStr, ATEC_QIDNSCFG_GET_CNF_TMP_STR_LEN, ",\"%d.%d.%d.%d\"",							  
									   dnsCfg.ipv4Dns[tmpIdx][0], dnsCfg.ipv4Dns[tmpIdx][1], dnsCfg.ipv4Dns[tmpIdx][2], dnsCfg.ipv4Dns[tmpIdx][3]);
		
							  strncat(pRspStr, tmpStr, ATEC_QIDNSCFG_GET_CNF_STR_LEN - strlen(pRspStr) - 1);
						  }
					  }
				  }
		
				  /*ipv6 DNS*/
				  for (tmpIdx = 0; tmpIdx < 2; tmpIdx++)
				  {
					  if (dnsCfg.ipv6Dns[tmpIdx][0] != 0 ||
						  dnsCfg.ipv6Dns[tmpIdx][1] != 0)
					  {
					    #ifdef FEATURE_BC260Y_AT_ENABLE  
                        if (strlen(pRspStr) == 0)
						  {
							  snprintf(pRspStr, ATEC_QIDNSCFG_GET_CNF_STR_LEN, "+QIDNSCFG: \"%02x%02x:%02x%02x::1\"",
									   dnsCfg.ipv6Dns[tmpIdx][0], dnsCfg.ipv6Dns[tmpIdx][1],dnsCfg.ipv6Dns[tmpIdx][14], dnsCfg.ipv6Dns[tmpIdx][15]);
						  }
						  else
						  {
							  memset(tmpStr, 0x00, ATEC_QIDNSCFG_GET_CNF_TMP_STR_LEN);
							  snprintf(tmpStr, ATEC_QIDNSCFG_GET_CNF_TMP_STR_LEN, ",\"%02x%02x:%02x%02x::%d\"",
									   dnsCfg.ipv6Dns[tmpIdx][0], dnsCfg.ipv6Dns[tmpIdx][1],dnsCfg.ipv6Dns[tmpIdx][14], dnsCfg.ipv6Dns[tmpIdx][15],tmpIdx+1);
		
							  strncat(pRspStr, tmpStr, ATEC_QIDNSCFG_GET_CNF_STR_LEN - strlen(pRspStr) - 1);
						  }


                        #else
						  if (strlen(pRspStr) == 0)
						  {
							  snprintf(pRspStr, ATEC_QIDNSCFG_GET_CNF_STR_LEN, "+QIDNSCFG: \"%02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x\"",
									   dnsCfg.ipv6Dns[tmpIdx][0], dnsCfg.ipv6Dns[tmpIdx][1], dnsCfg.ipv6Dns[tmpIdx][2], dnsCfg.ipv6Dns[tmpIdx][3],
									   dnsCfg.ipv6Dns[tmpIdx][4], dnsCfg.ipv6Dns[tmpIdx][5], dnsCfg.ipv6Dns[tmpIdx][6], dnsCfg.ipv6Dns[tmpIdx][7],
									   dnsCfg.ipv6Dns[tmpIdx][8], dnsCfg.ipv6Dns[tmpIdx][9], dnsCfg.ipv6Dns[tmpIdx][10], dnsCfg.ipv6Dns[tmpIdx][11],
									   dnsCfg.ipv6Dns[tmpIdx][12], dnsCfg.ipv6Dns[tmpIdx][13], dnsCfg.ipv6Dns[tmpIdx][14], dnsCfg.ipv6Dns[tmpIdx][15]);
						  }
						  else
						  {
							  memset(tmpStr, 0x00, ATEC_QIDNSCFG_GET_CNF_TMP_STR_LEN);
							  snprintf(tmpStr, ATEC_QIDNSCFG_GET_CNF_TMP_STR_LEN, ",\"%02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x\"",
									   dnsCfg.ipv6Dns[tmpIdx][0], dnsCfg.ipv6Dns[tmpIdx][1], dnsCfg.ipv6Dns[tmpIdx][2], dnsCfg.ipv6Dns[tmpIdx][3],
									   dnsCfg.ipv6Dns[tmpIdx][4], dnsCfg.ipv6Dns[tmpIdx][5], dnsCfg.ipv6Dns[tmpIdx][6], dnsCfg.ipv6Dns[tmpIdx][7],
									   dnsCfg.ipv6Dns[tmpIdx][8], dnsCfg.ipv6Dns[tmpIdx][9], dnsCfg.ipv6Dns[tmpIdx][10], dnsCfg.ipv6Dns[tmpIdx][11],
									   dnsCfg.ipv6Dns[tmpIdx][12], dnsCfg.ipv6Dns[tmpIdx][13], dnsCfg.ipv6Dns[tmpIdx][14], dnsCfg.ipv6Dns[tmpIdx][15]);
		
							  strncat(pRspStr, tmpStr, ATEC_QIDNSCFG_GET_CNF_STR_LEN - strlen(pRspStr) - 1);
						  }
		                #endif
					  }
				  }
				  if (strlen(pRspStr) == 0)
				  {
					  snprintf(pRspStr, ATEC_QIDNSCFG_GET_CNF_STR_LEN, "+QIDNSCFG: %d,\"\",\"\",\"\",\"\"",contextID);
				  }
				  
				  ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, pRspStr);
		
				  OsaFreeMemory(&pRspStr);
				}
        	}
        	else
        	{
				ip_addr_t   ipAddr; //20 bytes
            	UINT8   strDnsTemp[QIDNSCFG_DNS_STR_MAX_LEN + 1] = {0};    //64 bytes
            	UINT8   paraIdx = 1, validIpv4DnsNum = 0, validIpv6DnsNum = 0;
            	UINT16  ipv6U16 = 0;
            	BOOL    validDns = TRUE;
            	UINT16 len = 0;				
                
                mwGetDefaultDnsConfig(&dnsCfg);
                
	            while (paraIdx < QIDNSCFG_DNS_NUM &&
	                   paraIdx < pAtCmdReq->paramRealNum)
	           {
	                memset(strDnsTemp, 0x00, QIDNSCFG_DNS_STR_MAX_LEN + 1);
	                if((ret = atGetStrValue(pAtCmdReq->pParamList, paraIdx, strDnsTemp, QIDNSCFG_DNS_STR_MAX_LEN+1, &len, QIDNSCFG_DNS_STR_DEF)) == AT_PARA_OK)
	                {
	                    memset(&ipAddr, 0x00, sizeof(ip_addr_t));

                     //   user_printf("para len=%d:paraIdx=%d:strDnsTemp=%s\n",len,paraIdx,strDnsTemp);
                        
	                    if (len != 0)
	                    {
	                        if(ipaddr_aton((CHAR* )strDnsTemp, &ipAddr) == TRUE)
	                        {
	                            if (ipAddr.type == IPADDR_TYPE_V4)
	                            {
	                                if (ip4_addr_isany(&(ipAddr.u_addr.ip4)))
	                                {
	                                    ECOMM_TRACE(UNILOG_ATCMD_PARSER, nmECDNSCFG_ipv4_any, P_WARNING, 1,
	                                            "AT CMD, invalid ipv4 addr: 0x%x, in ECDNSCFG", ipAddr.u_addr.ip4.addr);
	                                    validDns = FALSE;
	                                    break;
	                                }

	                                if (validIpv4DnsNum >= MID_WARE_DEFAULT_DNS_NUM)
	                                {
	                                    OsaDebugBegin(FALSE, validIpv4DnsNum, 0, 0);
	                                    OsaDebugEnd();
	                                    validIpv4DnsNum = MID_WARE_DEFAULT_DNS_NUM - 1;
	                                }

	                                dnsCfg.ipv4Dns[validIpv4DnsNum][0] = ip4_addr1(&(ipAddr.u_addr.ip4));
	                                dnsCfg.ipv4Dns[validIpv4DnsNum][1] = ip4_addr2(&(ipAddr.u_addr.ip4));
	                                dnsCfg.ipv4Dns[validIpv4DnsNum][2] = ip4_addr3(&(ipAddr.u_addr.ip4));
	                                dnsCfg.ipv4Dns[validIpv4DnsNum][3] = ip4_addr4(&(ipAddr.u_addr.ip4));

	                                //whether the same as the first one
	                                if (validIpv4DnsNum > 0)
	                                {
	                                    if (memcmp(dnsCfg.ipv4Dns[0], dnsCfg.ipv4Dns[validIpv4DnsNum], MID_WARE_IPV4_ADDR_LEN) != 0)
	                                    {
	                                        validIpv4DnsNum++;
	                                    }
	                                    else
	                                    {
	                                        //just the duplicate, clear it
	                                        memset(dnsCfg.ipv4Dns[validIpv4DnsNum], 0x00, MID_WARE_IPV4_ADDR_LEN);
	                                    }
	                                }
	                                else
	                                {
	                                    validIpv4DnsNum++;
	                                }
	                            }
	                            else if (ipAddr.type == IPADDR_TYPE_V6)
	                            {
	                                if (ip6_addr_isany(&(ipAddr.u_addr.ip6)))
	                                {
	                                    ECOMM_TRACE(UNILOG_ATCMD_PARSER, nmECDNSCFG_ipv6_any, P_WARNING, 4,
	                                            "AT CMD, invalid ipv6 addr: 0x%x, 0x%x, 0x%x, 0x%x, in ECDNSCFG",
	                                            ipAddr.u_addr.ip6.addr[0], ipAddr.u_addr.ip6.addr[1], ipAddr.u_addr.ip6.addr[2], ipAddr.u_addr.ip6.addr[3]);
	                                    validDns = FALSE;
	                                    break;
	                                }

	                                if (validIpv6DnsNum >= MID_WARE_DEFAULT_DNS_NUM)
	                                {
	                                    OsaDebugBegin(FALSE, validIpv6DnsNum, 0, 0);
	                                    OsaDebugEnd();
	                                    validIpv6DnsNum = MID_WARE_DEFAULT_DNS_NUM - 1;
	                                }

	                                ipv6U16 = IP6_ADDR_BLOCK1(&(ipAddr.u_addr.ip6));
	                                dnsCfg.ipv6Dns[validIpv6DnsNum][0] = (UINT8)((ipv6U16 >> 8)&0xFF);
	                                dnsCfg.ipv6Dns[validIpv6DnsNum][1] = (UINT8)(ipv6U16 & 0xFF);
	                                ipv6U16 = IP6_ADDR_BLOCK2(&(ipAddr.u_addr.ip6));
	                                dnsCfg.ipv6Dns[validIpv6DnsNum][2] = (UINT8)((ipv6U16 >> 8)&0xFF);
	                                dnsCfg.ipv6Dns[validIpv6DnsNum][3] = (UINT8)(ipv6U16 & 0xFF);
	                                ipv6U16 = IP6_ADDR_BLOCK3(&(ipAddr.u_addr.ip6));
	                                dnsCfg.ipv6Dns[validIpv6DnsNum][4] = (UINT8)((ipv6U16 >> 8)&0xFF);
	                                dnsCfg.ipv6Dns[validIpv6DnsNum][5] = (UINT8)(ipv6U16 & 0xFF);
	                                ipv6U16 = IP6_ADDR_BLOCK4(&(ipAddr.u_addr.ip6));
	                                dnsCfg.ipv6Dns[validIpv6DnsNum][6] = (UINT8)((ipv6U16 >> 8)&0xFF);
	                                dnsCfg.ipv6Dns[validIpv6DnsNum][7] = (UINT8)(ipv6U16 & 0xFF);
	                                ipv6U16 = IP6_ADDR_BLOCK5(&(ipAddr.u_addr.ip6));
	                                dnsCfg.ipv6Dns[validIpv6DnsNum][8] = (UINT8)((ipv6U16 >> 8)&0xFF);
	                                dnsCfg.ipv6Dns[validIpv6DnsNum][9] = (UINT8)(ipv6U16 & 0xFF);
	                                ipv6U16 = IP6_ADDR_BLOCK6(&(ipAddr.u_addr.ip6));
	                                dnsCfg.ipv6Dns[validIpv6DnsNum][10] = (UINT8)((ipv6U16 >> 8)&0xFF);
	                                dnsCfg.ipv6Dns[validIpv6DnsNum][11] = (UINT8)(ipv6U16 & 0xFF);
	                                ipv6U16 = IP6_ADDR_BLOCK7(&(ipAddr.u_addr.ip6));
	                                dnsCfg.ipv6Dns[validIpv6DnsNum][12] = (UINT8)((ipv6U16 >> 8)&0xFF);
	                                dnsCfg.ipv6Dns[validIpv6DnsNum][13] = (UINT8)(ipv6U16 & 0xFF);
	                                ipv6U16 = IP6_ADDR_BLOCK8(&(ipAddr.u_addr.ip6));
	                                dnsCfg.ipv6Dns[validIpv6DnsNum][14] = (UINT8)((ipv6U16 >> 8)&0xFF);
	                                dnsCfg.ipv6Dns[validIpv6DnsNum][15] = (UINT8)(ipv6U16 & 0xFF);

	                                //whether the same as the first one
	                                if (validIpv6DnsNum > 0)
	                                {
	                                    if (memcmp(dnsCfg.ipv6Dns[0], dnsCfg.ipv6Dns[validIpv6DnsNum], MID_WARE_IPV6_ADDR_LEN) != 0)
	                                    {
	                                        validIpv6DnsNum++;
	                                    }
	                                    else
	                                    {
	                                        //duplicated, clear it
	                                        memset(dnsCfg.ipv6Dns[validIpv6DnsNum], 0x00, MID_WARE_IPV6_ADDR_LEN);
	                                    }
	                                }
	                                else
	                                {
	                                    validIpv6DnsNum++;
	                                }
	                            }
	                            else
	                            {
	                                ECOMM_TRACE(UNILOG_ATCMD_PARSER, nmECDNSCFG_invalid_type, P_WARNING, 1,
	                                        "AT CMD, invalid addr type: %d, in ECDNSCFG", ipAddr.type);
	                                validDns = FALSE;
	                                break;
	                            }
	                        }
	                    }
	                    else
	                    {
	                        ECOMM_TRACE(UNILOG_ATCMD_PARSER, nmECDNSCFG_invalid_ip, P_WARNING, 0,
	                                     "AT CMD, empty DNS, in ECDNSCFG");                          
	                        continue;
	                    }
	                }
                    else
                   {
                        validDns = FALSE;
                        break;
                    }
	                paraIdx++;
	            }
                
	            if (validDns) //save into NVM
	            {
	                
	                mwSetAndSaveDefaultDnsConfig(&dnsCfg);                    
	                ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
	            }
	            else
	            {
	                ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_INCORRECT_PARAM), NULL);
	            }
        	}

            break;
        }
        case AT_TEST_REQ:
        {
        
#ifdef FEATURE_BC260Y_AT_ENABLE
            ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+QIDNSCFG: (0-11),<pridnsaddr>,<secdnsaddr>");
#else
			ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+QIDNSCFG:(1-3),<pridnsaddr>,<secdnsaddr>");
#endif
            break;
        }		
        case AT_READ_REQ:     /* AT+ECDNSCFG? */
        default:
        {
            ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_OPERATION_NOT_SUPPORT), NULL);
            break;
        }
    }
    return ret;
}


/**
  \fn          CmsRetId nmNPING(const AtCmdInputContext *pAtCmdReq)
  \brief       AT+NPING CMD codes
  \param[in]   pAtCmdReq
  \returns     CmsRetId
*/
CmsRetId  nmQPING(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    UINT16   ipAddrLen = 0;
    INT32   size = QPING_4_PAYLOAD_DEF;
    INT32   timeout = QPING_2_TIMEOUT_DEF;
    BOOL    validparam = FALSE;
    UINT8 pingTarget[QPING_1_STR_MAX_LEN + 1] = {0};
    INT32   dec=0;
    INT32   count = 0;

    switch (operaType)
    {
        case AT_TEST_REQ:    /* AT+QPING=? */
        {
/******kt change bug for bc260y 2022-9-15********start****/
#ifdef FEATURE_BC260Y_AT_ENABLE        
            ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+QPING: (0-11),<host>,(1-255),(1-10),(32-1500)");
#else
			ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+QPING:(1-3),(\"IP ADDR\\URL\"),(1-255),(1-10),(32-200)");
#endif
/******kt change bug for bc260y 2022-9-15********end****/

            break;
        }

        case AT_SET_REQ:      /* AT+QPING= */
        {            
            /* AT+QPING=<contextID>,"<host>"[,<time_out>[,<ping_num>[,<ping_size>]]] */
            /*
             * first param is MIX type (could: dec/string)
            */
#ifdef FEATURE_BC260Y_AT_ENABLE              
            if ((atGetNumValue(pAtCmdReq->pParamList, 0, &dec,
                    0, 0, 0)) != AT_PARA_OK)  
#else
			if ((atGetNumValue(pAtCmdReq->pParamList, 0, &dec,
					QPING_0_DEC_MIN, QPING_0_DEC_MAX, QPING_0_DEC_MIN)) != AT_PARA_OK)	
#endif
                {
                    return atcReply(reqHandle, AT_RC_SOCKET_ERROR, CME_SOCK_MGR_ERROR_PARAM_ERROR_BC26, NULL);
                }           
            else
            {
                if ((atGetStrValue(pAtCmdReq->pParamList, 1, pingTarget,
                                   QPING_1_STR_MAX_LEN+1, &ipAddrLen, QPING_1_STR_DEF)) == AT_PARA_OK)
                {

                   if ((atGetNumValue(pAtCmdReq->pParamList, 2, &timeout,
                                               QPING_2_TIMEOUT_MIN, QPING_2_TIMEOUT_MAX, QPING_2_TIMEOUT_DEF)) != AT_PARA_ERR)
                    {
                
                    if ((atGetNumValue(pAtCmdReq->pParamList, 3, &count,
                                       QPING_3_COUNT_MIN, QPING_3_COUNT_MAX, QPING_3_COUNT_DEF)) != AT_PARA_ERR)
                    {
                        if ((atGetNumValue(pAtCmdReq->pParamList, 4, &size,
                                           QPING_4_PAYLOAD_MIN, QPING_4_PAYLOAD_MAX, QPING_4_PAYLOAD_DEF)) != AT_PARA_ERR)
                        {                    
                                
                            
                            validparam = true;                           
                            ret = psStartPing(reqHandle, pingTarget, ipAddrLen, count, size, timeout*1000, FALSE);                            

                            if (ret == CMS_RET_SUCC)
                            {
                                ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
                            }
                            else
                            {
                                ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, CME_SOCK_MGR_ERROR_UNKNOWN_BC26, NULL);
                        
                            }
                        }
                      }
                    }
                }

                if (!validparam)
                {
                    ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, CME_SOCK_MGR_ERROR_PARAM_ERROR, NULL);
                }
            }
            break;
        }

        case AT_READ_REQ:           /* AT+QPING?  */
        default:
        {
            OsaDebugBegin(FALSE, operaType, 0, 0);
            OsaDebugEnd();

            ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_OPERATION_NOT_SUPPORT), NULL);
            break;
        }
    }

    return ret;
}


//kt add

bool ip_flag = 0;
UINT8 skt_ipaddr_back[5][125] = {0};

CmsRetId  nmQIOPEN(const AtCmdInputContext *pAtCmdReq)
{
	CmsRetId ret = CMS_FAIL;
	UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
	UINT32	 operaType = (UINT32)pAtCmdReq->operaType;
	UINT16	 ipAddrLen = 0;
	INT32 	value;
    AtecSktCreateReq *sktCreateReq;	
    AtecSktConnectReq *sktConnectReq;		
    AtecSktBindReq *sktBindReq;
    UINT8 type = SOCK_STREAM;
    UINT8 protocol = IPPROTO_IP;
    UINT8 ipaddr[125] = {0};	
    UINT8 iptype[10] = {0};
	INT16 	iptypeLen = 0;	
	INT32 	contextID = 0;
	INT32 	connectID	 = 0;	
	INT32 	remote_port = 0;
	INT32 	local_port = 0;
	INT32 	access_mode = 0;	
	INT32 	protocol_type = 0;
	AtecSktCnf sktCnf;
    memset(&sktCnf, 0, sizeof(AtecSktCnf));
	switch (operaType)
	{
		case AT_TEST_REQ:  		/*AT+QIOPEN=?*/
		{
#ifdef FEATURE_BC260Y_AT_ENABLE
			ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+QIOPEN: (0-11),(0-4),\"TCP\/UDP\",<host>,<remote_port>,<local_port>,(0-1)");
#else
			ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+QIOPEN:(1-3),(0-4),\"TCP\/UDP\",\"IP_address\",(1-65535),(0),(1),(0,1)");
#endif
			break;
		}
        case AT_SET_REQ:      /* AT+QIOPEN= */
        {
#ifdef FEATURE_BC260Y_AT_ENABLE
            if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &value, QIOPENY_0_MODE_MIN, QIOPENY_0_MODE_MAX, QIOPENY_0_MODE_DEF)) == AT_PARA_ERR)
#else
			if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &value, QIOPEN_0_MODE_MIN, QIOPEN_0_MODE_MAX, QIOPEN_0_MODE_DEF)) == AT_PARA_ERR)
#endif
            {
                ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_PARAM_ERROR), NULL);
                break;

			}	
            contextID = value;
			if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &value, QIOPEN_1_MODE_MIN, QIOPEN_1_MODE_MAX, QIOPEN_1_MODE_DEF)) == AT_PARA_ERR)
			{
                ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_PARAM_ERROR), NULL);				
                break;
			}
			connectID = value;
			if((ret = atGetStrValue(pAtCmdReq->pParamList, 2, iptype, QIOPEN_2_STR_MAX_LEN, &iptypeLen, QIOPEN_2_STR_DEF)) ==AT_PARA_ERR)
			{
			    ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_PARAM_ERROR), NULL);				
                break;
			}
			
			if (strcasecmp((const CHAR*)iptype, "TCP") == 0)
			{
				type = SOCK_STREAM;
				protocol = IPPROTO_TCP;
			}
			else if(strcasecmp((const CHAR*)iptype, "UDP") == 0)
			{
				type = SOCK_DGRAM;
				protocol = IPPROTO_UDP;
			}
			if((ret = atGetStrValue(pAtCmdReq->pParamList, 3, ipaddr, QIOPEN_3_STR_MAX_LEN, &ipAddrLen, QIOPEN_3_STR__DEF)) == AT_PARA_ERR)
			{
			   	ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_PARAM_ERROR), NULL);				
                break;
			}
			if((ret = atGetNumValue(pAtCmdReq->pParamList, 4, &value, QIOPEN_4_MODE_MIN, QIOPEN_4_MODE_MAX, QIOPEN_4_MODE_DEF)) == AT_PARA_ERR)
			{
                ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_PARAM_ERROR), NULL);				
                break;			
			}
			remote_port = value;
			if((ret = atGetNumValue(pAtCmdReq->pParamList, 5, &value, QIOPEN_5_MODE_MIN, QIOPEN_5_MODE_MAX, QIOPEN_5_MODE_DEF)) == AT_PARA_ERR)
			{
                ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_PARAM_ERROR), NULL);				
                break;
			}
			local_port = value;
			
			if((ret = atGetNumValue(pAtCmdReq->pParamList, 6, &value, QIOPEN_6_MODE_MIN, QIOPEN_6_MODE_MAX, QIOPEN_6_MODE_DEF)) == AT_PARA_ERR)
			{
                ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_PARAM_ERROR), NULL);				
                break;				
			}
			access_mode =value;
			if((ret = atGetNumValue(pAtCmdReq->pParamList, 7, &value, QIOPEN_7_MODE_MIN, QIOPEN_7_MODE_MAX, QIOPEN_7_MODE_DEF)) == AT_PARA_ERR)
			{
                ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_PARAM_ERROR), NULL);				
                break;
			}

			protocol_type = value;
			if(protocol_type == 0)
			{
				protocol_type = AF_INET;
			}
			else
			{
				protocol_type = AF_INET6;
			}	

			sktCnf.cnfBody.errCode = connectID;
			CmsSockMgrContext* sockMgrContext = cmsSockMgrGetContextList();
			if(sockMgrContext != NULL)
			{
				while(sockMgrContext != NULL)
				{
					if(sockMgrContext->sockId == connectID)
					{
						ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_PARAM_ERROR), NULL); 
                		return 0;				
					}
					sockMgrContext = sockMgrContext->next;
				}
			}	
			/*
			sockMgrContext = cmsSockMgrGetContextList();
			if(sockMgrContext != NULL)
			{
				while(sockMgrContext != NULL)
				{
					if(sockMgrContext->localPort == local_port && local_port != 0 )
					{
						ret = atcReply(reqHandle, AT_RC_CONTINUE,ATC_SUCC_CODE , (CHAR *)"\r\nOK\r\n"); 
						applSendCmsCnf(reqHandle, APPL_RET_FAIL, APPL_SOCKET, APPL_SOCKET_CONNECT_CNF, sizeof(AtecSktCnf), &sktCnf);
                		return 0;							
					}
					sockMgrContext = sockMgrContext->next;
				}
			}
*/
			if(ret != AT_PARA_ERR)
			{
				ret = atcReply(reqHandle, AT_RC_CONTINUE,ATC_SUCC_CODE , (CHAR *)"\r\nOK\r\n");	
				//ret = atcReply(reqHandle, AT_RC_OK,ATC_SUCC_CODE , NULL);		
			}

			sktCreateReq = (AtecSktCreateReq *)malloc(sizeof(AtecSktCreateReq));
			if(sktCreateReq)
            {
                sktCreateReq->domain = protocol_type;
				sktCreateReq->connectID = connectID;
                sktCreateReq->type = type;
                sktCreateReq->protocol = protocol;
                sktCreateReq->reqSource = reqHandle;
                sktCreateReq->eventCallback = (void *)atSktEventCallback;
            }
            else
            {                
            	//ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_NO_MEMORY), NULL);            	
				applSendCmsCnf(reqHandle, APPL_RET_FAIL, APPL_SOCKET, APPL_SOCKET_CREATE_CNF, sizeof(AtecSktCnf), &sktCnf);
                break;
            }

			

			sktBindReq = (AtecSktBindReq *)malloc(sizeof(AtecSktBindReq));
            if(sktBindReq)
            {
                ip_addr_set_zero(&sktBindReq->localAddr);
                sktBindReq->localPort = local_port;
                sktBindReq->fd = connectID;
                sktBindReq->reqSource = reqHandle;
            }
            else
            {
               ECOMM_TRACE(UNILOG_ATCMD_SOCK, nmSKTBIND_3, P_WARNING, 0, "send fail,malloc buffer fail");
               //ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_NO_MEMORY), NULL);               
			   applSendCmsCnf(reqHandle, APPL_RET_FAIL, APPL_SOCKET, APPL_SOCKET_CREATE_CNF, sizeof(AtecSktCnf), &sktCnf);
               break;
            }


			//socket conncet
			sktConnectReq = (AtecSktConnectReq *)malloc(sizeof(AtecSktConnectReq));
            if(sktConnectReq)
            {
            	//kt add
            	memset(skt_ipaddr_back[connectID],0,sizeof(skt_ipaddr_back[connectID]));
            	memcpy(skt_ipaddr_back[connectID],ipaddr,sizeof(ipaddr));
                if(ipaddr_aton((const char*)ipaddr, &sktConnectReq->remoteAddr) == 0)
                {
                	ip_flag = 1;
					#if 0
                    free(sktConnectReq);
                    //ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_PARAM_ERROR), NULL);                    
					applSendCmsCnf(reqHandle, APPL_RET_FAIL, APPL_SOCKET, APPL_SOCKET_CREATE_CNF, sizeof(AtecSktCnf), &sktCnf);
					INT32 result;
					result = cmsSockMgrCloseSocket(connectID);
					if(result == CME_SUCC)
					{
						cmsSockMgrRemoveContextById(connectID);
					}
                    break;
                	#endif					
                }				
				
                sktConnectReq->remotePort = remote_port;
                sktConnectReq->fd = connectID;
                if (IP_IS_V4(&sktConnectReq->remoteAddr))
                {
                    ECOMM_TRACE(UNILOG_ATCMD_SOCK, nmSKTCONNECT_1, P_INFO, 4,
                        "%d.%d.%d.%d",
                        ip4_addr1_16(&(sktConnectReq->remoteAddr.u_addr.ip4)),
                        ip4_addr2_16(&(sktConnectReq->remoteAddr.u_addr.ip4)),
                        ip4_addr3_16(&(sktConnectReq->remoteAddr.u_addr.ip4)),
                        ip4_addr4_16(&(sktConnectReq->remoteAddr.u_addr.ip4)));

                 }
                 else
                 {
                        ECOMM_TRACE(UNILOG_ATCMD_SOCK, nmSKTCONNECT_2, P_INFO, 8,
                            "%" X16_F ":%" X16_F ":%" X16_F ":%" X16_F ":%" X16_F ":%" X16_F ":%" X16_F ":%" X16_F,
                            IP6_ADDR_BLOCK1(ip_2_ip6(&sktConnectReq->remoteAddr)),
                            IP6_ADDR_BLOCK2(ip_2_ip6(&sktConnectReq->remoteAddr)),
                            IP6_ADDR_BLOCK3(ip_2_ip6(&sktConnectReq->remoteAddr)),
                            IP6_ADDR_BLOCK4(ip_2_ip6(&sktConnectReq->remoteAddr)),
                            IP6_ADDR_BLOCK5(ip_2_ip6(&sktConnectReq->remoteAddr)),
                            IP6_ADDR_BLOCK6(ip_2_ip6(&sktConnectReq->remoteAddr)),
                            IP6_ADDR_BLOCK7(ip_2_ip6(&sktConnectReq->remoteAddr)),
                            IP6_ADDR_BLOCK8(ip_2_ip6(&sktConnectReq->remoteAddr)));
                 }
            }
            else
            {
               ECOMM_TRACE(UNILOG_ATCMD_SOCK, nmSKTCONNECT_3, P_WARNING, 0, "send fail,malloc buffer fail");
               //ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_NO_MEMORY), NULL);               
			   applSendCmsCnf(reqHandle, APPL_RET_FAIL, APPL_SOCKET, APPL_SOCKET_CREATE_CNF, sizeof(AtecSktCnf), &sktCnf);
               break;
            }

			// socket create
			if(cmsSockMgrSendAsyncRequest(ATECSKTREQ_CREATE, (void *)sktCreateReq, SOCK_SOURCE_ATSKT) != SOCK_MGR_ACTION_OK)
            {
                free(sktCreateReq);
                //ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_SEND_REQUEST_FAIL), NULL);		                
				applSendCmsCnf(reqHandle, APPL_RET_FAIL, APPL_SOCKET, APPL_SOCKET_CREATE_CNF, sizeof(AtecSktCnf), &sktCnf);
                break;
            }
			//socket bind
            if(cmsSockMgrSendAsyncRequest(ATECSKTREQ_BIND, (void *)sktBindReq, SOCK_SOURCE_ATSKT) != SOCK_MGR_ACTION_OK)
            {
                free(sktBindReq);
                //ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_SEND_REQUEST_FAIL), NULL);                
				applSendCmsCnf(reqHandle, APPL_RET_FAIL, APPL_SOCKET, APPL_SOCKET_CREATE_CNF, sizeof(AtecSktCnf), &sktCnf);
                break;
            }

			//socket connect
            sktConnectReq->reqSource = reqHandle;
            if(cmsSockMgrSendAsyncRequest(ATECSKTREQ_CONNECT, (void *)sktConnectReq, SOCK_SOURCE_ATSKT) != SOCK_MGR_ACTION_OK)
            {
                free(sktConnectReq);				
                //ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_SEND_REQUEST_FAIL), NULL);	                
				applSendCmsCnf(reqHandle, APPL_RET_FAIL, APPL_SOCKET, APPL_SOCKET_CREATE_CNF, sizeof(AtecSktCnf), &sktCnf);
                break;
            }								
        	break;
        }
		default:
		{
            ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_OPERATION_NOT_SUPPORT), NULL);
            break;
		}
	}
	return 0;
}
CmsRetId  nmQICLOSE(const AtCmdInputContext *pAtCmdReq)
{
	CmsRetId ret = CMS_FAIL;
	UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
	UINT32	 operaType = (UINT32)pAtCmdReq->operaType;	
    INT32 fd;
    AtecSktDeleteReq *sktDeleteReq;

	switch (operaType)
	{
		case AT_TEST_REQ:    /* AT+QICLOSE=?*/
		{
			ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+QICLOSE: (0-4)");
			break;
		}
        case AT_SET_REQ:         /* AT+QICLOSE=*/
        {

            if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &fd, QICLOSE_0_MODE_MIN, QICLOSE_0_MODE_MAX, QICLOSE_0_MODE_DEF)) == AT_PARA_ERR)
            {
                ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_PARAM_ERROR), NULL);				
                break;
            }
            sktDeleteReq = (AtecSktDeleteReq *)malloc(sizeof(AtecSktDeleteReq));
            if(sktDeleteReq) {
                sktDeleteReq->fd = fd;
                sktDeleteReq->reqSource = reqHandle;
            }else {
               ECOMM_TRACE(UNILOG_ATCMD_SOCK, nmSKTDELETE_1, P_WARNING, 0, "send fail,malloc buffer fail");
               ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_NO_MEMORY), NULL);
               break;
            }
            if(cmsSockMgrSendAsyncRequest(ATECSKTREQ_DELETE, (void *)sktDeleteReq, SOCK_SOURCE_ATSKT) != SOCK_MGR_ACTION_OK)
            {
                free(sktDeleteReq);
                ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_SEND_REQUEST_FAIL), NULL);
                break;
            }
            break;
        }
        case AT_READ_REQ:         	/* AT+QICLOSE?/
        default:         			/* AT+QICLOSE*/
        {
            ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_OPERATION_NOT_SUPPORT), NULL);
            break;
        }

	}
	return ret;
}
CmsRetId  nmQISTATE(const AtCmdInputContext *pAtCmdReq)
{
	CmsRetId ret = CMS_FAIL;
	UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
	UINT32	 operaType = (UINT32)pAtCmdReq->operaType;	
	UINT32 query_type;
	UINT32 contextID;
    AtecSktStatusReq *sktStatusReq;
	switch (operaType)
	{
		case AT_TEST_REQ:    /* AT+QISTATE=?*/
		{
#ifdef FEATURE_BC260Y_AT_ENABLE		
			ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE,(CHAR *)"+QISTATE: (0,1),(0-4)");
#else
			ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, 0);
#endif
			break;
		}
	    case AT_SET_REQ:         /* AT+QISTATE=*/
	    {
			if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &query_type, QISTATE_0_MODE_MIN, QISTATE_0_MODE_MAX, QISTATE_0_MODE_DEF)) == AT_PARA_ERR)
			{
				ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_PARAM_ERROR), NULL);				
				break;
			}
			if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &contextID, QISTATE_1_MODE_MIN, QISTATE_1_MODE_MAX, QISTATE_1_MODE_DEF)) == AT_PARA_ERR)
			{
				ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_PARAM_ERROR), NULL);				
				break;
			}
#ifdef FEATURE_BC260Y_AT_ENABLE
			if(query_type == 0 && contextID !=0)

#else
			if(query_type == 0 && contextID !=1)
#endif
			{
				ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE,NULL);
				break;				
			}
			sktStatusReq = (AtecSktStatusReq *)malloc(sizeof(AtecSktStatusReq));
            if(sktStatusReq)
            {
            	sktStatusReq->query_type =query_type;
                sktStatusReq->fd = contextID;
                sktStatusReq->reqSource = reqHandle;
            }
            else
            {
               ECOMM_TRACE(UNILOG_ATCMD_SOCK, nmSKTSTATUS_1, P_WARNING, 0, "send fail,malloc buffer fail");
               ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_NO_MEMORY), NULL);			   
               break;
            }

            if(cmsSockMgrSendAsyncRequest(ATECSKTREQ_STATUS, (void *)sktStatusReq, SOCK_SOURCE_ATSKT) != SOCK_MGR_ACTION_OK)
            {
                free(sktStatusReq);
                ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_SEND_REQUEST_FAIL), NULL);
                break;
            }
			break;
	    }
		case AT_READ_REQ:
		{
			sktStatusReq = (AtecSktStatusReq *)malloc(sizeof(AtecSktStatusReq));
            if(sktStatusReq)
            {
            	sktStatusReq->query_type =0;
                sktStatusReq->reqSource = reqHandle;
            }
            else
            {
               ECOMM_TRACE(UNILOG_ATCMD_SOCK, nmSKTSTATUS_1, P_WARNING, 0, "send fail,malloc buffer fail");
			   ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_NO_MEMORY), NULL);
               break;
            }

            if(cmsSockMgrSendAsyncRequest(ATECSKTREQ_STATUS, (void *)sktStatusReq, SOCK_SOURCE_ATSKT) != SOCK_MGR_ACTION_OK)
            {
                free(sktStatusReq);
                ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_SEND_REQUEST_FAIL), NULL);
                break;
            }
			break;
		}
	    default:         			/* AT+QISTATE*/
		{
	    	ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_OPERATION_NOT_SUPPORT), NULL);
	    	break;
	    }
	}
	
    return 0;
}
CmsRetId  nmQISEND(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    INT32 fd;
    INT32 dataLen = -1;
    INT32 dataRai = ATEC_SKT_DATA_RAI_NO_INFO;
    BOOL dataExcept = FALSE;
    INT32 value;
	//******kt change bug for bc260y 2022-10-8********start****/				
	#ifdef FEATURE_BC260Y_AT_ENABLE
	UINT8 sendMsg[1024+3] = {0};
	#else
	UINT8 sendMsg[1024+1] = {0};
	#endif
	//******kt change bug for bc260y 2022-10-8********end****/
	INT16  msgLen = 0;
	BC26SocketCfg  *bc26Cfg = getBc26SockCfg();
				

    switch (operaType)
    {
        case AT_TEST_REQ:         /* AT+QISEND=? */
        {
            ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR*)"+QISEND: (0-4),(1-1024),<data>,<rai_mode>");
            break;
        }

        case AT_SET_REQ:         /* AT+QISEND= */
        {
            if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &fd, 0, 4, 0)) == AT_PARA_ERR)
            {
                ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_PARAM_ERROR), NULL);				
                break;
            }

            if(fd < 0)
            {
                ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_PARAM_ERROR), NULL);				
                break;
            }

			// ******************************  MeiG KT add for BC260Y 2022.12.8  ***************
			#ifdef FEATURE_BC260Y_AT_ENABLE
			bool havefd = false;
			CmsSockMgrContext* sockMgrContext = cmsSockMgrGetContextList();
			if(sockMgrContext != NULL)
			{
				while(sockMgrContext != NULL)
				{
					if(sockMgrContext->sockId == fd)
					{							
						havefd = true;
                		break;				
					}
					sockMgrContext = sockMgrContext->next;
				}
			}
			if(havefd == false)
			{
				ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_OPERATION_NOT_SUPPORT), NULL);
				break;
			}
			
			#endif
			// ******************************  MeiG KT add for BC260Y 2022.12.8  ***************

            if((atGetNumValue(pAtCmdReq->pParamList, 1, &dataLen, 0, 1024, 0)) == AT_PARA_ERR)
            {
                ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_PARAM_ERROR), NULL);				
                break;
            }

			//******kt change bug for bc260y 2022-11-17********start****/				
			#ifdef FEATURE_BC260Y_AT_ENABLE
			if((ret = atGetLastMixStrValue(pAtCmdReq->pParamList, 2, sendMsg, 1024+3, &msgLen, QIOPEN_2_STR_DEF)) ==AT_PARA_ERR)
			{	
			    ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_PARAM_ERROR), NULL);				
                break;
			}
			#else
			if((ret = atGetLastMixStrValue(pAtCmdReq->pParamList, 2, sendMsg, 1024+1, &msgLen, QIOPEN_2_STR_DEF)) ==AT_PARA_ERR)
				{					
				    ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_PARAM_ERROR), NULL);				
	                break;
				}			
			#endif
			//******kt change bug for bc260y 2022-11-17********end****/

			//******kt change bug for bc260y 2022-11-17********start****/							
			#ifdef FEATURE_BC260Y_AT_ENABLE
			if(sendMsg[msgLen-1] != '"')
			{
				if(msgLen > 2)
				{
					if(sendMsg[msgLen-2] == ',' &&(sendMsg[msgLen-1]=='0' || sendMsg[msgLen-1]=='1' || sendMsg[msgLen-1]=='2'))
					{
						dataRai = sendMsg[msgLen-1]-0x30;
						sendMsg[msgLen-2] = '\0';
						msgLen -= 2;					
					}
				}
			}
			#endif			
			//******kt change bug for bc260y 2022-11-17********end****/

			if(dataLen ==0 && pAtCmdReq->paramRealNum == 2)
			{
				CHAR buf[128] = {0};
				BC26SockeSend *result  = getSendResult(fd);
				//******kt change bug for bc260y 2022-11-17********start****/							
				#ifdef FEATURE_BC260Y_AT_ENABLE
				snprintf(buf,128,"+QISEND: %d,%d,%d",result->sendLen,result->reply,result->noreply);						
				#else
				snprintf(buf,128,"+QISEND: %d,%d,%d",result->sendLen,result->recvLen,result->reply);
				ret = atcReply(reqHandle, AT_RC_OK,ATC_SUCC_CODE , buf);
				#endif			
				//******kt change bug for bc260y 2022-11-17********end****/	
				ret = atcReply(reqHandle, AT_RC_OK,ATC_SUCC_CODE , buf);
                break;				
			
			}
			if (pSocketSendInfo == PNULL)
            {
                pSocketSendInfo = (AtSocketSendInfo *)OsaAllocZeroMemory(sizeof(AtSocketSendInfo));
                OsaDebugBegin(pSocketSendInfo != PNULL, sizeof(AtSocketSendInfo), 0, 0);
                ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_NO_MEMORY), NULL);				
                break;
                OsaDebugEnd();
            }
            else
            {
                memset(pSocketSendInfo, 0, sizeof(AtSocketSendInfo));
            }
            pSocketSendInfo->socketId = fd;
            pSocketSendInfo->reqHander = reqHandle;
            pSocketSendInfo->dataLen = dataLen;
            pSocketSendInfo->raiInfo = dataRai;
            pSocketSendInfo->expectData = dataExcept;
            pSocketSendInfo->requestId = ATECSKTREQ_SEND;
            pSocketSendInfo->source = SOCK_SOURCE_ATSKT;

			if(pAtCmdReq->paramRealNum == 3)
			{		
				if(bc26Cfg->send_format == 0)
				{
					
					if((sendMsg[0] == '"') && (sendMsg[msgLen-1] == '"'))
					{
						if((msgLen-2) == dataLen)
						{
							memcpy(pSocketSendInfo->data,sendMsg+1,msgLen-2);
						}
						else
						{
							ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_PARAM_ERROR), NULL);				
							break;
						}						
					}
					else
					{
							if(msgLen == dataLen)
							{
								
								memcpy(pSocketSendInfo->data,sendMsg,msgLen);
							}
							else
							{
		                		ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_PARAM_ERROR), NULL);				
		                		break;						
							}
					}
				}
				else if(bc26Cfg->send_format == 1)
				{
					
					if((sendMsg[0] == '"') && (sendMsg[msgLen-1] == '"'))
					{
						if((msgLen-2) == dataLen*2)
						{
							memcpy(pSocketSendInfo->data,sendMsg+1,msgLen-2);
						}
						else
						{
							ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_PARAM_ERROR), NULL);				
							break;
						}						
					}
					else				
					{
						if(msgLen == 2*dataLen)
						{						
							memcpy(pSocketSendInfo->data,sendMsg,msgLen);
						}
						else
						{
							ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_PARAM_ERROR), NULL);				
	                		break;	
						}
					}
				}

	            ret = nmBc26AtSocketSend(pSocketSendInfo);

	            /* if failed, need to send the CMS ERROR */
	            if (ret != CMS_RET_SUCC)
	            {
	                ret = nmSocketSendAtReply(pSocketSendInfo->reqHander, ret, pSocketSendInfo->source);
	            }	
				break;
			}
	
            ret = atcChangeChannelState(pAtCmdReq->chanId, ATC_SOCKET_SEND_DATA_STATE);

            if (ret == CMS_RET_SUCC)
            {
                ret = atcReply(reqHandle, AT_RC_RAW_INFO_CONTINUE, 0, "\r\n> ");
            }

            if (ret == CMS_RET_SUCC)
            {
                    /*
                     * - not suitable, -TBD
                    */
                    //pmuPlatIntVoteToSleep1State(PMU_SLEEP_ATCMD_MOD, FALSE);
            }
            else
            {
                OsaDebugBegin(FALSE, ret, 0, 0);
                OsaDebugEnd();

                nmSocketFreeSendInfo();
                
                atcChangeChannelState(pAtCmdReq->chanId, ATC_ONLINE_CMD_STATE);
            }            

            break;
        }
		case AT_READ_REQ:         /* AT+QISEND? */
        default:         /* AT+QISEND */
        {
            ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_OPERATION_NOT_SUPPORT), NULL);
            break;
        }

    }
    return ret;

}
CmsRetId  nmQISENDEX(const AtCmdInputContext *pAtCmdReq)
{
	CmsRetId ret = CMS_FAIL;
	UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
	UINT32	 operaType = (UINT32)pAtCmdReq->operaType;	
	INT32 fd;
    INT32 dataLen;
    UINT8 * dataTemp = NULL;
    UINT8 dataRai = ATEC_SKT_DATA_RAI_NO_INFO;
    BOOL dataExcept = FALSE;
    UINT16 len = 0;
    INT32 value;

	
    AtecSktSendReq *sktSendReq;
	switch(operaType)
	{
		case AT_TEST_REQ: /* AT+QISENDEX=?*/
		{
			ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, "+QISENDEX:(0-4),(0-512),<hex_string>");
			break;
		}
		case AT_SET_REQ:		 /* AT+SKTSEND= */
		{
			if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &fd, QISENDEX_0_MODE_MIN, QISENDEX_0_MODE_MAX, QISENDEX_0_MODE_DEF)) == AT_PARA_ERR)
			{
				ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_PARAM_ERROR), NULL);				
				break;
			}

			if(fd < 0)
			{				
				ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_PARAM_ERROR), NULL);
				break;
			}

			if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &dataLen, QISENDEX_1_MODE_MIN, QISENDEX_1_MODE_MAX, QISENDEX_1_MODE_DEF)) == AT_PARA_ERR)
			{
				ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_PARAM_ERROR), NULL);				
				break;
			}
			dataTemp = malloc(dataLen*2+1);

			if(dataTemp == NULL)
			{
				ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( SOCKET_NO_MEMORY), NULL);				
				break;
			}

			memset(dataTemp, 0x00, dataLen*2+1);
			if((ret = atGetStrValue(pAtCmdReq->pParamList, 2, dataTemp, dataLen*2+1, &len, QISENDEX_2_STR_DEF)) == AT_PARA_ERR)
			{
				ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_PARAM_ERROR), NULL);				
				break;
			}
			if(strlen((CHAR*)dataTemp) != dataLen *2)
			{
				ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_PARAM_ERROR), NULL);				
				break;
			}


			sktSendReq = (AtecSktSendReq *)malloc(sizeof(AtecSktSendReq) + dataLen);

			if(sktSendReq)
			{
				if(cmsHexStrToHex(sktSendReq->data, dataLen, (CHAR *)dataTemp, dataLen*2) != dataLen)
				{
					 ECOMM_TRACE(UNILOG_ATCMD_SOCK, nmSKTSEND_4_1, P_WARNING, 0, "the hex string data is not valid");
					 free(sktSendReq);
					 ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, CME_SOCK_MGR_ERROR_PARAM_ERROR, NULL);					 
					 break;
				}
				sktSendReq->sendLen = dataLen;
				sktSendReq->fd = fd;
				sktSendReq->dataRai = 0;
				sktSendReq->dataExpect = 0;
				sktSendReq->reqSource = reqHandle;
			}
			else
			{
			   ECOMM_TRACE(UNILOG_ATCMD_SOCK, nmSKTSEND_4, P_WARNING, 0, "send fail,malloc buffer fail");
			   ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_NO_MEMORY), NULL);			   
			   break;
			}

			if(cmsSockMgrSendAsyncRequest(ATECSKTREQ_SEND, (void *)sktSendReq, SOCK_SOURCE_ATSKT) != SOCK_MGR_ACTION_OK)
			{
				free(sktSendReq);
				ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_SEND_REQUEST_FAIL), NULL);
				break;
			}

			break;
		}

		case AT_READ_REQ:		  /* AT+SKTSEND? */
		default:		 /* AT+SKTSEND */
		{
			ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_OPERATION_NOT_SUPPORT), NULL);
			break;
		}

	}
    if(dataTemp)
        free(dataTemp);
    return 0;

}

CmsRetId  nmQIDNSGIP(const AtCmdInputContext *pAtCmdReq)
{
	CmsRetId ret = CMS_FAIL;
	UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
	UINT32	 operaType = (UINT32)pAtCmdReq->operaType;		
	UINT32 contextID;
	UINT8 pUrl[125] = {0};
	UINT16 urlLen = 0;	
    INT32 value;
	switch (operaType)
	{
		case AT_TEST_REQ:   /* AT+QIDNSGIP=? */
		{
#ifdef FEATURE_BC260Y_AT_ENABLE
			ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, "+QIDNSGIP: (0-11),<hostname>");
#else
			ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, "+QIDNSGIP:(1-3),<hostname>");
#endif
			break;
		}		
		case AT_SET_REQ:		 /* AT+QIDNSGIP= */
		{
#ifdef FEATURE_BC260Y_AT_ENABLE
            if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &value, QIOPENY_0_MODE_MIN, QIOPENY_0_MODE_MAX, QIOPENY_0_MODE_DEF)) == AT_PARA_ERR)
#else		
			if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &contextID, QIDNSGIP_0_MODE_MIN, QIDNSGIP_0_MODE_MAX, QIDNSGIP_0_MODE_DEF)) == AT_PARA_ERR)
#endif
			{
				ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_PARAM_ERROR), NULL);				
				break;
			}
            if((ret = atGetStrValue(pAtCmdReq->pParamList, 1, pUrl, QIDNSGIP_1_STR_MAX_LEN+1, &urlLen, QIDNSGIP_1_STR_DEF)) == AT_PARA_OK)
            {
                if (urlLen > 0)
                {
                    ret = psGetDNS(reqHandle, pUrl);

                    if(ret == CMS_FAIL)
                    {
                        atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_UNKNOWN), NULL);
                    }
                }
                else
                {
                    OsaDebugBegin(FALSE, urlLen, 0, 0);
                    OsaDebugEnd();
					ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_PARAM_ERROR), NULL);
                }

            }
			break;
		}
		default:
		{
			break;
		}
	}

	return ret;
}
CmsRetId  nmQNTP(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    UINT16 port;
    BOOL autoSync;
    INT32 value;
    UINT16 len = 0;
    UINT8 sntpServer[QNTP_1_STR_MAX_LEN + 1] = {0};

    switch (operaType)
    {
        case AT_TEST_REQ:    /* AT+QNTP=? */
        {
        
#ifdef FEATURE_BC260Y_AT_ENABLE
            ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+QNTP: (0-11),<server>,<port>,(0,1)");
#else
			ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+QNTP:(1-3),(\"IP ADDR\\URL\"),(0-65535),(0,1)");
#endif
            break;
        }

        case AT_SET_REQ:      /* AT+QNTP= */
        {
            /* AT+QNTP=url/ip [,<port> [,<autosync>]] */
            /*
             * first param is MIX type (could: dec/string)
            */
#ifdef FEATURE_BC260Y_AT_ENABLE
            if((atGetNumValue(pAtCmdReq->pParamList, 0, &value, 0, 0, 0)) == AT_PARA_ERR)
#else
			if((atGetNumValue(pAtCmdReq->pParamList, 0, &value, QNTP_DEC_0_MIN, QNTP_DEC_0_MAX, QNTP_DEC_0_DEF)) == AT_PARA_ERR)

#endif
            {
                ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, CME_SOCK_MGR_ERROR_PARAM_ERROR, NULL);				
                break;
            }
            if((ret = atGetStrValue(pAtCmdReq->pParamList, 1, sntpServer, QNTP_1_STR_MAX_LEN+1, &len, QNTP_1_STR_DEF)) == AT_PARA_ERR)
            {
            	ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, CME_SOCK_MGR_ERROR_PARAM_ERROR, NULL);
                break;
            }

            if((atGetNumValue(pAtCmdReq->pParamList, 2, &value, QNTP_DEC_2_MIN, QNTP_DEC_2_MAX, QNTP_DEC_2_DEF)) == AT_PARA_ERR)
            {
                ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, CME_SOCK_MGR_ERROR_PARAM_ERROR, NULL);				
                break;
            }
            port = value;

            if((atGetNumValue(pAtCmdReq->pParamList, 3, &value, QNTP_DEC_3_MIN, QNTP_DEC_3_MAX, QNTP_DEC_3_DEF)) == AT_PARA_ERR)
            {
                ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, CME_SOCK_MGR_ERROR_PARAM_ERROR, NULL);				
                break;
            }
            if(value != 0)
            {
                autoSync = TRUE;
            }
            else
            {
                autoSync = FALSE;
            }

            if (psSntpReq(reqHandle, (CHAR *)sntpServer, port, autoSync) == CMS_RET_SUCC)
            {
                ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
            }
            else
            {
                ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_PARAM_ERROR), NULL);				
            }


            break;
        }

        case AT_READ_REQ:           /* AT+QNTP?  */
        default:
        {
            OsaDebugBegin(FALSE, operaType, 0, 0);
            OsaDebugEnd();

            ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_OPERATION_NOT_SUPPORT), NULL);
            break;
        }
    }

    return ret;	
}

CmsRetId  nmQIRD(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    EcSocReadReq *socReadReq;
    INT32 socketId = AT_SOC_FD_DEF;
    UINT16 length = 0;
    INT32 value;
    switch (operaType)
    {
        case AT_TEST_REQ:         /* AT+QIRD=? */
        {
            CHAR  respBuf[ATEC_IND_RESP_128_STR_LEN] = {0};
            snprintf(respBuf, ATEC_IND_RESP_128_STR_LEN, "+QIRD: (0-4),(1-512)");
            ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, respBuf);
            break;
        }

        case AT_SET_REQ:         /* AT+QIRD= */
        {

            if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &value, QIRD_0_SOCKET_ID_MIN, QIRD_0_SOCKET_ID_MAX, QIRD_0_SOCKET_ID_DEF)) == AT_PARA_ERR)
            {
                ret = atcReply(reqHandle, AT_RC_ECSOC_ERROR, CME_SOCK_MGR_ERROR_PARAM_ERROR, NULL);				
                break;
            }
            socketId = value;

            if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &value, QIRD_1_LENGTH_ID_MIN, QIRD_1_LENGTH_ID_MAX, QIRD_1_LENGTH_ID_DEF)) == AT_PARA_ERR)
            {
                ret = atcReply(reqHandle, AT_RC_ECSOC_ERROR, CME_SOCK_MGR_ERROR_PARAM_ERROR, NULL);				
                break;
            }
            length = value;

            socReadReq = (EcSocReadReq *)malloc(sizeof(EcSocReadReq));
            if(socReadReq)
            {
                socReadReq->socketId = socketId;
                socReadReq->length = length;
                socReadReq->reqSource =reqHandle;
            }
            else
            {
                ret = atcReply(reqHandle, AT_RC_ECSOC_ERROR, CME_SOCK_MGR_ERROR_NO_MEMORY, NULL);				
                break;
            }

            if(cmsSockMgrSendAsyncRequest(ECSOCREQ_READ, (void *)socReadReq, SOCK_SOURCE_ECSOC) != SOCK_MGR_ACTION_OK)
            {
                free(socReadReq);
                ret = atcReply(reqHandle, AT_RC_ECSOC_ERROR, CME_SOCK_MGR_ERROR_SEND_REQUEST_FAIL, NULL);
				
                break;
            }

            break;
        }
        case AT_READ_REQ:         /* AT+QIRD? */     
        default:
        {
            ret = atcReply(reqHandle, AT_RC_ECSOC_ERROR, CME_SOCK_MGR_ERROR_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
    }

    return ret;	
}

CmsRetId  nmQIGETERROR(const AtCmdInputContext *pAtCmdReq)
{
	CmsRetId ret = CMS_FAIL;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
	INT32 	lastError = 0;
    switch (operaType)
    {
        case AT_TEST_REQ:         /* AT+QIGETERROR=? */
        {
            ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
            break;
        }
		case AT_EXEC_REQ:		/* AT+QIGETERROR */ 
		{
			CHAR  respBuf[ATEC_IND_RESP_128_STR_LEN] = {0}; 
			getLastError(respBuf);
            ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, respBuf);
			break;
		}
        case AT_READ_REQ:         /* AT+QIGETERROR? */     
        default:
        {
            ret = atcReply(reqHandle, AT_RC_ECSOC_ERROR, CME_SOCK_MGR_ERROR_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
    }

    return ret;	
}
CmsRetId  nmQISWTMD(const AtCmdInputContext *pAtCmdReq)
{
	CmsRetId ret = CMS_FAIL;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
	
    INT32 value;
	INT32 sockFd;
    switch (operaType)
    {
        case AT_TEST_REQ:         /* AT+QISWTMD=? */
        {
            ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+QISWTMD:(0-4),(1)");
            break;
        }
        case AT_READ_REQ:         /* AT+QIGETERROR? */ 
        {
			ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
        	break;
        }
		case AT_SET_REQ:  		 /* AT+QIGETERROR= */ 
		{
            if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &value, QISWTMD_0_SOCKET_ID_MIN, QISWTMD_0_SOCKET_ID_MAX, QISWTMD_0_SOCKET_ID_DEF)) == AT_PARA_ERR)
            {
                ret = atcReply(reqHandle, AT_RC_ECSOC_ERROR, CME_SOCK_MGR_ERROR_PARAM_ERROR, NULL);				
                break;
            }
			sockFd = value;

            if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &value, QISWTMD_1_DEC_MIN, QISWTMD_1_DEC_MAX, QISWTMD_1_DEC_DEF)) == AT_PARA_ERR)
            {
                ret = atcReply(reqHandle, AT_RC_ECSOC_ERROR, CME_SOCK_MGR_ERROR_PARAM_ERROR, NULL);				
                break;
            }	
			CmsSockMgrContext *sockMgrContext = NULL;
			sockMgrContext = cmsSockMgrFindMgrContextById(sockFd);
    		if(sockMgrContext == NULL)
    		{
        		ECOMM_TRACE(UNILOG_ATCMD_SOCK, AtecSocketHandleDeleteReq_2, P_INFO, 0, "AtecSocketHandleDeleteReq can not get the socketatcmd");
        		ret = CME_SOCK_MGR_ERROR_NO_FIND_CLIENT;
    		}
			else 
			{
				ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
			}
			break;
		}
        default:
        {
            ret = atcReply(reqHandle, AT_RC_ECSOC_ERROR, CME_SOCK_MGR_ERROR_OPERATION_NOT_SUPPORT, NULL);
            break;
        }
    }

    return ret;		
}
CmsRetId  nmQICFG(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    INT32 pdpState;
    INT32 cid;
    UINT32 atHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_DEFAULT_SUB_AT_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    AtParamValueCP  pParamList = pAtCmdReq->pParamList;	
	CHAR  respBuf[ATEC_IND_RESP_128_STR_LEN] = {0};
	UINT8  strParam0[20]={0};
	INT32 value;
    UINT16 strParam0Len = 0;
	BC26SocketCfg  *bc26Cfg = getBc26SockCfg();
	
	INT32	sendMode = 0, recvMode = 0, viewMode = 0, showLen = 0, echoMode = 0;
	switch (operaType)
    {
        case AT_TEST_REQ:    /* AT+QICFG=? */
        {
#ifdef FEATURE_BC260Y_AT_ENABLE
			ret = atcReply(atHandle, AT_RC_OK, 0, (CHAR *)"+QICFG: \"dataformat\",(0,1),(0,1)");
#else
            ret = atcReply(atHandle, AT_RC_OK, 0, (CHAR *)"+QICFG:\"dataformat\",(0,1),(0,1)\r\n+QICFG:\"viewmode\",(0,1)+QICFG:\"showlength\",(0,1)+QICFG:\"echomode\",(0,1)");
#endif
			break;
        }
		case AT_SET_REQ:    /*AT+QICFG=*/
		{
			if((ret = atGetStrValue(pAtCmdReq->pParamList, 0, strParam0, 20, &strParam0Len, QIOPEN_2_STR_DEF)) ==AT_PARA_OK)
			{
				if(0 == strcasecmp((const CHAR*)strParam0,"dataformat"))
				{
					if(pAtCmdReq->paramRealNum == 1)
					{
						snprintf(respBuf,ATEC_IND_RESP_128_STR_LEN,"+QICFG: \"dataformat\",%d,%d",bc26Cfg->send_format,bc26Cfg->recv_format);
						ret = atcReply(atHandle, AT_RC_OK, 0,respBuf );
					}
					else
					{
						if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &value, 0, 1, QISWTMD_0_SOCKET_ID_DEF)) == AT_PARA_ERR)
						{
							ret = atcReply(atHandle, AT_RC_ECSOC_ERROR, CME_SOCK_MGR_ERROR_PARAM_ERROR, NULL);				
							break;
						}
						sendMode = value;
						if((ret = atGetNumValue(pAtCmdReq->pParamList, 2, &value, 0, 1, QISWTMD_0_SOCKET_ID_DEF)) == AT_PARA_ERR)
						{
							ret = atcReply(atHandle, AT_RC_ECSOC_ERROR, CME_SOCK_MGR_ERROR_PARAM_ERROR, NULL);				
							break;
						}
						recvMode = value;	
						ret = writeBc26SockCfg(sendMode,recvMode,bc26Cfg->view_mode,bc26Cfg->show_len);
						if(ret == 0)
						{
							bc26Cfg->send_format = sendMode;
							bc26Cfg->recv_format = recvMode;
							ret = atcReply(atHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
						}
						else
						{
							ret = atcReply(atHandle, AT_RC_ECSOC_ERROR, CME_SOCK_MGR_ERROR_UNKNOWN, NULL);								
						}
					}
				}
				else if(0 == strcasecmp((const CHAR*)strParam0,"viewmode"))
				{
					if(pAtCmdReq->paramRealNum == 1)
					{
						snprintf(respBuf,ATEC_IND_RESP_128_STR_LEN,"+QICFG:\"viewmode\",%d",bc26Cfg->view_mode);
						ret = atcReply(atHandle, AT_RC_OK, 0,respBuf );
					}
					else
					{
						if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &value, 0, 1, QISWTMD_0_SOCKET_ID_DEF)) == AT_PARA_ERR)
						{
							ret = atcReply(atHandle, AT_RC_ECSOC_ERROR, CME_SOCK_MGR_ERROR_PARAM_ERROR, NULL);				
							break;
						}
						viewMode = value;

						ret = writeBc26SockCfg(bc26Cfg->send_format,bc26Cfg->recv_format,viewMode,bc26Cfg->show_len);
						if(ret == 0)
						{
							bc26Cfg->view_mode = viewMode;
							ret = atcReply(atHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
						}	
						else
						{
							ret = atcReply(atHandle, AT_RC_ECSOC_ERROR, CME_SOCK_MGR_ERROR_UNKNOWN, NULL);								
						}						
					}
				}				
				else if(0 == strcasecmp((const CHAR*)strParam0,"showlength"))
				{
					if(pAtCmdReq->paramRealNum == 1)
					{
						snprintf(respBuf,ATEC_IND_RESP_128_STR_LEN,"+QICFG:\"showlength\",%d",bc26Cfg->show_len);
						ret = atcReply(atHandle, AT_RC_OK, 0,respBuf );
					}
					else
					{
						if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &value, 0, 1, QISWTMD_0_SOCKET_ID_DEF)) == AT_PARA_ERR)
						{
							ret = atcReply(atHandle, AT_RC_ECSOC_ERROR, CME_SOCK_MGR_ERROR_PARAM_ERROR, NULL);				
							break;
						}
						showLen = value;

						ret = writeBc26SockCfg(bc26Cfg->send_format,bc26Cfg->recv_format,bc26Cfg->view_mode,showLen);
						if(ret == 0)
						{
							bc26Cfg->show_len = showLen;
							ret = atcReply(atHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
						}
						else
						{
							ret = atcReply(atHandle, AT_RC_ECSOC_ERROR, CME_SOCK_MGR_ERROR_UNKNOWN, NULL);								
						}						
					}
				}				
				else if(0 == strcasecmp((const CHAR*)strParam0,"echomode"))
				{
					if(pAtCmdReq->paramRealNum == 1)
					{
						snprintf(respBuf,ATEC_IND_RESP_128_STR_LEN,"+QICFG:\"echomode\",%d",bc26Cfg->echo_mode);
						ret = atcReply(atHandle, AT_RC_OK, 0,respBuf );
					}
					else
					{
						if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &value, 0, 1, QISWTMD_0_SOCKET_ID_DEF)) == AT_PARA_ERR)
						{
							ret = atcReply(atHandle, AT_RC_ECSOC_ERROR, CME_SOCK_MGR_ERROR_PARAM_ERROR, NULL);				
							break;
						}
						bc26Cfg->echo_mode = value;						
						ret = atcReply(atHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
					}
				}	
				else
				{
					ret = atcReply(atHandle, AT_RC_ECSOC_ERROR, CME_SOCK_MGR_ERROR_PARAM_ERROR, NULL);					
				}
			}
			
			break;
		}
		case AT_READ_REQ:
		default:
		{
			ret = atcReply(atHandle, AT_RC_ECSOC_ERROR, CME_SOCK_MGR_ERROR_OPERATION_NOT_SUPPORT, NULL);
			break;
		}

	}

    return 0;		
}

CmsRetId nmBc26AtSocketSend(AtSocketSendInfo *pSendInfo)
{
    CmsRetId ret = CMS_RET_SUCC;

    
    OsaDebugBegin(pSendInfo != PNULL, pSendInfo, 0, 0);
    return CME_SOCK_MGR_ERROR_PARAM_ERROR;
    OsaDebugEnd();

    switch(pSendInfo->requestId)
    {
        case ATECSKTREQ_SEND:
        {
        	AtecSktSendReq *sktSendReq;
			
			BC26SocketCfg  *bc26Cfg = getBc26SockCfg();
			//CHAR buf[20] ={0};
			//snprintf(buf,20,"\nsendMode:%d\n",bc26Cfg->send_format);
			//user_printf(buf);
            sktSendReq = (AtecSktSendReq *)malloc(sizeof(AtecSktSendReq) + pSendInfo->dataLen);
            if(sktSendReq)
            {
            	if(bc26Cfg->send_format == 1)
	            {
	            	if(cmsHexStrToHex(sktSendReq->data, pSendInfo->dataLen, (CHAR *)pSendInfo->data, pSendInfo->dataLen * 2) != pSendInfo->dataLen)
	                {
	                     ECOMM_TRACE(UNILOG_ATCMD_SOCK, nmAtSocketSend_1, P_WARNING, 0, "the hex string data is not valid");
	                     free(sktSendReq);
						 
	                     return CME_SOCK_MGR_ERROR_PARAM_ERROR;
	                }
            	}
				else
				{
					memcpy(sktSendReq->data,pSendInfo->data,pSendInfo->dataLen);
				}
                sktSendReq->sendLen = pSendInfo->dataLen;
                sktSendReq->fd = pSendInfo->socketId;
                sktSendReq->dataRai = pSendInfo->raiInfo;
                sktSendReq->dataExpect = pSendInfo->expectData;
                sktSendReq->reqSource = pSendInfo->reqHander;
            }
            else
            {
               ECOMM_TRACE(UNILOG_ATCMD_SOCK, nmAtSocketSend_2, P_WARNING, 0, "send fail,malloc buffer fail");			   
               return CME_SOCK_MGR_ERROR_NO_MEMORY;
            }
            if(cmsSockMgrSendAsyncRequest(ATECSKTREQ_SEND, (void *)sktSendReq, SOCK_SOURCE_ATSKT) != SOCK_MGR_ACTION_OK)
            {
                free(sktSendReq);
                ret = CME_SOCK_MGR_ERROR_SEND_REQUEST_FAIL;
            }

            break;            
        }
        case ECSOCREQ_UDPSEND:
        case ECSOCREQ_UDPSENDF:
        {
            EcSocUdpSendReq *socUdpSendReq;

            socUdpSendReq = (EcSocUdpSendReq *)malloc(sizeof(EcSocUdpSendReq)+pSendInfo->dataLen);
            if(socUdpSendReq)
            {
                socUdpSendReq->socketId = pSendInfo->socketId;
                socUdpSendReq->remotePort = pSendInfo->remotePort;
                socUdpSendReq->length = pSendInfo->dataLen;
                socUdpSendReq->exceptionFlag = pSendInfo->expectData;
                socUdpSendReq->raiInfo = pSendInfo->raiInfo;
                socUdpSendReq->sequence = pSendInfo->sequence;
                socUdpSendReq->reqSource = pSendInfo->reqHander;
                socUdpSendReq->segmentId = 0;
                socUdpSendReq->segmentNum = 0;
                ip_addr_copy(socUdpSendReq->remoteAddr, pSendInfo->remoteAddr);
                
                if(cmsHexStrToHex(socUdpSendReq->data, pSendInfo->dataLen, (CHAR *)pSendInfo->data, pSendInfo->dataLen * 2) != pSendInfo->dataLen)
                {
                    ECOMM_TRACE(UNILOG_ATCMD_SOCK, nmAtSocketSend_3, P_WARNING, 0, "the hex string data is not valid");
                    free(socUdpSendReq);
                    return CME_SOCK_MGR_ERROR_SEND_REQUEST_FAIL;
                }
            }
            else
            {
                ECOMM_TRACE(UNILOG_ATCMD_SOCK, nmAtSocketSend_4, P_WARNING, 0, "send fail,malloc buffer fail");
                return CME_SOCK_MGR_ERROR_NO_MEMORY;
            }
        
            if(cmsSockMgrSendAsyncRequest(pSendInfo->requestId, (void *)socUdpSendReq, SOCK_SOURCE_ECSOC) != SOCK_MGR_ACTION_OK)
            {
                free(socUdpSendReq);
                ret = CME_SOCK_MGR_ERROR_SEND_REQUEST_FAIL;
            }
        
            break;
        }
        case ECSOCREQ_TCPSEND:
        {
            EcSocTcpSendReq *socTcpSendReq;

            socTcpSendReq = (EcSocTcpSendReq *)malloc(sizeof(EcSocTcpSendReq)+pSendInfo->dataLen);
            if(socTcpSendReq)
            {
                socTcpSendReq->socketId = pSendInfo->socketId;
                socTcpSendReq->length = pSendInfo->dataLen;
                socTcpSendReq->expectionFlag = pSendInfo->expectData;
                socTcpSendReq->raiInfo = pSendInfo->raiInfo;
                socTcpSendReq->sequence = pSendInfo->sequence;
                socTcpSendReq->reqSource = pSendInfo->reqHander;
                if(cmsHexStrToHex(socTcpSendReq->data, pSendInfo->dataLen, (CHAR *)pSendInfo->data, pSendInfo->dataLen * 2) != pSendInfo->dataLen)
                {
                     ECOMM_TRACE(UNILOG_ATCMD_SOCK, nmAtSocketSend_5, P_WARNING, 0, "the hex string data is not valid");
                     free(socTcpSendReq);
                     return CME_SOCK_MGR_ERROR_SEND_REQUEST_FAIL;
                }
            }
            else
            {
                ECOMM_TRACE(UNILOG_ATCMD_SOCK, nmAtSocketSend_6, P_WARNING, 0, "send fail,malloc buffer fail");				
				setLastError(CME_SOCK_BC26_ERROR_MEMORY_ERROR);
                return CME_SOCK_MGR_ERROR_NO_MEMORY;
            }

            if(cmsSockMgrSendAsyncRequest(ECSOCREQ_TCPSEND, (void *)socTcpSendReq, SOCK_SOURCE_ECSOC) != SOCK_MGR_ACTION_OK)
            {
                free(socTcpSendReq);
                ret = CME_SOCK_MGR_ERROR_SEND_REQUEST_FAIL;
            }

            break;            
        }
        case ECSRVSOCREQ_SENDCLIENT:
        {

            EcSrvSocSendTcpClientReq *srvSocSendTcpClientReq;
            srvSocSendTcpClientReq = (EcSrvSocSendTcpClientReq *)malloc(sizeof(EcSrvSocSendTcpClientReq) + pSendInfo->dataLen);
    
            if(srvSocSendTcpClientReq)
            {
                if(cmsHexStrToHex(srvSocSendTcpClientReq->data, pSendInfo->dataLen, (CHAR *)pSendInfo->data, pSendInfo->dataLen * 2) != pSendInfo->dataLen)
                {
                    ECOMM_TRACE(UNILOG_ATCMD_SOCK, nmAtSocketSend_7, P_WARNING, 0, "the hex string data is not valid");
                    free(srvSocSendTcpClientReq);
                    return CME_SOCK_MGR_ERROR_PARAM_ERROR;
                }

                srvSocSendTcpClientReq->sendLen = pSendInfo->dataLen;
                srvSocSendTcpClientReq->socketClientId = pSendInfo->socketId;
                srvSocSendTcpClientReq->dataRai = pSendInfo->raiInfo;
                srvSocSendTcpClientReq->dataExpect = pSendInfo->expectData;
                srvSocSendTcpClientReq->sequence = pSendInfo->sequence;
                srvSocSendTcpClientReq->reqSource = pSendInfo->reqHander;
            }
            else
            {
                ECOMM_TRACE(UNILOG_ATCMD_SOCK, nmAtSocketSend_8, P_WARNING, 0, "send fail,malloc buffer fail");				
				setLastError(CME_SOCK_BC26_ERROR_MEMORY_ERROR);
                return CME_SOCK_MGR_ERROR_NO_MEMORY;
            }
    
            if(cmsSockMgrSendAsyncRequest(ECSRVSOCREQ_SENDCLIENT, (void *)srvSocSendTcpClientReq, SOCK_SOURCE_ECSRVSOC) != SOCK_MGR_ACTION_OK)
            {
                free(srvSocSendTcpClientReq);
                ret = CME_SOCK_MGR_ERROR_SEND_REQUEST_FAIL;
            }

            break;
        }
        default:
            ECOMM_TRACE(UNILOG_ATCMD_SOCK, nmAtSocketSend_9, P_WARNING, 1, "nmAtSocketSend unknow req id %u", pSendInfo->requestId);
            return CME_SOCK_MGR_ERROR_PARAM_ERROR;
    }

    return ret;

}


CmsRetId nmBc26SocketInputData(UINT8 chanId, UINT8 *pInput, UINT16 length)
{
    CmsRetId cmsRet = CMS_RET_SUCC;
	CHAR buf[100]={0};

    /* check input */
    OsaCheck(pInput != PNULL && length > 0, pInput, length, 0);

    if (pSocketSendInfo == PNULL)
    {
        OsaDebugBegin(FALSE, pSocketSendInfo, pInput, length);
        OsaDebugEnd();

        return CMS_FAIL;
    }

    // check the channId
    OsaCheck(AT_GET_HANDLER_CHAN_ID(pSocketSendInfo->reqHander) == chanId,
             pSocketSendInfo->reqHander, chanId, 0);

    /*
     * check the input length
    */
    if (pSocketSendInfo->dataOffset + length > SUPPORT_MAX_SOCKET_HEX_STRING_DATA_LENGTH)
    {
        ECOMM_TRACE(UNILOG_ATCMD_PARSER, nmSocketInputData_1, P_WARNING, 3,
                    "AT CMD, all input length: %d+%d, extended MAX value: %d",
                    pSocketSendInfo->dataOffset, length, SUPPORT_MAX_SOCKET_HEX_STRING_DATA_LENGTH);

        
        nmSocketSendCancel(CME_SOCK_MGR_ERROR_PARAM_ERROR, pSocketSendInfo->source);
        return CMS_FAIL;
    }
    /*
     * copy the data into buffer
    */
    
	BC26SocketCfg  *bc26Cfg = getBc26SockCfg();

    memcpy(pSocketSendInfo->data+pSocketSendInfo->dataOffset,
           pInput,
           length);
    pSocketSendInfo->dataOffset += length;

    //check CTRL-Z or ESC
    if(pSocketSendInfo->dataLen > 0)
    {
    	if(bc26Cfg->send_format == 0)
    	{
			if((pSocketSendInfo->dataLen ) > pSocketSendInfo->dataOffset-2)
	        {
	            //need continue
	        }
	        else if((pSocketSendInfo->dataLen ) < pSocketSendInfo->dataOffset-2)
	        {
	            ECOMM_TRACE(UNILOG_ATCMD_PARSER, nmSocketInputData_2, P_WARNING, 2,
	                    "AT CMD, all input length: %d, datalen : %d, noe eq",
	                    pSocketSendInfo->dataOffset, pSocketSendInfo->dataLen * 2);
	            
	            nmSocketSendCancel(CME_SOCK_MGR_ERROR_PARAM_ERROR, pSocketSendInfo->source);
	            
	            cmsRet = CMS_FAIL;
	        }
	        else
	        {
	            ECOMM_TRACE(UNILOG_ATCMD_PARSER, nmSocketInputData_3, P_INFO, 2,
	                    "AT CMD, all input length: %d",
	                    pSocketSendInfo->dataOffset);

	            cmsRet = nmBc26AtSocketSend(pSocketSendInfo);

	            /*done, need change the AT channel state to command state*/
	            atcChangeChannelState(chanId, ATC_ONLINE_CMD_STATE);

	            /* if failed, need to send the CMS ERROR */
	            if (cmsRet != CMS_RET_SUCC)
	            {
	                cmsRet = nmSocketSendAtReply(pSocketSendInfo->reqHander, cmsRet, pSocketSendInfo->source);
	            }
	            
	            // free the pSmsSendInfo
	            nmSocketFreeSendInfo();
	        }    		
    	}
		else if(bc26Cfg->send_format == 1)
		{
			if((pSocketSendInfo->dataLen ) > pSocketSendInfo->dataOffset/2-1)
	        {
	            //need continue
	        }
	        else if((pSocketSendInfo->dataLen ) < pSocketSendInfo->dataOffset/2-1)
	        {
	            ECOMM_TRACE(UNILOG_ATCMD_PARSER, nmSocketInputData_2, P_WARNING, 2,
	                    "AT CMD, all input length: %d, datalen : %d, noe eq",
	                    pSocketSendInfo->dataOffset, pSocketSendInfo->dataLen * 2);
	            
	            nmSocketSendCancel(CME_SOCK_MGR_ERROR_PARAM_ERROR, pSocketSendInfo->source);
	            
	            cmsRet = CMS_FAIL;
	        }
	        else
	        {
	            ECOMM_TRACE(UNILOG_ATCMD_PARSER, nmSocketInputData_3, P_INFO, 2,
	                    "AT CMD, all input length: %d",
	                    pSocketSendInfo->dataOffset);


	            cmsRet = nmBc26AtSocketSend(pSocketSendInfo);

	            /*done, need change the AT channel state to command state*/
	            atcChangeChannelState(chanId, ATC_ONLINE_CMD_STATE);

	            /* if failed, need to send the CMS ERROR */
	            if (cmsRet != CMS_RET_SUCC)
	            {
	                cmsRet = nmSocketSendAtReply(pSocketSendInfo->reqHander, cmsRet, pSocketSendInfo->source);
	            }
	            
	            // free the pSmsSendInfo
	            nmSocketFreeSendInfo();
	        }    					
		}

    }
    else
    {
        ECOMM_TRACE(UNILOG_ATCMD_PARSER, nmSocketInputData_4, P_INFO, 2,
             "AT CMD, input end with ctrl + z",);
                
        if (pSocketSendInfo->data[pSocketSendInfo->dataOffset-1] == AT_ASCI_CTRL_Z)   //CTRL-Z
        {
            ECOMM_TRACE(UNILOG_ATCMD_PARSER, nmSocketInputData_5, P_INFO, 2,
                "AT CMD, input one ctrl + z",);        

            if(pSocketSendInfo->dataOffset > 1)
            {
            
                //remove CTRL-Z 
                pSocketSendInfo->dataOffset -= 1;

				if(bc26Cfg->send_format == 0)
				{
					ECOMM_TRACE(UNILOG_ATCMD_PARSER, nmSocketInputData_7, P_INFO, 2,
                        "AT CMD, all input length: %d",
                        pSocketSendInfo->dataOffset);

					//kt add
					//pSocketSendInfo->dataLen = pSocketSendInfo->dataOffset -2;
					if (pSocketSendInfo->data[pSocketSendInfo->dataOffset-2] == '\n' && pSocketSendInfo->data[pSocketSendInfo->dataOffset-3] == '\r')
                    {
                    	pSocketSendInfo->dataLen = pSocketSendInfo->dataOffset -2;
					}
					else
					{
						pSocketSendInfo->dataLen = pSocketSendInfo->dataOffset;
					}
					
                    cmsRet = nmBc26AtSocketSend(pSocketSendInfo);

                    /*done, need change the AT channel state to command state*/
                    atcChangeChannelState(chanId, ATC_ONLINE_CMD_STATE);

                    /* if failed, need to send the CMS ERROR */
                    if (cmsRet != CMS_RET_SUCC)
                    {
                        cmsRet = nmSocketSendAtReply(pSocketSendInfo->reqHander, cmsRet, pSocketSendInfo->source);

                    }
                    // free the pSmsSendInfo
                    nmSocketFreeSendInfo();	
				}
				else if(bc26Cfg->send_format == 1)
				{
					
	                if((pSocketSendInfo->dataOffset % 2) != 0)
	                {
	            
	                    ECOMM_TRACE(UNILOG_ATCMD_PARSER, nmSocketInputData_6, P_WARNING, 2,
	                        "AT CMD, all input length: %d is invalid",
	                        pSocketSendInfo->dataOffset);
	                
	                    nmSocketSendCancel(CME_SOCK_MGR_ERROR_PARAM_ERROR, pSocketSendInfo->source);
	                
	                    cmsRet = CMS_FAIL;
	                }
	                else
	                {
	                    ECOMM_TRACE(UNILOG_ATCMD_PARSER, nmSocketInputData_7, P_INFO, 2,
	                        "AT CMD, all input length: %d",
	                        pSocketSendInfo->dataOffset);

						//kt add
	                    //pSocketSendInfo->dataLen = (pSocketSendInfo->dataOffset)/2 -1;
						if (pSocketSendInfo->data[pSocketSendInfo->dataOffset-1] == '\n' && pSocketSendInfo->data[pSocketSendInfo->dataOffset-2] == '\r')
	                    {
	                    	pSocketSendInfo->dataLen = (pSocketSendInfo->dataOffset)/2-1;
						}
						else
						{
							pSocketSendInfo->dataLen = (pSocketSendInfo->dataOffset)/2;
						}
						
	        			//CHAR buf[20]={0};
						//snprintf(buf,20,"len:%d\n",pSocketSendInfo->dataLen);
						//user_printf(buf);
						//user_printf(pSocketSendInfo->data);
	                    cmsRet = nmBc26AtSocketSend(pSocketSendInfo);

	                    /*done, need change the AT channel state to command state*/
	                    atcChangeChannelState(chanId, ATC_ONLINE_CMD_STATE);

	                    /* if failed, need to send the CMS ERROR */
	                    if (cmsRet != CMS_RET_SUCC)
	                    {
	                        cmsRet = nmSocketSendAtReply(pSocketSendInfo->reqHander, cmsRet, pSocketSendInfo->source);

	                    }
	                    // free the pSmsSendInfo
	                    nmSocketFreeSendInfo();
	                }					
				}

            }
            else
            {
            	/*
                ECOMM_TRACE(UNILOG_ATCMD_PARSER, nmSocketInputData_8, P_WARNING, 2,
                        "AT CMD, rcv ctrl+z,but all input length just: %d with one ctrl+z",
                        pSocketSendInfo->dataOffset);
            */
                nmSocketSendCancel(CME_SOCK_MGR_ERROR_PARAM_ERROR, pSocketSendInfo->source);
            
                cmsRet = CMS_FAIL;                
            }
        }
    }

    return cmsRet;
}

#if 0

/**
  \fn          CmsRetId nmQDNS(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   pParamList
  \param[in]   paramMaxNum
  \param[in]   paramRealNum
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId  nmQDNS(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_REF_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    INT32 mode = 0;
    UINT16 urlLen = 0;
    UINT8 pUrl[QDNS_1_STR_MAX_LEN + 1] = {0};

    switch (operaType)
    {
        case AT_SET_REQ:      /* AT+QDNS= */
        {

         if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &mode,
                                       QDNS_0_MODE_MIN, QDNS_0_MODE_MAX, QDNS_0_MODE_DEF)) != AT_PARA_ERR)
         {
            if(mode == 0)
            {
                if((ret = atGetStrValue(pAtCmdReq->pParamList, 1, pUrl, QDNS_1_STR_MAX_LEN+1, &urlLen, QDNS_1_STR_DEF)) == AT_PARA_OK)
                {
                    if (urlLen > 0)
                    {
                        ret = psGetDNS(reqHandle, pUrl);

                        if(ret == CMS_FAIL)
                        {
                            ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_UNKNOWN), NULL);
                        }
                        else
                        {
                            ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
                        }
                    }
                    else
                    {
                        OsaDebugBegin(FALSE, urlLen, 0, 0);
                        OsaDebugEnd();

                        ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_PARAM_ERROR), NULL);
                    }

                }
                else
                {
                    ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_PARAM_ERROR), NULL);
                }
            }
            else if(mode == 1)
            {
                if((atGetStrValue(pAtCmdReq->pParamList, 1, pUrl, QDNS_1_STR_MAX_LEN+1, &urlLen, QDNS_1_STR_DEF)) != AT_PARA_ERR)
                {
                    if (urlLen > 0)
                    {
                        ret = psClearDnsCache(FALSE, pUrl);

                        if (ret == CMS_RET_SUCC)
                        {
                            ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
                        }
                        else
                        {
                            ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, CME_SOCK_MGR_ERROR_UNKNOWN, NULL);
                        }

                    }
                    else
                    {
                        ret = psClearDnsCache(TRUE, PNULL);

                        if (ret == CMS_RET_SUCC)
                        {
                            ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
                        }
                        else
                        {
                            ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, CME_SOCK_MGR_ERROR_UNKNOWN, NULL);
                        }

                    }

                }
                else
                {
                    ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_PARAM_ERROR), NULL);
                }
            }
            else if(mode == 2)
            {
                if((ret = atGetStrValue(pAtCmdReq->pParamList, 1, pUrl, QDNS_1_STR_MAX_LEN+1, &urlLen, QDNS_1_STR_DEF)) == AT_PARA_OK)
                {
                    if (urlLen > 0)
                    {
                        ret = psGetDNSWithoutCache(reqHandle, pUrl);

                        if(ret == CMS_FAIL)
                        {
                            ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_UNKNOWN), NULL);
                        }
                        else
                        {
                            ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
                        }
                    }
                    else
                    {
                        OsaDebugBegin(FALSE, urlLen, 0, 0);
                        OsaDebugEnd();

                        ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_PARAM_ERROR), NULL);
                    }

                }
                else
                {
                    ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_PARAM_ERROR), NULL);
                }
            }
            else
            {
                ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_PARAM_ERROR), NULL);
            }
         }
         else
         {
            ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_PARAM_ERROR), NULL);
         }

            break;
        }

        case AT_TEST_REQ:
        {
            ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+QDNS: (0-2),(\"URL\")");
            break;
        }

        case AT_READ_REQ:
        default:
        {
            ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_OPERATION_NOT_SUPPORT), NULL);
            break;
        }
    }

    return ret;
}


/**
  \fn          CmsRetId nmQIDNSCFG(const AtCmdInputContext *pAtCmdReq)
  \brief       Set/Get default DNS config
  \param[in]   pAtCmdReq
  \returns     CmsRetId
*/
CmsRetId  nmQIDNSCFG(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32              reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_REF_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32     operaType = (UINT32)pAtCmdReq->operaType;
    MidWareDefaultAonDnsCfg    dnsCfg; //40 bytes
    NmNetIfDnsCfg dnsServer;

    memset(&dnsCfg, 0x00, sizeof(MidWareDefaultDnsCfg));
    memset(&dnsServer, 0x00, sizeof(NmNetIfDnsCfg));

    /*AT+QIDNSCFG=<dns_1>[,<dns_2>[,<dns_3>[,<dns_4>]]]*/
    switch (operaType)
    {
        case AT_SET_REQ:      /* AT+QIDNSCFG= */
        {
            ip_addr_t   ipAddr; //20 bytes
            UINT8   strDnsTemp[QIDNSCFG_DNS_STR_MAX_LEN + 1] = {0};    //64 bytes
            UINT8   paraIdx = 0, validIpv4DnsNum = 0, validIpv6DnsNum = 0;
            UINT16  ipv6U16 = 0;
            BOOL    validDns = TRUE;
            UINT16 len = 0;

            NmNetIfDnsCfg dnsServer;

            memset(&dnsServer, 0x00, sizeof(NmNetIfDnsCfg));
                
            while (paraIdx < QIDNSCFG_DNS_NUM &&
                   paraIdx < pAtCmdReq->paramRealNum)
            {
                memset(strDnsTemp, 0x00, QIDNSCFG_DNS_STR_MAX_LEN + 1);
                if((ret = atGetStrValue(pAtCmdReq->pParamList, paraIdx, strDnsTemp, QIDNSCFG_DNS_STR_MAX_LEN+1, &len, QIDNSCFG_DNS_STR_DEF)) == AT_PARA_OK)
                {
                    memset(&ipAddr, 0x00, sizeof(ip_addr_t));

                    if (strDnsTemp != PNULL)
                    {
                        if(ipaddr_aton((CHAR* )strDnsTemp, &ipAddr) == TRUE)
                        {
                            if (ipAddr.type == IPADDR_TYPE_V4)
                            {
                                if (ip4_addr_isany(&(ipAddr.u_addr.ip4)))
                                {
                                    ECOMM_TRACE(UNILOG_ATCMD_PARSER, nmQIDNSCFG_ipv4_any, P_WARNING, 1,
                                            "AT CMD, invalid ipv4 addr: 0x%x, in QIDNSCFG", ipAddr.u_addr.ip4.addr);
                                    validDns = FALSE;
                                    break;
                                }

                                if (validIpv4DnsNum >= MID_WARE_DEFAULT_DNS_NUM)
                                {
                                    OsaDebugBegin(FALSE, validIpv4DnsNum, 0, 0);
                                    OsaDebugEnd();
                                    validIpv4DnsNum = MID_WARE_DEFAULT_DNS_NUM - 1;
                                }

                                dnsCfg.ipv4Dns[validIpv4DnsNum][0] = ip4_addr1(&(ipAddr.u_addr.ip4));
                                dnsCfg.ipv4Dns[validIpv4DnsNum][1] = ip4_addr2(&(ipAddr.u_addr.ip4));
                                dnsCfg.ipv4Dns[validIpv4DnsNum][2] = ip4_addr3(&(ipAddr.u_addr.ip4));
                                dnsCfg.ipv4Dns[validIpv4DnsNum][3] = ip4_addr4(&(ipAddr.u_addr.ip4));

                                //whether the same as the first one
                                if (validIpv4DnsNum > 0)
                                {
                                    if (memcmp(dnsCfg.ipv4Dns[0], dnsCfg.ipv4Dns[validIpv4DnsNum], MID_WARE_IPV4_ADDR_LEN) != 0)
                                    {
                                        ip_addr_copy(dnsServer.dns[dnsServer.dnsNum], ipAddr);
                                        dnsServer.dnsNum ++;
                                        
                                        validIpv4DnsNum++;
                                    }
                                    else
                                    {
                                        //just the duplicate, clear it
                                        memset(dnsCfg.ipv4Dns[validIpv4DnsNum], 0x00, MID_WARE_IPV4_ADDR_LEN);
                                    }
                                }
                                else
                                {
                                    ip_addr_copy(dnsServer.dns[dnsServer.dnsNum], ipAddr);
                                    dnsServer.dnsNum ++;
                                    
                                    validIpv4DnsNum++;
                                }
                            }
                            else if (ipAddr.type == IPADDR_TYPE_V6)
                            {
                                if (ip6_addr_isany(&(ipAddr.u_addr.ip6)))
                                {
                                    ECOMM_TRACE(UNILOG_ATCMD_PARSER, nmQIDNSCFG_ipv6_any, P_WARNING, 4,
                                            "AT CMD, invalid ipv6 addr: 0x%x, 0x%x, 0x%x, 0x%x, in QIDNSCFG",
                                            ipAddr.u_addr.ip6.addr[0], ipAddr.u_addr.ip6.addr[1], ipAddr.u_addr.ip6.addr[2], ipAddr.u_addr.ip6.addr[3]);
                                    validDns = FALSE;
                                    break;
                                }

                                if (validIpv6DnsNum >= MID_WARE_DEFAULT_DNS_NUM)
                                {
                                    OsaDebugBegin(FALSE, validIpv6DnsNum, 0, 0);
                                    OsaDebugEnd();
                                    validIpv6DnsNum = MID_WARE_DEFAULT_DNS_NUM - 1;
                                }

                                ipv6U16 = IP6_ADDR_BLOCK1(&(ipAddr.u_addr.ip6));
                                dnsCfg.ipv6Dns[validIpv6DnsNum][0] = (UINT8)((ipv6U16 >> 8)&0xFF);
                                dnsCfg.ipv6Dns[validIpv6DnsNum][1] = (UINT8)(ipv6U16 & 0xFF);
                                ipv6U16 = IP6_ADDR_BLOCK2(&(ipAddr.u_addr.ip6));
                                dnsCfg.ipv6Dns[validIpv6DnsNum][2] = (UINT8)((ipv6U16 >> 8)&0xFF);
                                dnsCfg.ipv6Dns[validIpv6DnsNum][3] = (UINT8)(ipv6U16 & 0xFF);
                                ipv6U16 = IP6_ADDR_BLOCK3(&(ipAddr.u_addr.ip6));
                                dnsCfg.ipv6Dns[validIpv6DnsNum][4] = (UINT8)((ipv6U16 >> 8)&0xFF);
                                dnsCfg.ipv6Dns[validIpv6DnsNum][5] = (UINT8)(ipv6U16 & 0xFF);
                                ipv6U16 = IP6_ADDR_BLOCK4(&(ipAddr.u_addr.ip6));
                                dnsCfg.ipv6Dns[validIpv6DnsNum][6] = (UINT8)((ipv6U16 >> 8)&0xFF);
                                dnsCfg.ipv6Dns[validIpv6DnsNum][7] = (UINT8)(ipv6U16 & 0xFF);
                                ipv6U16 = IP6_ADDR_BLOCK5(&(ipAddr.u_addr.ip6));
                                dnsCfg.ipv6Dns[validIpv6DnsNum][8] = (UINT8)((ipv6U16 >> 8)&0xFF);
                                dnsCfg.ipv6Dns[validIpv6DnsNum][9] = (UINT8)(ipv6U16 & 0xFF);
                                ipv6U16 = IP6_ADDR_BLOCK6(&(ipAddr.u_addr.ip6));
                                dnsCfg.ipv6Dns[validIpv6DnsNum][10] = (UINT8)((ipv6U16 >> 8)&0xFF);
                                dnsCfg.ipv6Dns[validIpv6DnsNum][11] = (UINT8)(ipv6U16 & 0xFF);
                                ipv6U16 = IP6_ADDR_BLOCK7(&(ipAddr.u_addr.ip6));
                                dnsCfg.ipv6Dns[validIpv6DnsNum][12] = (UINT8)((ipv6U16 >> 8)&0xFF);
                                dnsCfg.ipv6Dns[validIpv6DnsNum][13] = (UINT8)(ipv6U16 & 0xFF);
                                ipv6U16 = IP6_ADDR_BLOCK8(&(ipAddr.u_addr.ip6));
                                dnsCfg.ipv6Dns[validIpv6DnsNum][14] = (UINT8)((ipv6U16 >> 8)&0xFF);
                                dnsCfg.ipv6Dns[validIpv6DnsNum][15] = (UINT8)(ipv6U16 & 0xFF);

                                //whether the same as the first one
                                if (validIpv6DnsNum > 0)
                                {
                                    if (memcmp(dnsCfg.ipv6Dns[0], dnsCfg.ipv6Dns[validIpv6DnsNum], MID_WARE_IPV6_ADDR_LEN) != 0)
                                    {
                                        ip_addr_copy(dnsServer.dns[dnsServer.dnsNum], ipAddr);
                                        dnsServer.dnsNum ++;
                                        
                                        validIpv6DnsNum++;
                                    }
                                    else
                                    {
                                        //duplicated, clear it
                                        memset(dnsCfg.ipv6Dns[validIpv6DnsNum], 0x00, MID_WARE_IPV6_ADDR_LEN);
                                    }
                                }
                                else
                                {
                                    ip_addr_copy(dnsServer.dns[dnsServer.dnsNum], ipAddr);
                                    dnsServer.dnsNum ++;
                                        
                                    validIpv6DnsNum++;
                                }
                            }
                            else
                            {
                                ECOMM_TRACE(UNILOG_ATCMD_PARSER, nmQIDNSCFG_invalid_type, P_WARNING, 1,
                                        "AT CMD, invalid addr type: %d, in QIDNSCFG", ipAddr.type);
                                validDns = FALSE;
                                break;
                            }
                        }
                    }
                    else
                    {
                        ECOMM_TRACE(UNILOG_ATCMD_PARSER, nmQIDNSCFG_invalid_ip, P_WARNING, 0,
                                     "AT CMD, empty DNS, in QIDNSCFG");
                        continue;
                    }
                }
                paraIdx++;
            }

            if (validDns) //save into NVM
            {

                if(psSetDnsServer(NM_PS_INVALID_CID, &dnsServer) == CMS_RET_SUCC)
                {
                    mwAonSetDefaultAonDnsCfgAndSave(&dnsCfg);
                    
                    ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
                }
                else
                {
                    ECOMM_TRACE(UNILOG_ATCMD_PARSER, nmQIDNSCFG_set_dns_server_fail, P_WARNING, 0,
                                     "AT CMD, SET DNS SERVER FAIL, in QIDNSCFG");
                    
                    ret = atcReply(reqHandle, AT_RC_OK, CME_SOCK_MGR_ERROR_SET_DNS_SERVER_FAIL, NULL);
                }
            }
            else
            {
                ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_INCORRECT_PARAM), NULL);
            }

            break;
        }

        case AT_READ_REQ:     /* AT+ECDNSCFG? */
        {
            CHAR    *pRspStr = PNULL;
            CHAR    tmpStr[ATEC_QIDNSCFG_GET_CNF_TMP_STR_LEN];
            UINT8   tmpIdx = 0;
            char *ip6Str = PNULL;
            BOOL btypeDns = FALSE;

            pRspStr = (CHAR *)OsaAllocZeroMemory(ATEC_QIDNSCFG_GET_CNF_STR_LEN);

            if (pRspStr == PNULL)
            {
                OsaDebugBegin(FALSE, ATEC_QIDNSCFG_GET_CNF_STR_LEN, 0, 0);
                OsaDebugEnd();

                ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_UE_FAIL), NULL);
            }
            else
            {
                //first get the current used dns server

                if(psGetDnsServer(0, &dnsServer) == CMS_RET_SUCC)
                {
                   ECOMM_TRACE(UNILOG_ATCMD_PARSER, nmQIDNSCFG_getdnsserver_success, P_SIG, 0,
                                     "AT CMD, get current dns server success");

                    //first check ipv4 dns server
                    for (tmpIdx = 0; tmpIdx < dnsServer.dnsNum && tmpIdx < NM_MAX_DNS_NUM; tmpIdx++)
                    {
                        if(IP_IS_V4(&(dnsServer.dns[tmpIdx])))
                        {
                            if (strlen(pRspStr) == 0)
                            {
                                snprintf(pRspStr,
                                    ATEC_QIDNSCFG_GET_CNF_STR_LEN,
                                    "PrimaryIpv4Dns: %d.%d.%d.%d\r\n",
                                    ip4_addr1_16(&((dnsServer.dns[tmpIdx]).u_addr.ip4)),
                                    ip4_addr2_16(&((dnsServer.dns[tmpIdx]).u_addr.ip4)),
                                    ip4_addr3_16(&((dnsServer.dns[tmpIdx]).u_addr.ip4)),
                                    ip4_addr4_16(&((dnsServer.dns[tmpIdx]).u_addr.ip4)));
                            }
                            else
                            {
                                memset(tmpStr, 0x00, ATEC_QIDNSCFG_GET_CNF_TMP_STR_LEN);
                                snprintf(tmpStr,
                                    ATEC_QIDNSCFG_GET_CNF_TMP_STR_LEN,
                                    "SecondaryIpv4Dns: %d.%d.%d.%d\r\n",
                                    ip4_addr1_16(&((dnsServer.dns[tmpIdx]).u_addr.ip4)),
                                    ip4_addr2_16(&((dnsServer.dns[tmpIdx]).u_addr.ip4)),
                                    ip4_addr3_16(&((dnsServer.dns[tmpIdx]).u_addr.ip4)),
                                    ip4_addr4_16(&((dnsServer.dns[tmpIdx]).u_addr.ip4)));

                                    strncat(pRspStr, tmpStr, ATEC_QIDNSCFG_GET_CNF_STR_LEN - strlen(pRspStr) - 1);
                                }
                        }
                    }

                    //second check ipv6 dns server
                    for (tmpIdx = 0; tmpIdx < dnsServer.dnsNum && tmpIdx < NM_MAX_DNS_NUM; tmpIdx++)
                    {
                        if(IP_IS_V6(&(dnsServer.dns[tmpIdx])))
                        {
                            if (strlen(pRspStr) == 0)
                            {
                                ip6Str = ip6addr_ntoa(ip_2_ip6(&(dnsServer.dns[tmpIdx])));

                                if(ip6Str != PNULL)
                                {
                                    if(btypeDns == FALSE)
                                    {
                                        snprintf(pRspStr,
                                            ATEC_QIDNSCFG_GET_CNF_STR_LEN,
                                            "PrimaryIpv6Dns: %s\r\n", ip6Str);
                                        btypeDns = TRUE;
                                    }
                                    else
                                    {
                                        snprintf(pRspStr,
                                            ATEC_QIDNSCFG_GET_CNF_STR_LEN,
                                            "SecondaryIpv6Dns: %s\r\n", ip6Str);
                                    }
                                }
                            }
                            else
                            {
                                memset(tmpStr, 0x00, ATEC_QIDNSCFG_GET_CNF_TMP_STR_LEN);
                                ip6Str = ip6addr_ntoa(ip_2_ip6(&(dnsServer.dns[tmpIdx])));
                                if(ip6Str != PNULL)
                                {
                                    if(btypeDns == FALSE)
                                    {
                                        snprintf(tmpStr,
                                            ATEC_QIDNSCFG_GET_CNF_TMP_STR_LEN,
                                                "PrimaryIpv6Dns: %s\r\n", ip6Str);
                                        btypeDns = TRUE;
                                    }
                                    else
                                    {
                                        snprintf(tmpStr,
                                            ATEC_QIDNSCFG_GET_CNF_TMP_STR_LEN,
                                                "SecondaryIpv6Dns: %s\r\n", ip6Str);
                                    }

                                    strncat(pRspStr, tmpStr, ATEC_QIDNSCFG_GET_CNF_STR_LEN - strlen(pRspStr) - 1);
                                }
                            }

                        }
                    }
                }
                else
                {
                   ECOMM_TRACE(UNILOG_ATCMD_PARSER, nmQIDNSCFG_getdnsserver_fail, P_SIG, 0,
                                     "AT CMD, get current dns server fail,load default aon dns config");
                    mwAonGetDefaultAonDnsCfg(&dnsCfg);

                    //snprintf(pRspStr, ATEC_ECDNSCFG_GET_CNF_STR_LEN, "+ECDNSCFG: ");

                    /*ipv4 DNS*/
                    for (tmpIdx = 0; tmpIdx < MID_WARE_DEFAULT_DNS_NUM; tmpIdx++)
                    {
                        if (dnsCfg.ipv4Dns[tmpIdx][0] != 0)
                        {
                            if (strlen(pRspStr) == 0)
                            {
                                snprintf(pRspStr, ATEC_QIDNSCFG_GET_CNF_STR_LEN, "PrimaryIpv4Dns: %d.%d.%d.%d\r\n",
                                     dnsCfg.ipv4Dns[tmpIdx][0], dnsCfg.ipv4Dns[tmpIdx][1], dnsCfg.ipv4Dns[tmpIdx][2], dnsCfg.ipv4Dns[tmpIdx][3]);
                            }
                            else
                            {
                                memset(tmpStr, 0x00, ATEC_QIDNSCFG_GET_CNF_TMP_STR_LEN);
                                snprintf(tmpStr, ATEC_QIDNSCFG_GET_CNF_TMP_STR_LEN, "SecondaryIpv4Dns: %d.%d.%d.%d\r\n",
                                     dnsCfg.ipv4Dns[tmpIdx][0], dnsCfg.ipv4Dns[tmpIdx][1], dnsCfg.ipv4Dns[tmpIdx][2], dnsCfg.ipv4Dns[tmpIdx][3]);

                                strncat(pRspStr, tmpStr, ATEC_QIDNSCFG_GET_CNF_STR_LEN - strlen(pRspStr) - 1);
                            }
                        }
                    }

                    /*ipv6 DNS*/
                    for (tmpIdx = 0; tmpIdx < MID_WARE_DEFAULT_DNS_NUM; tmpIdx++)
                    {
                        if (dnsCfg.ipv6Dns[tmpIdx][0] != 0 ||
                            dnsCfg.ipv6Dns[tmpIdx][1] != 0)
                        {
                            if (strlen(pRspStr) == 0)
                            {
                                if(btypeDns == FALSE)
                                {
                                    snprintf(pRspStr, ATEC_QIDNSCFG_GET_CNF_STR_LEN, "PrimaryIpv6Dns: %02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x\r\n",
                                        dnsCfg.ipv6Dns[tmpIdx][0], dnsCfg.ipv6Dns[tmpIdx][1], dnsCfg.ipv6Dns[tmpIdx][2], dnsCfg.ipv6Dns[tmpIdx][3],
                                        dnsCfg.ipv6Dns[tmpIdx][4], dnsCfg.ipv6Dns[tmpIdx][5], dnsCfg.ipv6Dns[tmpIdx][6], dnsCfg.ipv6Dns[tmpIdx][7],
                                        dnsCfg.ipv6Dns[tmpIdx][8], dnsCfg.ipv6Dns[tmpIdx][9], dnsCfg.ipv6Dns[tmpIdx][10], dnsCfg.ipv6Dns[tmpIdx][11],
                                        dnsCfg.ipv6Dns[tmpIdx][12], dnsCfg.ipv6Dns[tmpIdx][13], dnsCfg.ipv6Dns[tmpIdx][14], dnsCfg.ipv6Dns[tmpIdx][15]);
                                    btypeDns = TRUE;
                                }
                                else
                                {
                                    snprintf(pRspStr, ATEC_QIDNSCFG_GET_CNF_STR_LEN, "SecondaryIpv6Dns: %02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x\r\n",
                                        dnsCfg.ipv6Dns[tmpIdx][0], dnsCfg.ipv6Dns[tmpIdx][1], dnsCfg.ipv6Dns[tmpIdx][2], dnsCfg.ipv6Dns[tmpIdx][3],
                                        dnsCfg.ipv6Dns[tmpIdx][4], dnsCfg.ipv6Dns[tmpIdx][5], dnsCfg.ipv6Dns[tmpIdx][6], dnsCfg.ipv6Dns[tmpIdx][7],
                                        dnsCfg.ipv6Dns[tmpIdx][8], dnsCfg.ipv6Dns[tmpIdx][9], dnsCfg.ipv6Dns[tmpIdx][10], dnsCfg.ipv6Dns[tmpIdx][11],
                                        dnsCfg.ipv6Dns[tmpIdx][12], dnsCfg.ipv6Dns[tmpIdx][13], dnsCfg.ipv6Dns[tmpIdx][14], dnsCfg.ipv6Dns[tmpIdx][15]);
                                }
                            }
                            else
                            {
                                memset(tmpStr, 0x00, ATEC_QIDNSCFG_GET_CNF_TMP_STR_LEN);
                                if(btypeDns == FALSE)
                                {
                                    snprintf(tmpStr, ATEC_QIDNSCFG_GET_CNF_TMP_STR_LEN, "PrimaryIpv6Dns: %02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x\r\n",
                                        dnsCfg.ipv6Dns[tmpIdx][0], dnsCfg.ipv6Dns[tmpIdx][1], dnsCfg.ipv6Dns[tmpIdx][2], dnsCfg.ipv6Dns[tmpIdx][3],
                                        dnsCfg.ipv6Dns[tmpIdx][4], dnsCfg.ipv6Dns[tmpIdx][5], dnsCfg.ipv6Dns[tmpIdx][6], dnsCfg.ipv6Dns[tmpIdx][7],
                                        dnsCfg.ipv6Dns[tmpIdx][8], dnsCfg.ipv6Dns[tmpIdx][9], dnsCfg.ipv6Dns[tmpIdx][10], dnsCfg.ipv6Dns[tmpIdx][11],
                                        dnsCfg.ipv6Dns[tmpIdx][12], dnsCfg.ipv6Dns[tmpIdx][13], dnsCfg.ipv6Dns[tmpIdx][14], dnsCfg.ipv6Dns[tmpIdx][15]);
                                    btypeDns = TRUE;
                                }
                                else
                                {
                                    snprintf(tmpStr, ATEC_QIDNSCFG_GET_CNF_TMP_STR_LEN, "SecondaryIpv6Dns: %02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x\r\n",
                                        dnsCfg.ipv6Dns[tmpIdx][0], dnsCfg.ipv6Dns[tmpIdx][1], dnsCfg.ipv6Dns[tmpIdx][2], dnsCfg.ipv6Dns[tmpIdx][3],
                                        dnsCfg.ipv6Dns[tmpIdx][4], dnsCfg.ipv6Dns[tmpIdx][5], dnsCfg.ipv6Dns[tmpIdx][6], dnsCfg.ipv6Dns[tmpIdx][7],
                                        dnsCfg.ipv6Dns[tmpIdx][8], dnsCfg.ipv6Dns[tmpIdx][9], dnsCfg.ipv6Dns[tmpIdx][10], dnsCfg.ipv6Dns[tmpIdx][11],
                                        dnsCfg.ipv6Dns[tmpIdx][12], dnsCfg.ipv6Dns[tmpIdx][13], dnsCfg.ipv6Dns[tmpIdx][14], dnsCfg.ipv6Dns[tmpIdx][15]);
                                }

                                strncat(pRspStr, tmpStr, ATEC_QIDNSCFG_GET_CNF_STR_LEN - strlen(pRspStr) - 1);
                            }

                        }
                    }

                }

                if (strlen(pRspStr) != 0)
                {
                    ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, pRspStr);
                }
                else
                {
                    ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, PNULL);
                }

                OsaFreeMemory(&pRspStr);
            }

            break;
        }

        case AT_TEST_REQ:
        {
            ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, PNULL);
            break;
        }

        default:
        {
            ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_OPERATION_NOT_SUPPORT), NULL);
            break;
        }
    }

    return ret;
}


/**
  \fn          CmsRetId nmNIPINFO(const AtCmdInputContext *pAtCmdReq)
  \brief       AT+NIPINFO CMD codes
  \param[in]   pAtCmdReq
  \returns     CmsRetId
*/
CmsRetId  nmNIPINFO(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId ret = CMS_FAIL;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_REF_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    INT32   mode = NIPINFO_0_MODE_DEF;

    switch (operaType)
    {
        case AT_TEST_REQ:    /* AT+NIPINFO=? */
        {
            ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+NIPINFO: (0,1)");
            break;
        }

        case AT_SET_REQ:      /* AT+NIPINFO= */
        {
            /* AT+NIPINFO=<n> */
            /*
            *
            */
            if ((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &mode,
                                   NIPINFO_0_MODE_MIN, NIPINFO_0_MODE_MAX, NIPINFO_0_MODE_DEF)) == AT_PARA_OK)
            {
                mwAonSetAndSaveAtChanConfigItemValue(pAtCmdReq->chanId, MID_WARE_AT_CHAN_IPINFO_RPT_MODE_CFG, mode);
                ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, PNULL);
            }
            else
            {
                ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, CME_SOCK_MGR_ERROR_PARAM_ERROR, NULL);
            }
            break;
        }

        case AT_READ_REQ:           /* AT+NPING?  */
        {
            mode = mwAonGetAtChanConfigItemValue(pAtCmdReq->chanId, MID_WARE_AT_CHAN_IPINFO_RPT_MODE_CFG);
            if(mode == NIPINFO_0_MODE_MAX)
            {
                ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+NIPINFO: 1");
            }
            else if(mode == NIPINFO_0_MODE_MIN)
            {
                ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+NIPINFO: 0");
            }
            else
            {
                ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, CME_SOCK_MGR_ERROR_PARAM_ERROR, NULL);
            }
            break;
        }
        default:
        {
            OsaDebugBegin(FALSE, operaType, 0, 0);
            OsaDebugEnd();

            ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( CME_SOCK_MGR_ERROR_OPERATION_NOT_SUPPORT), NULL);
            break;
        }
    }

    return ret;
}

#endif
