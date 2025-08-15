/******************************************************************************

*(C) Copyright 2018 EIGENCOMM International Ltd.

* All Rights Reserved

*******************************************************************************
*  Filename: atec_ctlwm2m1_5.h
*
*  Description: at entry for ctlwm2m header file
*
*  History:
*
*  Notes: China Telecom LWM2M version 1.5
*
******************************************************************************/

#ifndef _ATEC_CTLWM2M_1_5_H
#define _ATEC_CTLWM2M_1_5_H

#include "at_util.h"

#define CTM2M_VERSION         "1.1.0"
#define CTM2M_CTMV            "NB1.5"
#define MAX_CTM2M_VER_LEN     (100)
#define MAX_RSP_LEN           (100)
#define MAX_NAME_LEN          (32)
#define MAX_PORT_LEN          (8)
#define MAX_CONTENT_LEN       (1024)
#define MAX_OBJINSSTR_LEN	  (60)
#define MAX_AUTHSTR_LEN		  (128)
#define MAX_TOKEN_LEN		  (16)
#define MAX_URISTR_LEN  	  (18)// /65535/65535/65535

/* AT+CTM2MSETPM= */
#define CTM2MSETPM_1_PORT_MIN                 1
#define CTM2MSETPM_1_PORT_MAX                 65535
#define CTM2MSETPM_1_PORT_DEF                 5683
#define CTM2MSETPM_2_LIFETIME_MIN             300
#define CTM2MSETPM_2_LIFETIME_MAX             0x7FFFFFFF
#define CTM2MSETPM_2_LIFETIME_DEF             86400

/* AT+CTM2MQLWDATASEND */
#define CTM2MQLWSEND_0_OBJ_DEF                 19
#define CTM2MQLWSEND_1_INS_DEF                 0
#define CTM2MQLWSEND_2_RES_DEF                 0
#define CTM2MQLWSEND_3_LEN_MIN                 1
#define CTM2MQLWSEND_3_LEN_DEF                 1
#define CTM2MQLWSEND_3_LEN_MAX                 512






#define CTM2MQLWSEND_1_MODE_MIN                 0
#define CTM2MQLWSEND_1_MODE_MAX                 3
#define CTM2MQLWSEND_1_MODE_DEF                 1

/* AT+CTM2MQLWADDOBJ= */
#define CTM2MQLWADDOBJ_0_OBJ_DEF                 19
#define CTM2MQLWADDOBJ_1_INS_DEF                 0
#define CTM2MQLWADDOBJ_2_NUM_DEF                 1
#define CTM2MQLWADDOBJ_3_RES_DEF                 0

/* AT+QLWOPEN=*/
#define CTM2MQLWOPEN_0_MODE_DEF                 0

/* AT+QLWUPDATE=*/
#define CTM2MQLWUPDATE_0_LIFTIME_MIN              900//300
#define CTM2MQLWUPDATE_0_LIFTIME_MAX              2147483647
#define CTM2MQLWUPDATE_0_LIFTIME_DEF              86400   





CmsRetId  ctm2mQLWSERV(const AtCmdInputContext *pAtCmdReq);
CmsRetId  ctm2mQLWCONF(const AtCmdInputContext *pAtCmdReq);
CmsRetId  ctm2mQLWADDOBJ(const AtCmdInputContext *pAtCmdReq);
CmsRetId  ctm2mQLWOPEN(const AtCmdInputContext *pAtCmdReq);
CmsRetId  ctm2mQLWUPDATE(const AtCmdInputContext *pAtCmdReq);
CmsRetId  ctm2mQLWCLOSE(const AtCmdInputContext *pAtCmdReq);
CmsRetId  ctm2mQLWDATASEND(const AtCmdInputContext *pAtCmdReq);
CmsRetId  ctm2mQLWDATASTATUS(const AtCmdInputContext *pAtCmdReq);
CmsRetId  ctm2mQLWRD(const AtCmdInputContext *pAtCmdReq);
CmsRetId  ctm2mQLWCFG(const AtCmdInputContext *pAtCmdReq);
CmsRetId  ctm2mQLWDEL(const AtCmdInputContext *pAtCmdReq);




#endif

