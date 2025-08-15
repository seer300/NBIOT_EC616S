/******************************************************************************
 * (C) Copyright 2018 EIGENCOMM International Ltd.
 * All Rights Reserved
*******************************************************************************
 *  Filename: ps_ps_if.h
 *
 *  Description: API interface for PS service
 *
 *  History:
 *
 *  Notes:
 *
******************************************************************************/
#ifndef __PS_PS_IF_H__
#define __PS_PS_IF_H__
#include "netmgr.h"
#include "cmicomm.h"
#include "cmips.h"
#include "cms_util.h"


/******************************************************************************
 *****************************************************************************
 * MARCO
 *****************************************************************************
******************************************************************************/

#define PSIL_PS_PDP_IP_V6_SIZE      128
#define PSIL_PS_PDP_IPV4_SIZE       16
#define PSIL_IPV4_SUBNETMUX_MAX_LEN     32


#define PP_PS_PDP_IP_ADDR_STR_SIZE          128

/******************************************************************************
 *****************************************************************************
 * ENUM
 *****************************************************************************
******************************************************************************/


/******************************************************************************
 *****************************************************************************
 * STRUCT
 *****************************************************************************
******************************************************************************/


/******************************************************************************
 *****************************************************************************
 * API
 *****************************************************************************
******************************************************************************/
CmsRetId psDeleteCGDCONTContext(UINT32 atHandle, UINT32 dwContextID);
CmsRetId psSetAttachState(UINT32 atHandle, BOOL fAttached);
CmsRetId psGetAttachState(UINT32 atHandle);
CmsRetId psGetGPRSContextActivatedList(UINT32 atHandle);
CmsRetId psSetBearerActState(UINT32 atHandle, INT32 cid, INT32 state);
CmsRetId psEnterDataState(UINT32 atHandle, UINT8 cid);
CmsRetId psSetCdgcont(UINT32 atHandle, DefineBearerCtxInfo* ctxInfo);
CmsRetId psGetCGCONTRDPCaps(UINT32 atHandle);
CmsRetId psGetCGCONTRDPParam(UINT32 atHandle, UINT32 cid);
CmsRetId psGetAllCGCONTRDPParam(UINT32 atHandle);
CmsRetId psQueryERegOption(UINT32 atHandle);
CmsRetId psGetERegStatus(UINT32 atHandle);
CmsRetId psGetCGTFT(UINT32 atHandle);
CmsRetId psDeleteTft(UINT32 atHandle, INT32 cid);
CmsRetId psSetTftFilter(UINT32 atHandle, const CmiPsPacketFilter *tftFilter);
CmsRetId psSendUserData(UINT32 atHandle, INT32 cid, INT32 dataStrLen, UINT8 *pStrdata, INT32 rai, INT32 typeOfUserData, BOOL isCSODCP);
CmsRetId psSetAttBear(UINT32 atHandle, AttachedBearCtxPreSetParam * param);
CmsRetId psGetATTBEAR(UINT32 atHandle);
CmsRetId psCGCMODGetActiveCidList (UINT32 atHandle);
CmsRetId psModBearerCtxReq (UINT32 atHandle, UINT32 cid);
CmsRetId psGetCGDCONTCid (UINT32 atHandle);
CmsRetId psSetCGEQOSQualityService (UINT32 atHandle, const CmiPsEpsQosParams* params);
CmsRetId psDeleteCGEQOSQualityService (UINT32 atHandle, UINT32 cid);
CmsRetId psGetCGEQOSQualityService (UINT32 atHandle);
CmsRetId psGetCGEQOSRDPCapsQos(UINT32 atHandle);
CmsRetId psSetCGEQOSRDPQualityService(UINT32 atHandle, UINT32 cid, BOOL bGetAll);
CmsRetId psSetRTDCP(UINT32 atHandle, INT32 reporting);
CmsRetId psGetCurRTDCP(UINT32 atHandle);
CmsRetId psSetCGAUTH(UINT32 atHandle,INT32 cid,INT32 authPort,UINT8* userId,UINT8 userIdLength, UINT8* password,UINT8 passwordLength);
CmsRetId psGetCGAUTH(UINT32 atHandle);
CmsRetId psSetCIPCA(UINT32 atHandle,INT32 n,INT32 attach);
CmsRetId psGetCIPCA(UINT32 atHandle);
CmsRetId psGetCGAPNRCCid(UINT32 atHandle);
CmsRetId psGetCGAPNRC(UINT32 atHandle, INT32 cid, BOOL bGetAll);
//CmsRetId psSetAllCGAPNRC(UINT32 atHandle);
CmsRetId psSetECCIOTPLANE(UINT32 atHandle,INT32 plane);
CmsRetId psGetPDPAddrCid(UINT32 atHandle);
CmsRetId psGetPDPAddr(UINT32 atHandle, INT32 cid, BOOL bGetAll);
CmsRetId psGetCSCON(UINT32 atHandle);
CmsRetId psSendNoMorePsDataReq(UINT32 atHandle);
CmsRetId psGetCEER(UINT32 atHandle);
CmsRetId psGetECESMEMM(UINT32 atHandle);


void psSetNetMaskStr(UINT8 addrType, int maskLen, char *maskStr);
void psUint8IpAddrToStr(UINT8 addrType, UINT8 *valData, CHAR *ippStr);
void psUint8Ipv4AddrToStr(UINT8 *addrData, CHAR *ippStr);
void psUint8Ipv6AddrToStr(UINT8 addrType, UINT8 *ipUint8Addr, CHAR *ippStr);

void psPdpTypeToStr(UINT8 pdpType, char  *typeStr);

BOOL psBeAllZero(const UINT8 *ArrayName, UINT8 Length);
void  psGetCGCONTRDPCapsSync(void *msg);
void  psGetERegStatusSync(void *msg);
void psGetCGCONTRDPParamSync(void *msg);

#endif

