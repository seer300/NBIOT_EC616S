/******************************************************************************
 * (C) Copyright 2018 EIGENCOMM International Ltd.
 * All Rights Reserved
*******************************************************************************
 *  Filename: atec_tcpip.h
 *
 *  Description:
 *
 *  History:
 *
 *  Notes:
 *
******************************************************************************/
#ifndef _ATEC_TCPIP_H
#define _ATEC_TCPIP_H

#include "at_util.h"
#include "at_sock_entity.h"

#define REF_MAX_URL_IPADDR_LEN                    255

/* AT+NPING */
#define QPING_0_DEC_MIN                 1 
#define QPING_0_DEC_MAX                 1			//1-3, only 1
#define QPING_1_STR_MAX_LEN              REF_MAX_URL_IPADDR_LEN
#define QPING_1_STR_DEF                  NULL
#define QPING_2_TIMEOUT_MIN              1
#define QPING_2_TIMEOUT_MAX              255
#define QPING_2_TIMEOUT_DEF              4
#define QPING_3_COUNT_MIN                1
#define QPING_3_COUNT_MAX                10  
#define QPING_3_COUNT_DEF                4

#ifdef FEATURE_BC260Y_AT_ENABLE   
#define QPING_4_PAYLOAD_MIN              32
#define QPING_4_PAYLOAD_MAX              1500
#define QPING_4_PAYLOAD_DEF              32
#else
#define QPING_4_PAYLOAD_MIN              32
#define QPING_4_PAYLOAD_MAX              200
#define QPING_4_PAYLOAD_DEF              32
#endif

/* AT+QIDNSCFG */
#define QIDNSCFG_DNS_NUM                      4

#define QIDNSCFG_DNS_STR_MAX_LEN              64
#define QIDNSCFG_DNS_STR_DEF                  PNULL
#define ATEC_QIDNSCFG_GET_CNF_STR_LEN        256
#define ATEC_QIDNSCFG_GET_CNF_TMP_STR_LEN    50



/* AT+QDNS */
#define QDNS_0_MODE_MIN                  0
#define QDNS_0_MODE_MAX                  2
#define QDNS_0_MODE_DEF                  0
#define QDNS_1_STR_MAX_LEN              REF_MAX_URL_IPADDR_LEN
#define QDNS_1_STR_DEF                  NULL

/* AT+QIDNSCFG */
#define QIDNSCFG_0_MODE_MIN				1
#define QIDNSCFG_0_MODE_MAX				1
#define QIDNSCFG_0_MODE_DEF				1


#define QIDNSCFG_DNS_NUM                      4

#define QIDNSCFG_DNS_STR_MAX_LEN              64
#define QIDNSCFG_DNS_STR_DEF                  PNULL
#define ATEC_QIDNSCFG_GET_CNF_STR_LEN         256
#define ATEC_QIDNSCFG_GET_CNF_TMP_STR_LEN     50

/* AT+NIPINFO */
#define NIPINFO_0_MODE_MIN                  0
#define NIPINFO_0_MODE_MAX                  1
#define NIPINFO_0_MODE_DEF                  0

/* AT+QIOPEN */
#define QIOPEN_0_MODE_MIN					1
#define QIOPEN_0_MODE_MAX					1
#define QIOPEN_0_MODE_DEF					1
#define QIOPENY_0_MODE_MIN					0
#define QIOPENY_0_MODE_MAX					0
#define QIOPENY_0_MODE_DEF					0

#define QIOPEN_1_MODE_MIN					0
#define QIOPEN_1_MODE_MAX					4
#define QIOPEN_1_MODE_DEF					0
#define QIOPEN_2_STR_MAX_LEN				128
#define QIOPEN_2_STR_DEF					NULL
#define QIOPEN_3_STR_MAX_LEN				128
#define QIOPEN_3_STR__DEF					NULL
#define QIOPEN_4_MODE_MIN					1
#define QIOPEN_4_MODE_MAX					65535
#define QIOPEN_4_MODE_DEF					1
#define QIOPEN_5_MODE_MIN					0
#define QIOPEN_5_MODE_MAX					65535
#define QIOPEN_5_MODE_DEF					0
#define QIOPEN_6_MODE_MIN					1
#define QIOPEN_6_MODE_MAX					1
#define QIOPEN_6_MODE_DEF					1
#define QIOPEN_7_MODE_MIN					0
#define QIOPEN_7_MODE_MAX					1
#define QIOPEN_7_MODE_DEF					0

/* AT+QISTATE */
#define QISTATE_0_MODE_MIN					0
#define QISTATE_0_MODE_MAX					1
#define QISTATE_0_MODE_DEF					0
#define QISTATE_1_MODE_MIN					0
#define QISTATE_1_MODE_MAX					4				
#define QISTATE_1_MODE_DEF					0

/* AT+QICLOSE*/
#define QICLOSE_0_MODE_MIN					0
#define QICLOSE_0_MODE_MAX					4
#define QICLOSE_0_MODE_DEF					0

/* AT+QISENDEX*/
#define QISENDEX_0_MODE_MIN					0
#define QISENDEX_0_MODE_MAX					4
#define QISENDEX_0_MODE_DEF					0
#define QISENDEX_1_MODE_MIN					0
#define QISENDEX_1_MODE_MAX					512
#define QISENDEX_1_MODE_DEF					0
#define QISENDEX_2_STR_MAX_LEN  		512
#define QISENDEX_2_STR_DEF				0


/* AT+QIDNSGIP */
#define QIDNSGIP_0_MODE_MIN					1
#define QIDNSGIP_0_MODE_MAX					1
#define QIDNSGIP_0_MODE_DEF					1
#define QIDNSGIP_1_STR_MAX_LEN  			128
#define QIDNSGIP_1_STR_DEF					NULL

/*AT+QNTP*/
#define QNTP_DEC_0_MIN                  1
#define QNTP_DEC_0_MAX                  1
#define QNTP_DEC_0_DEF                  1
#define QNTP_1_STR_MAX_LEN              255
#define QNTP_1_STR_DEF                  NULL
#define QNTP_DEC_2_MIN                  0
#define QNTP_DEC_2_MAX                  AT_SOC_PORT_MAX
#define QNTP_DEC_2_DEF                  0
#define QNTP_DEC_3_MIN                  0
#define QNTP_DEC_3_MAX                  1
#define QNTP_DEC_3_DEF                  0

/*AT+QIRD*/
#define QIRD_0_SOCKET_ID_MIN                 0
#define QIRD_0_SOCKET_ID_MAX                 4
#define QIRD_0_SOCKET_ID_DEF                 0
#define QIRD_1_LENGTH_ID_MIN                 1
#define QIRD_1_LENGTH_ID_MAX                 512
#define QIRD_1_LENGTH_ID_DEF                 0

/*AT+QISWTMD*/
#define QISWTMD_0_SOCKET_ID_MIN                 0
#define QISWTMD_0_SOCKET_ID_MAX                 4
#define QISWTMD_0_SOCKET_ID_DEF                 0
#define QISWTMD_1_DEC_MIN                 1
#define QISWTMD_1_DEC_MAX                 1
#define QISWTMD_1_DEC_DEF                 1


CmsRetId  nmQPING(const AtCmdInputContext *pAtCmdReq);
CmsRetId  nmQDNS(const AtCmdInputContext *pAtCmdReq);
CmsRetId  nmQIDNSCFG(const AtCmdInputContext *pAtCmdReq);

CmsRetId  nmNIPINFO(const AtCmdInputContext *pAtCmdReq);
CmsRetId  nmQIOPEN(const AtCmdInputContext *pAtCmdReq);
CmsRetId  nmQICLOSE(const AtCmdInputContext *pAtCmdReq);
CmsRetId  nmQISTATE(const AtCmdInputContext *pAtCmdReq);
CmsRetId  nmQISEND(const AtCmdInputContext *pAtCmdReq);
CmsRetId  nmQISENDEX(const AtCmdInputContext *pAtCmdReq);
CmsRetId  nmQIDNSGIP(const AtCmdInputContext *pAtCmdReq);
CmsRetId  nmQNTP(const AtCmdInputContext *pAtCmdReq);
CmsRetId  nmQIRD(const AtCmdInputContext *pAtCmdReq);
CmsRetId  nmQIGETERROR(const AtCmdInputContext *pAtCmdReq);
CmsRetId  nmQISWTMD(const AtCmdInputContext *pAtCmdReq);
CmsRetId  nmQICFG(const AtCmdInputContext *pAtCmdReq);




CmsRetId nmBc26SocketInputData(UINT8 chanId, UINT8 *pInput, UINT16 length);
CmsRetId nmBc26AtSocketSend(AtSocketSendInfo *pSendInfo);













#endif

