/******************************************************************************

*(C) Copyright 2018 EIGENCOMM International Ltd.

* All Rights Reserved

******************************************************************************
*  Filename: atec_lwm2m.h
*
*  Description:
*
*  History:
*
*  Notes:
*
******************************************************************************/
#ifndef _ATEC_BC26_LWM2M_H
#define _ATEC_BC26_LWM2M_H

#include "at_util.h"

/* AT+LWM2MCREATE */
#define LWM2MQCFG_0_STR_MAX_LEN              40
#define LWM2MQCFG_0_STR_DEF                  NULL
#define LWM2MQCFG_1_MODE_MIN                        0
#define LWM2MQCFG_1_MODE_MAX                        1
#define LWM2MQCFG_1_MODE_DEFAULT                    0



/* AT+LWM2MCONFIG */
#define LWM2MCONFIG_0_BOOT_MIN              0
#define LWM2MCONFIG_0_BOOT_DEF          0
#define LWM2MCONFIG_0_BOOT_MAX              0
#define LWM2MCONFIG_1_SERVER_STR_MAX_LEN              40
#define LWM2MCONFIG_1_SERVER_STR_DEF                  NULL
#define LWM2MCONFIG_2_PORT_MIN                        1024
#define LWM2MCONFIG_2_PORT_MAX                        65535
#define LWM2MCONFIG_2_PORT_DEF                        5683
#define LWM2MCONFIG_3_ENDPOINT_STR_MAX_LEN          32
#define LWM2MCONFIG_3_ENDPOINT_STR_DEF              NULL
#define LWM2MCONFIG_4_LIFETIME_MIN                    0xF
#define LWM2MCONFIG_4_LIFETIME_MAX                    0xFFFFFFF
#define LWM2MCONFIG_4_LIFETIME_DEF                    0
#define LWM2MCONFIG_5_SECURITY_MIN                   0
#define LWM2MCONFIG_5_SECURITY_MAX                   3
#define LWM2MCONFIG_5_SECURITY_DEF                   3
#define LWM2MCONFIG_6_PSKID_STR_MAX_LEN             32
#define LWM2MCONFIG_6_PSKID_STR_DEF                 NULL
#define LWM2MCONFIG_7_PSK_STR_MAX_LEN                 32
#define LWM2MCONFIG_7_PSK_STR_DEF                     NULL

/* AT+LWM2MDELETE */
#define LWM2MDELETE_0_CLIENTID_MIN                   0
#define LWM2MDELETE_0_CLIENTID_MAX                   0
#define LWM2MDELETE_0_CLIENTID_DEF                   0

/* AT+LWM2MADDOBJ */
#define LWM2MADDOBJ_0_ID_MIN                   0
#define LWM2MADDOBJ_0_ID_MAX                   0
#define LWM2MADDOBJ_0_ID_DEF                   0
#define LWM2MADDOBJ_1_OBJID_MIN                   0
#define LWM2MADDOBJ_1_OBJID_MAX                   0xFFFF
#define LWM2MADDOBJ_1_OBJID_DEF                   0
#define LWM2MADDOBJ_2_INSTID_MIN               0
#define LWM2MADDOBJ_2_INSTID_MAX               0xFFFF
#define LWM2MADDOBJ_2_INSTID_DEF               0
#define LWM2MADDOBJ_3_RESOURCECOUNT_MIN           1
#define LWM2MADDOBJ_3_RESOURCECOUNT_MAX           0xFF
#define LWM2MADDOBJ_3_RESOURCECOUNT_DEF           0
#define LWM2MADDOBJ_4_RESID_STR_MAX_LEN        32
#define LWM2MADDOBJ_4_RESID_STR_DEF            NULL

/* AT+LWM2MDELOBJ */
#define LWM2MDELOBJ_0_ID_MIN                   0
#define LWM2MDELOBJ_0_ID_MAX                   0
#define LWM2MDELOBJ_0_ID_DEF                   0
#define LWM2MDELOBJ_1_OBJID_MIN                   0
#define LWM2MDELOBJ_1_OBJID_MAX                   0xFFFF
#define LWM2MDELOBJ_1_OBJID_DEF                   0

/* AT+QLARDRSP */
#define LWM2MRDRSP_0_ID_MIN                   0
#define LWM2MRDRSP_0_ID_MAX                   0
#define LWM2MRDRSP_0_ID_DEF                   0
#define LWM2MRDRSP_1_RESULT_MIN                   1
#define LWM2MRDRSP_1_RESULT_MAX                   15
#define LWM2MRDRSP_1_RESULT_DEF                   1

#define LWM2MRDRSP_2_OBJID_MIN                   0
#define LWM2MRDRSP_2_OBJID_MAX                   0xFFFF
#define LWM2MRDRSP_2_OBJID_DEF                   0
#define LWM2MRDRSP_3_INSTID_MIN               0
#define LWM2MRDRSP_3_INSTID_MAX               0xFFFF
#define LWM2MRDRSP_3_INSTID_DEF               0
#define LWM2MRDRSP_4_RESOURCEID_MIN               0
#define LWM2MRDRSP_4_RESOURCEID_MAX               0xFFFF
#define LWM2MRDRSP_4_RESOURCEID_DEF               0
#define LWM2MRDRSP_5_TYPE_MIN                 1
#define LWM2MRDRSP_5_TYPE_MAX                 (VALUE_TYPE_UNKNOWN-1)
#define LWM2MRDRSP_5_TYPE_DEF                 1
#define LWM2MRDRSP_6_LEN_MIN                     1
#define LWM2MRDRSP_6_LEN_MAX                     40
#define LWM2MRDRSP_6_LEN_DEF                     0
#define LWM2MRDRSP_7_VALUE_MAX_LEN            LWM2MREADCONF_5_LEN_MAX
#define LWM2MRDRSP_7_VALUE_DEF                NULL
#define LWM2MRDRSP_8_INDEX_MIN                   0
#define LWM2MRDRSP_8_INDEX_MAX                   0
#define LWM2MRDRSP_8_INDEX_DEF                   0


/* AT+QLAWRRSP */
#define LWM2MWRRSP_0_ID_MIN                   0
#define LWM2MWRRSP_0_ID_MAX                   0
#define LWM2MWRRSP_0_ID_DEF                   0
#define LWM2MWRRSP_1_RET_MIN                2
#define LWM2MWRRSP_1_RET_MAX                14
#define LWM2MWRRSP_1_RET_DEF                2

/* AT+QLAEXERSP */
#define LWM2MEXERSP_0_ID_MIN                   0
#define LWM2MEXERSP_0_ID_MAX                   0
#define LWM2MEXERSP_0_ID_DEF                   0
#define LWM2MEXERSP_1_RET_MIN               0
#define LWM2MEXERSP_1_RET_MAX               0xFF
#define LWM2MEXERSP_1_RET_DEF               0

/* AT+QLANOTIFY */
#define LWM2MNOTIFY_0_OBJID_MIN                   0
#define LWM2MNOTIFY_0_OBJID_MAX                   0xFFFF
#define LWM2MNOTIFY_0_OBJID_DEF                   0
#define LWM2MNOTIFY_1_INSTID_MIN               0
#define LWM2MNOTIFY_1_INSTID_MAX               0xFFFF
#define LWM2MNOTIFY_1_INSTID_DEF               0
#define LWM2MNOTIFY_2_RESOURCECOUNT_MIN            0
#define LWM2MNOTIFY_2_RESOURCECOUNT_MAX            0xFFFF
#define LWM2MNOTIFY_2_RESOURCECOUNT_DEF            0
#define LWM2MNOTIFY_3_TYPE_MIN               1
#define LWM2MNOTIFY_3_TYPE_MAX                 (VALUE_TYPE_UNKNOWN-1)
#define LWM2MNOTIFY_3_TYPE_DEF                 1
#define LWM2MNOTIFY_4_LEN_MIN                     1
#define LWM2MNOTIFY_4_LEN_MAX                     40
#define LWM2MNOTIFY_4_LEN_DEF                     0
#define LWM2MNOTIFY_5_VALUE_MAX_LEN            LWM2MNOTIFY_5_LEN_MAX
#define LWM2MNOTIFY_5_VALUE_DEF                NULL
#define LWM2MNOTIFY_6_INDEX_MIN                   0
#define LWM2MNOTIFY_6_INDEX_MAX                   0
#define LWM2MNOTIFY_6_INDEX_DEF                   0
#define LWM2MNOTIFY_7_ACK_MIN                  0
#define LWM2MNOTIFY_7_ACK_MAX                  1
#define LWM2MNOTIFY_7_ACK_DEF                  0



/* AT+LWM2MUPDATE */
#define LWM2MUPDATE_0_ID_MIN                   0
#define LWM2MUPDATE_0_ID_MAX                   0
#define LWM2MUPDATE_0_ID_DEF                   0
#define LWM2MUPDATE_1_WITHOBJ_MIN                    0
#define LWM2MUPDATE_1_WITHOBJ_MAX                    1
#define LWM2MUPDATE_1_WITHOBJ_DEF                    0

CmsRetId  lwm2mQCFG(const AtCmdInputContext *pAtCmdReq);
CmsRetId  lwm2mQCONFIG(const AtCmdInputContext *pAtCmdReq);
CmsRetId  lwm2mQLAREG(const AtCmdInputContext *pAtCmdReq);
CmsRetId  lwm2mQLADELETE(const AtCmdInputContext *pAtCmdReq);
CmsRetId  lwm2mQLAADDOBJ(const AtCmdInputContext *pAtCmdReq);
CmsRetId  lwm2mQLADELOBJ(const AtCmdInputContext *pAtCmdReq);
CmsRetId  lwm2mQLARDRSP(const AtCmdInputContext *pAtCmdReq);
CmsRetId  lwm2mQLAWRRSP(const AtCmdInputContext *pAtCmdReq);
CmsRetId  lwm2mQLAEXERSP(const AtCmdInputContext *pAtCmdReq);
CmsRetId  lwm2mQLANOTIFY(const AtCmdInputContext *pAtCmdReq);
CmsRetId  lwm2mQLAUPDATE(const AtCmdInputContext *pAtCmdReq);
CmsRetId  lwm2mQLAOBSRRSP(const AtCmdInputContext *pAtCmdReq);
CmsRetId  lwm2mQLASTATUS(const AtCmdInputContext *pAtCmdReq);

CmsRetId  BC260Y_lwm2mQCONFIG(const AtCmdInputContext *pAtCmdReq);
CmsRetId  BC260Y_lwm2mQLAUPDATE(const AtCmdInputContext *pAtCmdReq);
CmsRetId  BC260Y_lwm2mQLAADDOBJ(const AtCmdInputContext *pAtCmdReq);
CmsRetId  BC260Y_lwm2mQLASTATUS(const AtCmdInputContext *pAtCmdReq);


#endif

