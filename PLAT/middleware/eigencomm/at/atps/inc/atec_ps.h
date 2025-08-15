/******************************************************************************

*(C) Copyright 2018 EIGENCOMM International Ltd.

* All Rights Reserved

******************************************************************************
*  Filename: atec_ps.h
*
*  Description: Macro definition for packet switched service related AT commands
*
*  History:
*
*  Notes:
*
******************************************************************************/
#ifndef _ATEC_PS_H
#define _ATEC_PS_H

/* AT+CGCMOD */
#define ATC_CGCMOD_0_CID_VAL_MIN                   0
#define ATC_CGCMOD_0_CID_VAL_MAX                   10
#define ATC_CGCMOD_0_CID_VAL_DEFAULT               0

/* AT+CGREG */
#define ATC_CGREG_0_VAL_MIN                   0
#define ATC_CGREG_0_VAL_MAX                   2
#define ATC_CGREG_0_VAL_DEFAULT               0

/* AT+CGATT */
#define ATC_CGATT_0_STATE_VAL_MIN                0
#define ATC_CGATT_0_STATE_VAL_MAX                1
#define ATC_CGATT_0_STATE_VAL_DEFAULT            1  /* attached */

/* AT+CGACT */
#define ATC_CGACT_0_STATE_VAL_MIN                0
#define ATC_CGACT_0_STATE_VAL_MAX                1
#define ATC_CGACT_0_STATE_VAL_DEFAULT            1  /* activated */
#ifndef FEATURE_BC260Y_AT_ENABLE
#define ATC_CGACT_1_CID_VAL_MIN                1
#define ATC_CGACT_1_CID_VAL_MAX                10
#define ATC_CGACT_1_CID_VAL_DEFAULT            1
#else
#define ATC_CGACT_1_CID_VAL_MIN                0
#define ATC_CGACT_1_CID_VAL_MAX                10
#define ATC_CGACT_1_CID_VAL_DEFAULT            0
#endif
/* AT+CGDATA */
#define ATC_CGDATA_0_L2P_STR_DEFAULT            "M-PT"
#define ATC_CGDATA_0_L2P_STR_MAX_LEN            16
#define ATC_CGDATA_1_CID_VAL_MIN                0
#define ATC_CGDATA_1_CID_VAL_MAX                10
#define ATC_CGDATA_1_CID_VAL_DEFAULT            0

/* AT+CGDCONT */
#define ATC_CGDCONT_0_CID_VAL_MIN                   0
#define ATC_CGDCONT_0_CID_VAL_MAX                   10

//******kt change bug for bc260y 2022-10-20********start****/				
#ifdef FEATURE_BC260Y_AT_ENABLE
#define CID_SET_VIALD  1
#endif
//******kt change bug for bc260y 2022-10-20********end****/	

#define ATC_CGDCONT_0_CID_VAL_DEFAULT               0
#define ATC_CGDCONT_1_PDPTYPE_STR_DEFAULT           "IP"
#define ATC_CGDCONT_2_APN_STR_DEFAULT               NULL
#define ATC_CGDCONT_2_APN_STR_MAX_LEN               100
#define ATC_CGDCONT_6_IPV4ADDRALLOC_VAL_MIN         0
#define ATC_CGDCONT_6_IPV4ADDRALLOC_VAL_MAX         0
#define ATC_CGDCONT_6_IPV4ADDRALLOC_VAL_DEFAULT     0
#define ATC_CGDCONT_7_PARA_VAL_MIN          0
#define ATC_CGDCONT_7_PARA_VAL_MAX          2
#define ATC_CGDCONT_7_PARA_VAL_DEFAULT      0
#define ATC_CGDCONT_8_PARA_VAL_MIN          0
#define ATC_CGDCONT_8_PARA_VAL_MAX          0
#define ATC_CGDCONT_8_PARA_VAL_DEFAULT      0
#define ATC_CGDCONT_9_PARA_VAL_MIN          0
#define ATC_CGDCONT_9_PARA_VAL_MAX          0
#define ATC_CGDCONT_9_PARA_VAL_DEFAULT      0
#define ATC_CGDCONT_10_PARA_VAL_MIN         0
#define ATC_CGDCONT_10_PARA_VAL_MAX         1
#define ATC_CGDCONT_10_PARA_VAL_DEFAULT     0
#define ATC_CGDCONT_11_PARA_VAL_MIN         0
#define ATC_CGDCONT_11_PARA_VAL_MAX         1
#define ATC_CGDCONT_11_PARA_VAL_DEFAULT     0
#define ATC_CGDCONT_12_PARA_VAL_MIN         0
#define ATC_CGDCONT_12_PARA_VAL_MAX         1
#define ATC_CGDCONT_12_PARA_VAL_DEFAULT     0
#define ATC_CGDCONT_13_PARA_VAL_MIN         0
#define ATC_CGDCONT_13_PARA_VAL_MAX         1
#define ATC_CGDCONT_13_PARA_VAL_DEFAULT     0
#define ATC_CGDCONT_14_PARA_VAL_MIN         0
#define ATC_CGDCONT_14_PARA_VAL_MAX         1
#define ATC_CGDCONT_14_PARA_VAL_DEFAULT     0


/* AT+CGEQOS */
#define ATC_CGEQOS_0_CID_VAL_MIN            0
#define ATC_CGEQOS_0_CID_VAL_MAX            10
#define ATC_CGEQOS_0_CID_VAL_DEFAULT        0
#define ATC_CGEQOS_1_QCI_VAL_MIN            0
#define ATC_CGEQOS_1_QCI_VAL_MAX            79
#define ATC_CGEQOS_1_QCI_VAL_DEFAULT        0
#define ATC_CGEQOS_2_DLGBR_VAL_MIN          0
#define ATC_CGEQOS_2_DLGBR_VAL_MAX          256000
#define ATC_CGEQOS_2_DLGBR_VAL_DEFAULT      0
#define ATC_CGEQOS_3_ULGBR_VAL_MIN          0
#define ATC_CGEQOS_3_ULGBR_VAL_MAX          256000
#define ATC_CGEQOS_3_ULGBR_VAL_DEFAULT      0
#define ATC_CGEQOS_4_DLMBR_VAL_MIN          0
#define ATC_CGEQOS_4_DLMBR_VAL_MAX          256000
#define ATC_CGEQOS_4_DLMBR_VAL_DEFAULT      0
#define ATC_CGEQOS_5_ULMBR_VAL_MIN          0
#define ATC_CGEQOS_5_ULMBR_VAL_MAX          256000
#define ATC_CGEQOS_5_ULMBR_VAL_DEFAULT      0

/* AT+CGEQOSRDP */
#define ATC_CGEQOSRDP_0_CID_VAL_MIN         0
#define ATC_CGEQOSRDP_0_CID_VAL_MAX         10
#define ATC_CGEQOSRDP_0_CID_VAL_DEFAULT     0

/* AT+CGCONTRDP */
#define ATC_CGCONTRDP_0_CID_VAL_MIN         0
#define ATC_CGCONTRDP_0_CID_VAL_MAX         10
#define ATC_CGCONTRDP_0_CID_VAL_DEFAULT     0

/* AT+CEREG */
#define ATC_CEREG_0_VAL_MIN                 0
#define ATC_CEREG_0_VAL_MAX                 5
#define ATC_CEREG_0_VAL_DEFAULT             0

/* AT+CSCON */
#define ATC_CSCON_0_VAL_MIN                 0
#define ATC_CSCON_0_VAL_MAX                 2
#define ATC_CSCON_0_VAL_DEFAULT             0

/* AT+CGTFT */
#define ATC_CGTFT_0_CID_VAL_MIN             0
#define ATC_CGTFT_0_CID_VAL_MAX             10
#define ATC_CGTFT_0_CID_VAL_DEFAULT         0
#define ATC_CGTFT_1_PF_ID_VAL_MIN           1
#define ATC_CGTFT_1_PF_ID_VAL_MAX           16
#define ATC_CGTFT_1_PF_ID_VAL_DEFAULT       0
#define ATC_CGTFT_2_EP_IDX_VAL_MIN          0
#define ATC_CGTFT_2_EP_IDX_VAL_MAX          255
#define ATC_CGTFT_2_EP_IDX_VAL_DEFAULT      0
#define ATC_CGTFT_4_PROTO_ID_VAL_MIN        0
#define ATC_CGTFT_4_PROTO_ID_VAL_MAX        255
#define ATC_CGTFT_4_PROTO_ID_VAL_DEFAULT    0
#define ATC_CGTFT_10_DIRECTION_VAL_MIN      0
#define ATC_CGTFT_10_DIRECTION_VAL_MAX      3
#define ATC_CGTFT_10_DIRECTION_VAL_DEFAULT  0

/* AT+CSODCP */
/* as some equipment send CID = 0, which act as the initial PDP */
#define ATC_CSODCP_0_CID_VAL_MIN                    0
#define ATC_CSODCP_0_CID_VAL_MAX                    10
#define ATC_CSODCP_0_CID_VAL_DEFAULT                0
#define ATC_CSODCP_1_CPD_VAL_MIN                    1
#define ATC_CSODCP_1_CPD_VAL_MAX                    950
#define ATC_CSODCP_1_CPD_VAL_DEFAULT                24
#define ATC_CSODCP_2_CPDATA_STR_MAX_LEN             (ATC_CSODCP_1_CPD_VAL_MAX*2+1)
#define ATC_CSODCP_2_CPDATA_STR_DEFAULT             NULL
#define ATC_CSODCP_3_RAI_VAL_MIN                    0
#define ATC_CSODCP_3_RAI_VAL_MAX                    2
#define ATC_CSODCP_3_RAI_VAL_DEFAULT                0   /*RAI: No information available*/
#define ATC_CSODCP_4_TYPE_VAL_MIN                   0
#define ATC_CSODCP_4_TYPE_VAL_MAX                   1   /*Regular data*/
#define ATC_CSODCP_4_TYPE_VAL_DEFAULT               0

/* AT+ECATTBEARER */
#define ATC_ECATTBEARER_0_PDN_VAL_MIN                   1
#define ATC_ECATTBEARER_0_PDN_VAL_MAX                   6
#define ATC_ECATTBEARER_0_PDN_VAL_DEFAULT               1
#define ATC_ECATTBEARER_1_EITF_VAL_MIN                  0
#define ATC_ECATTBEARER_1_EITF_VAL_MAX                  1
#define ATC_ECATTBEARER_1_EITF_VAL_DEFAULT              0
#define ATC_ECATTBEARER_2_APN_STR_MAX_LEN               100
#define ATC_ECATTBEARER_2_APN_STR_DEFAULT               NULL
#define ATC_ECATTBEARER_3_IPV4ALLOC_VAL_MIN             0
#define ATC_ECATTBEARER_3_IPV4ALLOC_VAL_MAX             0
#define ATC_ECATTBEARER_3_IPV4ALLOC_VAL_DEFAULT         0
#define ATC_ECATTBEARER_4_NSLPI_VAL_MIN                 0
#define ATC_ECATTBEARER_4_NSLPI_VAL_MAX                 1
#define ATC_ECATTBEARER_4_NSLPI_VAL_DEFAULT             0
#define ATC_ECATTBEARER_5_IPV4MTU_VAL_MIN               0
#define ATC_ECATTBEARER_5_IPV4MTU_VAL_MAX               1
#define ATC_ECATTBEARER_5_IPV4MTU_VAL_DEFAULT           0
#define ATC_ECATTBEARER_6_NOIPMTU_VAL_MIN               0
#define ATC_ECATTBEARER_6_NOIPMTU_VAL_MAX               1
#define ATC_ECATTBEARER_6_NOIPMTU_VAL_DEFAULT           0
#define ATC_ECATTBEARER_7_AUTH_PROTOCOL_MIN             0
#define ATC_ECATTBEARER_7_AUTH_PROTOCOL_MAX             1
#define ATC_ECATTBEARER_7_AUTH_PROTOCOL_DEFAULT         0
#define ATC_ECATTBEARER_8_AUTH_USERNAME_MAX_LEN         20
#define ATC_ECATTBEARER_8_AUTH_USERNAME_DEFAULT         NULL
#define ATC_ECATTBEARER_9_AUTH_PASSWORD_MAX_LEN         20
#define ATC_ECATTBEARER_9_AUTH_PASSWORD_DEFAULT         NULL



#define ATC_ECATTBEARER_10_CSCF_VAL_MIN                    0
#define ATC_ECATTBEARER_10_CSCF_VAL_MAX                    2
#define ATC_ECATTBEARER_10_CSCF_VAL_DEFAULT                0
#define ATC_ECATTBEARER_11_IMCN_VAL_MIN                  0
#define ATC_ECATTBEARER_11_IMCN_VAL_MAX                  1
#define ATC_ECATTBEARER_11_IMCN_VAL_DEFAULT              0

/* AT+CRTDCP */
#define ATC_CRTDCP_0_VAL_MIN                   0
#define ATC_CRTDCP_0_VAL_MAX                   2
#define ATC_CRTDCP_0_VAL_DEFAULT               0

/* AT+CGAUTH */
#define ATC_CGAUTH_0_CID_VAL_MIN                   0
#define ATC_CGAUTH_0_CID_VAL_MAX                   10
#define ATC_CGAUTH_0_CID_VAL_DEFAULT               0
#define ATC_CGAUTH_1_AUTHPROT_VAL_MIN                0
#define ATC_CGAUTH_1_AUTHPROT_VAL_MAX                1
#define ATC_CGAUTH_1_AUTHPROT_VAL_DEFAULT            0
#define ATC_CGAUTH_2_USER_STR_MAX_LEN              20
#define ATC_CGAUTH_2_USER_STR_DEFAULT              NULL
#define ATC_CGAUTH_3_PASSWD_STR_MAX_LEN              20
#define ATC_CGAUTH_3_PASSWD_STR_DEFAULT              NULL

/* AT+CIPCA */
#define ATC_CIPCA_0_VAL_MIN                   3
#define ATC_CIPCA_0_VAL_MAX                   3
#define ATC_CIPCA_0_VAL_DEFAULT               3
#define ATC_CIPCA_1_ATT_VAL_MIN                 0
#define ATC_CIPCA_1_ATT_VAL_MAX                 1
#define ATC_CIPCA_1_ATT_VAL_DEFAULT             0

/* AT+CGAPNRC */
#define ATC_CGAPNRC_0_CID_VAL_MIN               0
#define ATC_CGAPNRC_0_CID_VAL_MAX               10
#define ATC_CGAPNRC_0_CID_VAL_DEFAULT           0

/* AT+CGEREP */
#define ATC_CGEREP_0_VAL_MIN                    0
#define ATC_CGEREP_0_VAL_MAX                    1
#define ATC_CGEREP_0_VAL_DEFAULT                0
#define ATC_CGEREP_1_VAL_MIN                    0
#define ATC_CGEREP_1_VAL_MAX                    0
#define ATC_CGEREP_1_VAL_DEFAULT                0


/*
 * +CGEREP=[<mode>[,<bfr>]]
 * <mode>: integer type
 *   0 buffer unsolicited result codes in the MT; if MT result code buffer is full, the oldest ones can be discarded.
 *     No codes are forwarded to the TE.
 *   1 discard unsolicited result codes when MT-TE link is reserved (e.g. in on-line data mode); otherwise forward
 *     them directly to the TE
 *   2 buffer unsolicited result codes in the MT when MT-TE link is reserved (e.g. in on-line data mode) and flush
 *     them to the TE when MT-TE link becomes available; otherwise forward them directly to the TE; - NOT SUPPORT
*/
typedef enum AtcCGEREPMode_Enum
{
    ATC_CGEREP_DISCARD_OLD_CGEV = 0,
    ATC_CGEREP_FWD_CGEV
}AtcCGEREPMode;



/* AT+ECSENDDATA */
#define ATC_ECSENDDATA_0_CID_VAL_MIN                    0
#define ATC_ECSENDDATA_0_CID_VAL_MAX                    10
#define ATC_ECSENDDATA_0_CID_VAL_DEFAULT                0
#define ATC_ECSENDDATA_1_DATALEN_VAL_MIN                1
#define ATC_ECSENDDATA_1_DATALEN_VAL_MAX                950
#define ATC_ECSENDDATA_1_DATALEN_VAL_DEFAULT            24
#define ATC_ECSENDDATA_2_DATA_STR_MAX_LEN               (ATC_ECSENDDATA_1_DATALEN_VAL_MAX*2+1)
#define ATC_ECSENDDATA_2_DATA_STR_DEFAULT               NULL
#define ATC_ECSENDDATA_3_RAI_VAL_MIN                    0
#define ATC_ECSENDDATA_3_RAI_VAL_MAX                    2
#define ATC_ECSENDDATA_3_RAI_VAL_DEFAULT                0   /*RAI: No information available*/
#define ATC_ECSENDDATA_4_TYPE_VAL_MIN                   0
#define ATC_ECSENDDATA_4_TYPE_VAL_MAX                   1
#define ATC_ECSENDDATA_4_TYPE_VAL_DEFAULT               0   /*Regular data*/

/* AT+ECCIOTPLANE */
#define ATC_ECCIOTPLANE_0_PLANE_VAL_MIN                   0
#define ATC_ECCIOTPLANE_0_PLANE_VAL_MAX                   2
#define ATC_ECCIOTPLANE_0_PLANE_VAL_DEFAULT               0

/* AT+ECNBIOTRAI */
#define ATC_ECNBIOTRAI_0_RAI_VAL_MIN            0
#define ATC_ECNBIOTRAI_0_RAI_VAL_MAX            1
#define ATC_ECNBIOTRAI_0_RAI_VAL_DEFAULT        0

/* AT+CGPADDR */
#define ATC_CGPADDR_0_CID_VAL_MIN                0
#define ATC_CGPADDR_0_CID_VAL_MAX                10
#define ATC_CGPADDR_0_CID_VAL_DEFAULT            0

/* AT+CSCON */
#define ATC_CSCON_0_STATE_VAL_MIN                0
#define ATC_CSCON_0_STATE_VAL_MAX                1
#define ATC_CSCON_0_STATE_VAL_DEFAULT            0  /* disable indication */
/*
 * <n>: integer type
 * 0 disable unsolicited result code
 * 1 enable unsolicited result code +CSCON: <mode>
 * 2 enable unsolicited result code +CSCON: <mode>[,<state>]
 * 3 enable unsolicited result code +CSCON: <mode>[,<state>[,<access>]]
*/
typedef enum AtcCSCONRptLevel_Enum
{
    ATC_DISABLE_CSCON_RPT = 0,
    ATC_CSCON_RPT_MODE,
    ATC_CSCON_RPT_MODE_STATE,
    ATC_CSCON_RPT_MODE_STATE_ACCESS
}AtcCSCONRptLevel;

/* AT+ECESMEMM */
#define ATC_ECESMEMM_0_STATE_VAL_MIN                0
#define ATC_ECESMEMM_0_STATE_VAL_MAX                1
#define ATC_ECESMEMM_0_STATE_VAL_DEFAULT            0  /* disable indication */

/*
 * AT+ECESMEMM=<n>
 * <n>, bitmap of report level
 * bit[0]: 0 disable unsolicited result code +ECESMEMM
 *         1 enable unsolicited result code of +ECESMEMM
*/
typedef enum AtcECESMEMMValue_Enum
{
    ATC_ECESMEMM_DISABLE = 0,
    ATC_ECESMEMM_ENABLE,
}AtcECESMEMMValue;



CmsRetId  psCGDCONT(const AtCmdInputContext *pAtCmdReq);
CmsRetId  psCGATT(const AtCmdInputContext *pAtCmdReq);
CmsRetId  psCGACT(const AtCmdInputContext *pAtCmdReq);
CmsRetId  psCGDATA(const AtCmdInputContext *pAtCmdReq);
CmsRetId  psCGQMIN(const AtCmdInputContext *pAtCmdReq);
CmsRetId  psCGQREQ(const AtCmdInputContext *pAtCmdReq);
CmsRetId  psCGDSCONT(const AtCmdInputContext *pAtCmdReq);
CmsRetId  psGETIP(const AtCmdInputContext *pAtCmdReq);
CmsRetId  psCGCMOD(const AtCmdInputContext *pAtCmdReq);
CmsRetId  psCEQOS(const AtCmdInputContext *pAtCmdReq);
CmsRetId  psCGEQOS(const AtCmdInputContext *pAtCmdReq);
CmsRetId  psCGEQOSRDP(const AtCmdInputContext *pAtCmdReq);
CmsRetId  psCGCONTRDP(const AtCmdInputContext *pAtCmdReq);
CmsRetId  psCEREG(const AtCmdInputContext *pAtCmdReq);
CmsRetId  psCSCON(const AtCmdInputContext *pAtCmdReq);
CmsRetId  psCGTFT(const AtCmdInputContext *pAtCmdReq);
CmsRetId  psCSODCP(const AtCmdInputContext *pAtCmdReq);
CmsRetId  psECATTBEARER(const AtCmdInputContext *pAtCmdReq);
CmsRetId  psCRTDCP(const AtCmdInputContext *pAtCmdReq);
CmsRetId  psCGAUTH(const AtCmdInputContext *pAtCmdReq);
CmsRetId  psCIPCA(const AtCmdInputContext *pAtCmdReq);
CmsRetId  psCGEREP(const AtCmdInputContext *pAtCmdReq);
CmsRetId  psCGAPNRC(const AtCmdInputContext *pAtCmdReq);
CmsRetId  psECSENDDATA(const AtCmdInputContext *pAtCmdReq);
CmsRetId  psECCIOTPLANE(const AtCmdInputContext *pAtCmdReq);
CmsRetId  psECNBIOTRAI(const AtCmdInputContext *pAtCmdReq);
CmsRetId  psCGPADDR(const AtCmdInputContext *pAtCmdReq);
CmsRetId  psCNMPSD(const AtCmdInputContext *pAtCmdReq);
CmsRetId  psCEER(const AtCmdInputContext *pAtCmdReq);
CmsRetId  psECESMEMM(const AtCmdInputContext *pAtCmdReq);


#endif

