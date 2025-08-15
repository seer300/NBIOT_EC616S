/******************************************************************************

*(C) Copyright 2018 EIGENCOMM International Ltd.

* All Rights Reserved

******************************************************************************
*  Filename: atec_tcpip_cnf_ind.c
*
*  Description: Process TCP/IP service related AT commands
*
*  History:
*
*  Notes:
*
******************************************************************************/
#include <stdio.h>
#include "atec_bc26_tcpip.h"
#include "ec_tcpip_api.h"
#include "ps_nm_if.h"
#include "atec_bc26_tcpip_cnf_ind.h"
#include "at_sock_entity.h"
#include <time.h>
#include "cmsis_os2.h"
#include "osasys.h"
#include "inet.h"
#include "app_user_atcmd.h"

/******************************************************************************
 ******************************************************************************
 * GLOBAL VARIABLES
 ******************************************************************************
******************************************************************************/

/******************************************************************************
 ******************************************************************************
 * INERNAL/STATIC FUNCTION
 ******************************************************************************
******************************************************************************/
#define __DEFINE_STATIC_FUNCTION__ //just for easy to find this position in SS


#define __DEFINE_GLOBAL_VARIABLES__ //just for easy to find this position in SS




/******************************************************************************
 * atNmDNSGetCnf
 * Description: AT+CMDNS=
 * input: UINT16 primId;  //prim ID
 *        UINT16 reqHandle;   //req handler
 *        void *paras;
 * output: void
 * Comment:
******************************************************************************/
CmsRetId nmBc26DNSGetCnf(UINT16 reqHandle, UINT16 rc, void *paras)
{
    CmsRetId ret = CMS_FAIL;
    CHAR rspStr[ATEC_IND_RESP_128_STR_LEN] = {0};
    NmAtiGetDnsCnf *pNmCnf = (NmAtiGetDnsCnf *)paras;
    UINT8 channelId = AT_GET_HANDLER_CHAN_ID(reqHandle);

    if (rc == NM_SUCCESS)
    {
    
#ifdef FEATURE_BC260Y_AT_ENABLE
		snprintf(rspStr, ATEC_IND_RESP_128_STR_LEN, "+QIDNSGIP: 0,1,0\r\n+QIDNSGIP: %s", pNmCnf->response);
#else
        snprintf(rspStr, ATEC_IND_RESP_128_STR_LEN, "\r\n+QIURC: \"dnsgip\",1,\"%s\"", pNmCnf->response);

#endif
		// ret = atcURC(channelId, (CHAR *)rspStr);
	   ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)rspStr);
    }
    else    //NM_FAIL
    {
#ifdef FEATURE_BC260Y_AT_ENABLE
        snprintf(rspStr, ATEC_IND_RESP_128_STR_LEN, "+QIDNSGIP: 565");
#else
		snprintf(rspStr, ATEC_IND_RESP_128_STR_LEN, "+CME ERROR:%d", CME_SOCK_MGR_ERROR_DNS_RESOLVE_FAIL);
#endif
		ret = atcURC(channelId, (CHAR *)rspStr);
    }

    return ret;
}



/****************************************************************************************
*  Process CI ind msg of AT+ECPING
*
****************************************************************************************/
static CmsRetId nmBc26PingInd(UINT16 reqHandle, void *paras)
{
     CmsRetId ret = CMS_FAIL;
    CHAR    indBuf[ATEC_IND_RESP_256_STR_LEN] = {0};
    NmAtiPingResultInd *pPingInd = (NmAtiPingResultInd*)paras;

    UINT8 channelId = AT_GET_HANDLER_CHAN_ID(reqHandle);

    memset(indBuf, 0, sizeof(indBuf));

    if (pPingInd->result == NM_PING_RET_DONE) //success
    {        

        memset(indBuf, 0, sizeof(indBuf));
        snprintf(indBuf, ATEC_IND_RESP_256_STR_LEN,
                 "+QPING: 0,%d,%d,%d,%d,%d,%d",
                  pPingInd->requestNum, pPingInd->responseNum, pPingInd->packetLossRate,
                 pPingInd->minRtt,pPingInd->maxRtt,pPingInd->avgRtt);
    }
    else if (pPingInd->result == NM_PING_RET_ONE_SUCC)
    {
        snprintf(indBuf, ATEC_IND_RESP_256_STR_LEN,
#ifdef FEATURE_BC260Y_AT_ENABLE			
                 "+QPING: 0,%s,%d,%d,%d",
#else
				 "+QPING: 0,\"%s\",%d,%d,%d",
#endif
                 pPingInd->pingDst,pPingInd->payloadLen, pPingInd->minRtt,pPingInd->ttl);
    }    
    else
    {
        snprintf(indBuf, ATEC_IND_RESP_256_STR_LEN,
                 "+QPING: ERROR,%d", pPingInd->result);
    }

    ret = atcURC(channelId, (CHAR *)indBuf);

    return ret;
}



/****************************************************************************************
*  Process CI ind msg of +ECPADDR
*
****************************************************************************************/
static CmsRetId nmNIpInfoInd(UINT16 reqHandle, void *paras)
{
    CHAR    indBuf[ATEC_IND_RESP_128_STR_LEN] = {0};
    NmAtiNetInfoInd *pNetInfoInd = (NmAtiNetInfoInd*)paras;
    NmAtiNetifInfo  *pNetInfo = &(pNetInfoInd->netifInfo);
    UINT8   chanId = CMS_CHAN_1;

    OsaDebugBegin(reqHandle == BROADCAST_IND_HANDLER, reqHandle, BROADCAST_IND_HANDLER, 0);
    OsaDebugEnd();

    if (pNetInfo->netStatus == NM_NETIF_ACTIVATED ||
        pNetInfo->netStatus == NM_NETIF_ACTIVATED_INFO_CHNAGED) //success
    {
        if (pNetInfo->ipType == NM_NET_TYPE_IPV4)
        {
            if(pNetInfo->cause == NM_STATUS_CHANGE_LINK_UP_PDN_IPV4_ONLY )
            {
                snprintf(indBuf, ATEC_IND_RESP_128_STR_LEN,
                     "+NIPINFO: %d,IPV4V6,\"%d.%d.%d.%d\",,1",
                     pNetInfo->ipv4Cid,
                     ((const u8_t*)(&(pNetInfo->ipv4Info.ipv4Addr.addr)))[0],
                     ((const u8_t*)(&(pNetInfo->ipv4Info.ipv4Addr.addr)))[1],
                     ((const u8_t*)(&(pNetInfo->ipv4Info.ipv4Addr.addr)))[2],
                     ((const u8_t*)(&(pNetInfo->ipv4Info.ipv4Addr.addr)))[3]);
            }
            else if(pNetInfo->cause == NM_STATUS_CHANGE_LINK_UP_PDN_SINGLE_ADDRESS_ONLY )
            {
                snprintf(indBuf, ATEC_IND_RESP_128_STR_LEN,
                     "+NIPINFO: %d,IPV4V6,\"%d.%d.%d.%d\",,3",
                     pNetInfo->ipv4Cid,
                     ((const u8_t*)(&(pNetInfo->ipv4Info.ipv4Addr.addr)))[0],
                     ((const u8_t*)(&(pNetInfo->ipv4Info.ipv4Addr.addr)))[1],
                     ((const u8_t*)(&(pNetInfo->ipv4Info.ipv4Addr.addr)))[2],
                     ((const u8_t*)(&(pNetInfo->ipv4Info.ipv4Addr.addr)))[3]);
            }
            else
            {
                snprintf(indBuf, ATEC_IND_RESP_128_STR_LEN,
                     "+NIPINFO: %d,IP,\"%d.%d.%d.%d\"",
                     pNetInfo->ipv4Cid,
                     ((const u8_t*)(&(pNetInfo->ipv4Info.ipv4Addr.addr)))[0],
                     ((const u8_t*)(&(pNetInfo->ipv4Info.ipv4Addr.addr)))[1],
                     ((const u8_t*)(&(pNetInfo->ipv4Info.ipv4Addr.addr)))[2],
                     ((const u8_t*)(&(pNetInfo->ipv4Info.ipv4Addr.addr)))[3]);
             }
        }

        else if (pNetInfo->ipType == NM_NET_TYPE_IPV6)
        {
            if(pNetInfo->cause == NM_STATUS_CHANGE_LINK_UP_PDN_IPV6_ONLY )
            {
                snprintf(indBuf, ATEC_IND_RESP_128_STR_LEN,
                     "+NIPINFO: %d,IPV4V6,,\"%04x:%04x:%04x:%04x:%04x:%04x:%04x:%04x\",2",
                     pNetInfo->ipv6Cid,
                     IP6_ADDR_BLOCK1(&(pNetInfo->ipv6Info.ipv6Addr)),
                     IP6_ADDR_BLOCK2(&(pNetInfo->ipv6Info.ipv6Addr)),
                     IP6_ADDR_BLOCK3(&(pNetInfo->ipv6Info.ipv6Addr)),
                     IP6_ADDR_BLOCK4(&(pNetInfo->ipv6Info.ipv6Addr)),
                     IP6_ADDR_BLOCK5(&(pNetInfo->ipv6Info.ipv6Addr)),
                     IP6_ADDR_BLOCK6(&(pNetInfo->ipv6Info.ipv6Addr)),
                     IP6_ADDR_BLOCK7(&(pNetInfo->ipv6Info.ipv6Addr)),
                     IP6_ADDR_BLOCK8(&(pNetInfo->ipv6Info.ipv6Addr)));

            }
            else if(pNetInfo->cause == NM_STATUS_CHANGE_LINK_UP_PDN_SINGLE_ADDRESS_ONLY )
            {
                snprintf(indBuf, ATEC_IND_RESP_128_STR_LEN,
                     "+NIPINFO: %d,IPV4V6,,\"%04x:%04x:%04x:%04x:%04x:%04x:%04x:%04x\",3",
                     pNetInfo->ipv6Cid,
                     IP6_ADDR_BLOCK1(&(pNetInfo->ipv6Info.ipv6Addr)),
                     IP6_ADDR_BLOCK2(&(pNetInfo->ipv6Info.ipv6Addr)),
                     IP6_ADDR_BLOCK3(&(pNetInfo->ipv6Info.ipv6Addr)),
                     IP6_ADDR_BLOCK4(&(pNetInfo->ipv6Info.ipv6Addr)),
                     IP6_ADDR_BLOCK5(&(pNetInfo->ipv6Info.ipv6Addr)),
                     IP6_ADDR_BLOCK6(&(pNetInfo->ipv6Info.ipv6Addr)),
                     IP6_ADDR_BLOCK7(&(pNetInfo->ipv6Info.ipv6Addr)),
                     IP6_ADDR_BLOCK8(&(pNetInfo->ipv6Info.ipv6Addr)));

            }
            else
            {
                snprintf(indBuf, ATEC_IND_RESP_128_STR_LEN,
                     "+NIPINFO: %d,IPV6,\"%04x:%04x:%04x:%04x:%04x:%04x:%04x:%04x\"",
                     pNetInfo->ipv6Cid,
                     IP6_ADDR_BLOCK1(&(pNetInfo->ipv6Info.ipv6Addr)),
                     IP6_ADDR_BLOCK2(&(pNetInfo->ipv6Info.ipv6Addr)),
                     IP6_ADDR_BLOCK3(&(pNetInfo->ipv6Info.ipv6Addr)),
                     IP6_ADDR_BLOCK4(&(pNetInfo->ipv6Info.ipv6Addr)),
                     IP6_ADDR_BLOCK5(&(pNetInfo->ipv6Info.ipv6Addr)),
                     IP6_ADDR_BLOCK6(&(pNetInfo->ipv6Info.ipv6Addr)),
                     IP6_ADDR_BLOCK7(&(pNetInfo->ipv6Info.ipv6Addr)),
                     IP6_ADDR_BLOCK8(&(pNetInfo->ipv6Info.ipv6Addr)));
            }
        }
        else if (pNetInfo->ipType == NM_NET_TYPE_IPV4V6)
        {
            snprintf(indBuf, ATEC_IND_RESP_128_STR_LEN,
                     "+NIPINFO: %d,IPV4V6,\"%d.%d.%d.%d\", \"%04x:%04x:%04x:%04x:%04x:%04x:%04x:%04x\"",
                     pNetInfo->ipv4Cid,
                     ((const u8_t*)(&(pNetInfo->ipv4Info.ipv4Addr.addr)))[0],
                     ((const u8_t*)(&(pNetInfo->ipv4Info.ipv4Addr.addr)))[1],
                     ((const u8_t*)(&(pNetInfo->ipv4Info.ipv4Addr.addr)))[2],
                     ((const u8_t*)(&(pNetInfo->ipv4Info.ipv4Addr.addr)))[3],
                     IP6_ADDR_BLOCK1(&(pNetInfo->ipv6Info.ipv6Addr)),
                     IP6_ADDR_BLOCK2(&(pNetInfo->ipv6Info.ipv6Addr)),
                     IP6_ADDR_BLOCK3(&(pNetInfo->ipv6Info.ipv6Addr)),
                     IP6_ADDR_BLOCK4(&(pNetInfo->ipv6Info.ipv6Addr)),
                     IP6_ADDR_BLOCK5(&(pNetInfo->ipv6Info.ipv6Addr)),
                     IP6_ADDR_BLOCK6(&(pNetInfo->ipv6Info.ipv6Addr)),
                     IP6_ADDR_BLOCK7(&(pNetInfo->ipv6Info.ipv6Addr)),
                     IP6_ADDR_BLOCK8(&(pNetInfo->ipv6Info.ipv6Addr)));
        }
        else if (pNetInfo->ipType == NM_NET_TYPE_IPV4_IPV6preparing)
        {
            if(pNetInfo->cause == NM_STATUS_CHANGE_RA_TIMEOUT)
            {
                snprintf(indBuf, ATEC_IND_RESP_128_STR_LEN,
                     "+NIPINFO: %d,IPV4V6,\"%d.%d.%d.%d\",,4",
                     pNetInfo->ipv4Cid,
                     ((const u8_t*)(&(pNetInfo->ipv4Info.ipv4Addr.addr)))[0],
                     ((const u8_t*)(&(pNetInfo->ipv4Info.ipv4Addr.addr)))[1],
                     ((const u8_t*)(&(pNetInfo->ipv4Info.ipv4Addr.addr)))[2],
                     ((const u8_t*)(&(pNetInfo->ipv4Info.ipv4Addr.addr)))[3]);
            }
        }
        else if (pNetInfo->ipType == NM_NET_TYPE_IPV6preparing)
        {
            if(pNetInfo->cause == NM_STATUS_CHANGE_RA_TIMEOUT)
            {
                snprintf(indBuf, ATEC_IND_RESP_128_STR_LEN,
                    "+NIPINFO: %d,IPV6,,4",
                    pNetInfo->ipv4Cid);
            }
        }

        if (indBuf[0] != 0)
        {
            for (chanId = CMS_CHAN_1; chanId < CMS_CHAN_NUM; chanId++)
            {
                if (mwGetAtChanConfigItemValue(chanId, MID_WARE_AT_CHAN_IPINFO_RPT_MODE_CFG) == 1)
                {
                    atcURC(chanId, indBuf);
                }
            }
        }
    }

    return CMS_RET_SUCC;
}

INT32 openFd = -1;
extern UINT8 skt_ipaddr_back[5][125];

static CmsRetId nmSKTGetCnf(UINT16 reqHandle, UINT16 primId, UINT16 rc, void *paras)
{
    CmsRetId ret = CMS_FAIL;
    CHAR RspBuf[255];
	//CHAR resBuf[255] = {0};
    memset(RspBuf, 0, sizeof(RspBuf));
    UINT8 channelId = AT_GET_HANDLER_CHAN_ID(reqHandle);

    AtecSktCnf *Conf = (AtecSktCnf *)paras;	

    if(rc == APPL_RET_SUCC)
    {
        switch(primId)
        {

            case APPL_SOCKET_BIND_CNF:
            {
            	break;
            }
            case APPL_SOCKET_DELETE_CNF:
            {
                ret = atcReply(reqHandle, AT_BC26_CLOSE_OK, ATC_SUCC_CODE, (CHAR *)"OK");
                break;
            }
            case APPL_SOCKET_CONNECT_CNF:
            {
            	snprintf(RspBuf,255,"\r\n\r\n+QIOPEN: %d,0\r\n",openFd);				
                ret = atcReply(reqHandle, AT_RC_NO_RESULT, ATC_SUCC_CODE, RspBuf);
               //  ret = atcURC(channelId, RspBuf);
            	break;
            }
			case APPL_SOCKET_CREATE_CNF:
            {
              // ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
              openFd = Conf->cnfBody.fd;
               break;
            }
            case APPL_SOCKET_STATUS_CNF:
            {
				GentSktSockStatus *ConfBc26 = (GentSktSockStatus *)paras;
            	UINT8 connectStatus;
				CHAR  type[5] ={0};

				if(ConfBc26->type == 2)
				{
					snprintf(type,5,"TCP");
				}
				else if(ConfBc26->type == 1)
				{
					snprintf(type,5,"UDP");
				}
//******kt change bug for bc260y 2022-12-07***start******/
#ifdef FEATURE_BC260Y_AT_ENABLE
				sprintf(RspBuf, "+QISTATE: %d,\"%s\",\"%s\",%d,%d,%d,%d,%d", ConfBc26->socketId,type,skt_ipaddr_back[ConfBc26->socketId],ConfBc26->remotePort,ConfBc26->localPort,ConfBc26->status-1,0,1);
#else
                sprintf(RspBuf, "+QSTATUS: %d,\"%s\",%s,%d,%d,%d,%d,%d", ConfBc26->socketId,type,inet_ntoa(ConfBc26->remoteAddr),ConfBc26->remotePort,ConfBc26->localPort,ConfBc26->status-1,1,1);
#endif
//******kt change bug for bc260y 2022-12-07***end******/

				ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)RspBuf);
                break;
            }
			case APPL_SOCKET_STATUS_CNF_ALL:
			{
				CmsSockMgrContext *ConfBc26 = (CmsSockMgrContext *)paras;
				UINT8 connectStatus;
				CHAR  type[5] ={0};
				if(ConfBc26 == NULL)
				{
//******kt change bug for bc260y 2022-12-07***start******/  
#ifdef FEATURE_BC260Y_AT_ENABLE
					ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, "+QISTATE:");
#else
                	ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, "+QSTATUS:");
#endif
//******kt change bug for bc260y 2022-12-07***end******/

					break;
				}
				while(ConfBc26 !=NULL)
				{
					if(ConfBc26->type == 2)
					{
						snprintf(type,5,"TCP");
					}
					else if(ConfBc26->type == 1)
					{
						snprintf(type,5,"UDP");
					}
//******kt change bug for bc260y 2022-12-07***start******/  
#ifdef FEATURE_BC260Y_AT_ENABLE
					snprintf(RspBuf+strlen(RspBuf),255-strlen(RspBuf), "+QISTATE: %d,\"%s\",\"%s\",%d,%d,%d,%d,%d\r\n", ConfBc26->sockId,type,skt_ipaddr_back[ConfBc26->sockId],ConfBc26->remotePort,0,ConfBc26->status-1,0,1);
#else					
					snprintf(RspBuf+strlen(RspBuf),255-strlen(RspBuf), "+QSTATUS: %d,\"%s\",%s,%d,%d,%d,%d,%d\r\n", ConfBc26->sockId,type,inet_ntoa(ConfBc26->remoteAddr),ConfBc26->remotePort,ConfBc26->localPort,ConfBc26->status-1,1,1);
#endif
//******kt change bug for bc260y 2022-12-07***end******/

					//strcat(resBuf,RspBuf);
					ConfBc26 = ConfBc26->next;
				}
                ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)RspBuf);
				break;
			}
			case APPL_SOCKET_STATUS_CNF_NULL:
			{
					
//******kt change bug for bc260y 2022-12-07***start******/ 				
#ifdef FEATURE_BC260Y_AT_ENABLE
				snprintf(RspBuf,255,"+QISTATE:");
                ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
#else
				snprintf(RspBuf,255,"+QSTATUS:");
				ret = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, RspBuf);
#endif
//******kt change bug for bc260y 2022-12-07***end******/
				break;
			}
			case APPL_SOCKET_SEND_CNF:
            {
            	ret = atcReply(reqHandle, AT_BC26_SEND_OK, ATC_SUCC_CODE, (CHAR *)"OK");
                break;
            }
            default:
            {
                ECOMM_TRACE(UNILOG_ATCMD_SOCK, nmSKTGetCnf_1, P_ERROR, 1, "nmSKTGetCnf invalid primId %d", primId);
                break;;
            }

        }
    }
    else if(rc == APPL_RET_FAIL)
    {
        switch(primId)
        {
        	
			case APPL_SOCKET_CREATE_CNF:
			{
			    snprintf(RspBuf,255,"\r\n\r\n+QIOPEN: %d,566\r\n",Conf->cnfBody.errCode);				
                ret = atcReply(reqHandle, AT_RC_NO_RESULT, ATC_SUCC_CODE, RspBuf); 	
				break;
			}
            case APPL_SOCKET_BIND_CNF:
            case APPL_SOCKET_CONNECT_CNF:
            {
             	snprintf(RspBuf,255,"\r\n\r\n+QIOPEN: %d,566\r\n",openFd);				
                ret = atcReply(reqHandle, AT_RC_NO_RESULT, ATC_SUCC_CODE, RspBuf); 
				break;            	
            }
			case APPL_SOCKET_DELETE_CNF:
			{
				if(Conf->cnfBody.errCode == CME_SOCK_MGR_ERROR_NO_FIND_CLIENT)
				{
					ret = atcReply(reqHandle, AT_BC26_CLOSE_OK, ATC_SUCC_CODE, (CHAR *)"OK");
				}
				else
				{
					ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( Conf->cnfBody.errCode), NULL);
				}
				break;
			}
            case APPL_SOCKET_SEND_CNF:				            
            case APPL_SOCKET_STATUS_CNF:
            {
                ret = atcReply(reqHandle, AT_RC_SOCKET_ERROR, ( Conf->cnfBody.errCode), NULL);
                break;
            }
            default:
            {
                ECOMM_TRACE(UNILOG_ATCMD_SOCK, nmSKTGetCnf_2, P_ERROR, 1, "nmSKTGetCnf invalid primId %d", primId);
                break;
            }

        }

    }
    else
    {
        ECOMM_TRACE(UNILOG_ATCMD_SOCK, nmSKTGetCnf_3, P_ERROR, 1, "nmSKTGetCnf invalid result %d", rc);
    }

    return ret;
}


static CmsRetId nmBc26SntpInd(UINT16 reqHandle, void *paras)
{
	CmsRetId ret = CMS_FAIL;
	CHAR	indBuf[ATEC_IND_RESP_128_STR_LEN] = {0};
	struct tm gtCurr;
	NmAtiSntpResultInt *pNmInd = (NmAtiSntpResultInt*)paras;

	UINT8 channelId = AT_GET_HANDLER_CHAN_ID(reqHandle);

	if (pNmInd->result == SNTP_RESULT_OK) //ECIPERF END SUCC
	{
		ECOMM_TRACE(UNILOG_ATCMD_SOCK, nmSntpInd_1, P_INFO, 3, "nmSntpInd success,aotu sync %u, time %u, us %u", pNmInd->autoSync, pNmInd->time, pNmInd->us);
		if(pNmInd->autoSync)
		{
			if(OsaTimerSync(SNTP_TIME_SRC, SET_LOCAL_TIME, pNmInd->time, pNmInd->us, 0) == CMS_RET_SUCC)
			{
				//OsaTimerSync has set the flag
				//if(mwGetTimeSyncFlag()==FALSE)
				//{
				//	  mwSetTimeSyncFlag(TRUE);
				//}
			}
		}

		gmtime_ec((time_t *)&(pNmInd->time), &gtCurr);

#ifdef FEATURE_BC260Y_AT_ENABLE        		
		snprintf(indBuf, ATEC_IND_RESP_128_STR_LEN, "+QNTP: 0,\"%02d/%02d/%02d,%02d:%02d:%02d\"",gtCurr.tm_year+1900,gtCurr.tm_mon,gtCurr.tm_mday,
#else
		snprintf(indBuf, ATEC_IND_RESP_128_STR_LEN, "+QNTP: %02d/%02d/%02d,%02d:%02d:%02d",gtCurr.tm_year+1900,gtCurr.tm_mon,gtCurr.tm_mday,
#endif
		gtCurr.tm_hour,gtCurr.tm_min,gtCurr.tm_sec);
	}
	else //fail
	{
		snprintf((char *)indBuf, ATEC_IND_RESP_128_STR_LEN, "+QNTP: ERROR: %d", pNmInd->result);
	}

	ret = atcURC(channelId, (CHAR *)indBuf);

	return ret;
}




static CmsRetId nmSKTGetInd(UINT16 reqHandle, UINT16 primId, void *paras)
{
    CmsRetId ret = CMS_FAIL;

    UINT8 channelId = AT_GET_HANDLER_CHAN_ID(reqHandle);

    if(paras == NULL)
    {
       ECOMM_TRACE(UNILOG_ATCMD_SOCK, nmSKTGetInd_1, P_ERROR, 0, "nmSKTGetInd invalid paras");
       return ret;
    }

    switch(primId)
    {
        case APPL_SOCKET_ERROR_IND:
            ret = atcURC(channelId, (CHAR*)paras);
            break;
        case APPL_SOCKET_RCV_IND:
        {
            CHAR *buf;
            CHAR *strBuf;
            AtecSktDlInd *dlInd;
            dlInd = (AtecSktDlInd *)paras;
            buf = (CHAR *)malloc(dlInd->len*2+32);
            if(buf)
            {
                strBuf = (CHAR *)malloc(dlInd->len*2+1);
                if(strBuf)
                {
                    memset(buf, 0, dlInd->len*2+32);
                    memset(strBuf, 0, dlInd->len*2+1);
					BC26SocketCfg  *bc26Cfg = getBc26SockCfg();
					if(bc26Cfg->recv_format == 0)
					{
						if(bc26Cfg->view_mode == 0)
						{							
							// ******************************  MeiG KT add for BC260Y 2022.09.01  start ******************************
							int dataLen = 0;
							//sprintf(buf, "+QIURC: \"recv\",%d,%d,", dlInd->fd, dlInd->len);
							snprintf(buf, dlInd->len*2+32, "\r\n+QIURC: \"recv\",%d,%d,\"", dlInd->fd, dlInd->len);
							dataLen+=strlen(buf);
							
							memcpy(buf+dataLen,dlInd->data,dlInd->len);
							dataLen+= dlInd->len;
							memcpy(buf+dataLen, "\"\r\n", 3);
                    		dataLen += 3;	

							#if 0
							int dataLen = 0;
							sprintf(buf, "+QIURC: \"recv\",%d,%d,", dlInd->fd, dlInd->len);
							dataLen+=strlen(buf);
						
							sprintf(buf+dataLen, "\"");
							dataLen++;
							
							memcpy(buf+dataLen,dlInd->data,dlInd->len);
								dataLen+= dlInd->len;
								
							sprintf(buf+dataLen, "\"");
							ret = atcURC(channelId, buf);	
							#endif
	                        
							AtChanEntityP pAtChanEty = atcGetEntityById(channelId);					
							ret = atcSendRawRespStr(pAtChanEty, buf,dataLen);
						}
						else
						{
	                        snprintf(buf, dlInd->len*2+32, "\r\n+QIURC: \"recv\",%d,%d,\"%s\"", dlInd->fd, dlInd->len, dlInd->data);
	                        ret = atcURC(channelId, buf);							
						}
					}
					else if(bc26Cfg->recv_format == 1)
					{
						if (cmsHexToHexStr((CHAR *)strBuf, dlInd->len*2+1, dlInd->data, dlInd->len) > 0)
	                    {
							if(bc26Cfg->view_mode == 0)
							{
		                        //snprintf(buf, dlInd->len*2+28, "+SKTRECV: %d,%d,\"%s\"", dlInd->fd, dlInd->len, strBuf);
		                        
		                        //******kt change bug for bc260y 2022-10-8********start****/				
								#ifdef FEATURE_BC260Y_AT_ENABLE
								snprintf(buf, dlInd->len*2+32, "\r\n+QIURC: \"recv\",%d,%d,\"%s\"", dlInd->fd, dlInd->len, strBuf);
								#else
		                        snprintf(buf, dlInd->len*2+32, "\r\n+QIURC: \"recv\" %d,%d\r\n\"%s\"", dlInd->fd, dlInd->len, strBuf);
								#endif
								//******kt change bug for bc260y 2022-10-8********start****/
								
		                        ret = atcURC(channelId, buf);								
							}
							else
							{
		                        //snprintf(buf, dlInd->len*2+28, "+SKTRECV: %d,%d,\"%s\"", dlInd->fd, dlInd->len, strBuf);                        
		                        snprintf(buf, dlInd->len*2+32, "\r\n+QIURC: \"recv\",%d,%d,\"%s\"", dlInd->fd, dlInd->len, strBuf);
		                        ret = atcURC(channelId, buf);									
							}

	                    }	
					}
                    free(buf);
                    free(strBuf);
                }
                else
                {
                    ECOMM_TRACE(UNILOG_ATCMD_SOCK, nmSKTGetInd_2, P_ERROR, 0, "nmSKTGetInd malloc fail");
                    free(buf);
                }
            }
            else
            {
                ECOMM_TRACE(UNILOG_ATCMD_SOCK, nmSKTGetInd_3, P_ERROR, 0, "nmSKTGetInd malloc fail");
            }
            break;
        }
        default:
        {
            ECOMM_TRACE(UNILOG_ATCMD_SOCK, nmSKTGetInd_4, P_ERROR, 1, "nmSKTGetInd invalid primId %d", primId);
            break;
        }
    }
    return ret;
}

#define __DEFINE_STATIC_VARIABLES__ //just for easy to find this position in SS

/******************************************************************************
 * nmCmsCnfHdrList
 * const table, should store in FLASH memory
******************************************************************************/
static const ApplCnfFuncMapList nmBc26ApplCnfHdrList[] =
{
    {NM_ATI_ASYNC_GET_DNS_CNF,          nmBc26DNSGetCnf},

    {NM_ATI_PRIM_END, PNULL}    /* this should be the last */
};

/******************************************************************************
 * nmCmsIndHdrList
 * const table, should store in FLASH memory
******************************************************************************/
static const ApplIndFuncMapList nmBc26ApplIndHdrList[] =
{
    {NM_ATI_PING_RET_IND,               nmBc26PingInd},
    {NM_ATI_NET_INFO_IND,               nmNIpInfoInd},    
    {NM_ATI_SNTP_RET_IND,               nmBc26SntpInd},
    {NM_ATI_PRIM_END, PNULL}    /* this should be the last */
};


/******************************************************************************
 ******************************************************************************
 * EXTERNAL/GLOBAL FUNCTION
 ******************************************************************************
******************************************************************************/
#define __DEFINE_GLOBAL_FUNCTION__ //just for easy to find this position in SS


/*
*/
void atTcpIpProcBc26NmApplCnf(CmsApplCnf *pApplCnf)
{
    ApplCnfHandler  applCnfHdr = PNULL;
    UINT32  primId = pApplCnf->header.primId;
    UINT32  tmpIdx = 0;

    while (nmBc26ApplCnfHdrList[tmpIdx].primId != NM_ATI_PRIM_END)
    {
        if (nmBc26ApplCnfHdrList[tmpIdx].primId == primId)
        {
            applCnfHdr = nmBc26ApplCnfHdrList[tmpIdx].applCnfHdr;
            break;
        }
        tmpIdx++;
    }

    if (applCnfHdr != PNULL)
    {
        (*applCnfHdr)(pApplCnf->header.srcHandler, pApplCnf->header.rc, pApplCnf->body);
    }

    return;
}


void atTcpIpProcBc26NmApplInd(CmsApplInd *pApplInd)
{
    ApplIndHandler  applIndHdr = PNULL;
    UINT32  primId = pApplInd->header.primId;
    UINT32  tmpIdx = 0;

    while (nmBc26ApplIndHdrList[tmpIdx].primId != NM_ATI_PRIM_END)
    {
        if (nmBc26ApplIndHdrList[tmpIdx].primId == primId)
        {
            applIndHdr = nmBc26ApplIndHdrList[tmpIdx].applIndHdr;
            break;
        }
        tmpIdx++;
    }

    //CmsRetId (*ApplIndHandler)(UINT16 indHandle, void *paras)
    if (applIndHdr != PNULL)
    {
        (*applIndHdr)(pApplInd->header.reqHandler, pApplInd->body);
    }

    return;
}
void atTcpIpProcBc26SktApplCnf(CmsApplCnf *pApplCnf)
{
    nmSKTGetCnf(pApplCnf->header.srcHandler, pApplCnf->header.primId, pApplCnf->header.rc, pApplCnf->body);
}

void atTcpIpProcBc26SktApplInd(CmsApplInd *pApplInd)
{
    nmSKTGetInd(pApplInd->header.reqHandler, pApplInd->header.primId, pApplInd->body);
}

