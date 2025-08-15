/******************************************************************************

*(C) Copyright 2018 EIGENCOMM International Ltd.

* All Rights Reserved

******************************************************************************
*  Filename: atec_ref_ps.h
*
*  Description: Process protocol related AT CMD
*
*  History:
*
*  Notes:
*
******************************************************************************/
#ifndef _ATEC_BC26_PS_H_
#define _ATEC_BC26_PS_H_

#include "at_util.h"



/* AT+NBAND */
#define ATC_NBAND_0_BAND_VAL_MIN                 0
#define ATC_NBAND_0_BAND_VAL_MAX                 511
#define ATC_NBAND_0_BAND_VAL_DEFAULT             0


/* AT+NEARFCN */
#define ATC_NEARFCN_0_NW_MODE_VAL_MIN                0
#define ATC_NEARFCN_0_NW_MODE_VAL_MAX                0
#define ATC_NEARFCN_0_NW_MODE_VAL_DEFAULT            0
#define ATC_NEARFCN_1_EARFCN_VAL_MIN                 0
#define ATC_NEARFCN_1_EARFCN_VAL_MAX                 0x7FFFFFFF
#define ATC_NEARFCN_1_EARFCN_VAL_DEFAULT             0
#define ATC_NEARFCN_2_PHYCELL_VAL_MIN                0
#define ATC_NEARFCN_2_PHYCELL_VAL_MAX                503
#define ATC_NEARFCN_2_PHYCELL_VAL_DEFAULT            0


/* AT+NCONFIG */
#define ATC_NCFG_0_MAX_PARM_STR_LEN                 32
#define ATC_NCFG_0_MAX_PARM_STR_DEFAULT             NULL
#define ATC_NCFG_1_AUTO_CONNECT_STR_LEN_MAX         10
#define ATC_NCFG_1_AUTO_CONNECT_STR_DEFAULT         NULL
#define ATC_NCFG_1_CELL_RESEL_STR_LEN_MAX           10
#define ATC_NCFG_1_CELL_RESEL_STR_DEFAULT           NULL
#define ATC_NCFG_1_ENABLE_BIP_STR_LEN_MAX           10
#define ATC_NCFG_1_ENABLE_BIP_STR_DEFAULT           NULL
#define ATC_NCFG_1_MULTITONE_STR_LEN_MAX            10
#define ATC_NCFG_1_MULTITONE_STR_DEFAULT            NULL
#define ATC_NCFG_1_SIM_PSM_ENABLE_STR_LEN_MAX       10
#define ATC_NCFG_1_SIM_PSM_ENABLE_STR_DEFAULT       NULL
#define ATC_NCFG_1_REL_VERSION_VAL_MIN              13
#define ATC_NCFG_1_REL_VERSION_VAL_MAX              14
#define ATC_NCFG_1_REL_VERSION_VAL_DEFAULT          13
#define ATC_NCFG_1_IPV6_GET_PREFIX_TIME_VAL_MIN     0
#define ATC_NCFG_1_IPV6_GET_PREFIX_TIME_VAL_MAX     65535
#define ATC_NCFG_1_IPV6_GET_PREFIX_TIME_VAL_DEFAULT 15
#define ATC_NCFG_1_NB_CATEGORY_VAL_MIN              1
#define ATC_NCFG_1_NB_CATEGORY_VAL_MAX              2
#define ATC_NCFG_1_NB_CATEGORY_VAL_DEFAULT          1
#define ATC_NCFG_1_RAI_STR_LEN_MAX                  10
#define ATC_NCFG_1_RAI_STR_DEFAULT                  NULL
#define ATC_NCFG_1_HEAD_COMPRESS_STR_LEN_MAX        10
#define ATC_NCFG_1_HEAD_COMPRESS_STR_DEFAULT        NULL
#define ATC_NCFG_1_CONNECTION_REEST_STR_LEN_MAX     10
#define ATC_NCFG_1_CONNECTION_REEST_STR_DEFAULT     NULL
#define ATC_NCFG_1_PCO_IE_TYPE_STR_LEN_MAX          10
#define ATC_NCFG_1_PCO_IE_TYPE_STR_DEFAULT          NULL
#define ATC_NCFG_1_TWO_HARQ_STR_LEN_MAX             10
#define ATC_NCFG_1_TWO_HARQ_STR_DEFAULT             NULL
#define ATC_NCFG_1_HPPLMN_SEARCH_ENABLE_STR_LEN_MAX 10
#define ATC_NCFG_1_HPPLMN_SEARCH_ENABLE_STR_DEFAULT NULL
#define ATC_NCFG_1_T3324_T3412_EXT_CHANGE_RPT_STR_LEN_MAX  10
#define ATC_NCFG_1_T3324_T3412_EXT_CHANGE_RPT_STR_DEFAULT  NULL
#define ATC_NCFG_1_NON_IP_NO_SMS_ENABLE_STR_LEN_MAX 10
#define ATC_NCFG_1_NON_IP_NO_SMS_ENABLE_STR_DEFAULT NULL
#define ATC_NCFG_1_SUPPORT_SMS_STR_LEN_MAX          10
#define ATC_NCFG_1_SUPPORT_SMS_STR_DEFAULT          NULL


/* AT+NCPCDPR */
#define ATC_NCPCDPR_0_IP_TYPE_VAL_MIN                0
#define ATC_NCPCDPR_0_IP_TYPE_VAL_MAX                1
#define ATC_NCPCDPR_0_IP_TYPE_VAL_DEFAULT            0
#define ATC_NCPCDPR_1_READ_STATE_VAL_MIN             0
#define ATC_NCPCDPR_1_READ_STATE_VAL_MAX             1
#define ATC_NCPCDPR_1_READ_STATE_VAL_DEFAULT         0


/* AT+NUESTATS */
#define ATC_NUESTATS_0_MAX_PARM_STR_LEN              16
#define ATC_NUESTATS_0_MAX_PARM_STR_DEFAULT          NULL


/*AT+NPSMR*/
#define ATC_NPSMR_0_VAL_MIN                0
#define ATC_NPSMR_0_VAL_MAX                1
#define ATC_NPSMR_0_VAL_DEFAULT            0


/* AT+NPTWEDRXS */
#define ATC_NPTWEDRXS_0_MODE_VAL_MIN                0
#define ATC_NPTWEDRXS_0_MODE_VAL_MAX                3
#define ATC_NPTWEDRXS_0_MODE_VAL_DEFAULT            0
#define ATC_NPTWEDRXS_1_VAL_MIN                     0
#define ATC_NPTWEDRXS_1_VAL_MAX                     5
#define ATC_NPTWEDRXS_1_VAL_DEFAULT                 5
#define ATC_NPTWEDRXS_2_STR_DEFAULT                 NULL
#define ATC_NPTWEDRXS_2_STR_MAX_LEN                 4
#define ATC_NPTWEDRXS_3_STR_DEFAULT                 NULL
#define ATC_NPTWEDRXS_3_STR_MAX_LEN                 4

/* AT+ECPOWERCLASS */
#define ATC_NPOWERCLASS_1_VAL_MIN                   0
#define ATC_NPOWERCLASS_1_VAL_MAX                   85
#define ATC_NPOWERCLASS_1_VAL_DEFAULT               0

#define ATC_NPOWERCLASS_2_VAL_MIN                   3
#define ATC_NPOWERCLASS_2_VAL_MAX                   6
#define ATC_NPOWERCLASS_2_VAL_DEFAULT               3

/* AT+NPIN */
#define ATC_NPIN_0_VAL_MIN                   0
#define ATC_NPIN_0_VAL_MAX                   4
#define ATC_NPIN_0_VAL_DEFAULT               0
#define ATC_NPIN_1_STR_MIN_LEN              4
#define ATC_NPIN_1_STR_MAX_LEN              8
#define ATC_NPIN_1_STR_DEFAULT              NULL
#define ATC_NPIN_2_STR_MIN_LEN              4
#define ATC_NPIN_2_STR_MAX_LEN              8
#define ATC_NPIN_2_STR_DEFAULT              NULL

/* AT+NUICC */
#define ATC_NUICC_0_VAL_MIN                   0
#define ATC_NUICC_0_VAL_MAX                   1
#define ATC_NUICC_0_VAL_DEFAULT               0

/* AT+ECNBIOTRAI */
#define ATC_QNBIOTRAI_0_RAI_VAL_MIN            0
#define ATC_QNBIOTRAI_0_RAI_VAL_MAX            1
#define ATC_QNBIOTRAI_0_RAI_VAL_DEFAULT        0

#define  CBC_STR_LEN_MAX   32
#define  CBC_STR_BUF_SIZE  (CBC_STR_LEN_MAX + 1)
#define  CBC_STR_DEFAULT   NULL

/* AT+ECPTWEDRXS */
#define ATC_QEDRXCFG_0_MODE_VAL_MIN                0
#define ATC_QEDRXCFG_0_MODE_VAL_MAX                3
#define ATC_QEDRXCFG_0_MODE_VAL_DEFAULT            0
#define ATC_QEDRXCFG_1_VAL_MIN                     0
#define ATC_QEDRXCFG_1_VAL_MAX                     5
#define ATC_QEDRXCFG_1_VAL_DEFAULT                 5
#define ATC_QEDRXCFG_2_STR_DEFAULT                 NULL
#define ATC_QEDRXCFG_2_STR_MAX_LEN                 4
#define ATC_QEDRXCFG_3_STR_DEFAULT                 NULL
#define ATC_QEDRXCFG_3_STR_MAX_LEN                 4

#define QSREGENABLE_STR_LEN              128
//#define DMCONFIG_CET_RESP_STR_LEN       64
/* AT+AUTOREGCFG */
#define QSREGENABLE_0_STR_LEN             32
#define QSREGENABLE_0_STR_DEF             NULL
#define QSREGENABLE_1_STR_LEN             66
#define QSREGENABLE_1_STR_DEF             NULL
#define QSREGENABLE_2_MIN               0
#define QSREGENABLE_2_MAX               0x7fffffff
#define QSREGENABLE_2_DEF               0
#define QSREGENABLE_2_LIFETIME_MIN        0
#define QSREGENABLE_2_LIFETIME_MAX        0xffff
#define QSREGENABLE_2_LIFETIME_DEF        0
#define QSREGENABLE_2_TEST_MIN          0
#define QSREGENABLE_2_TEST_MAX          1
#define QSREGENABLE_2_TEST_DEF          0
#define QSREGENABLE_2_APPKEY_STR_LEN      11
#define QSREGENABLE_2_APPKEY_STR_DEF      NULL
#define QSREGENABLE_2_SECRET_STR_LEN    33
#define QSREGENABLE_2_SECRET_STR_DEF    NULL

// ******************************  MeiG KT add for BC260Y 2022.09.01  start ******************************
#if defined(FEATURE_BC260Y_AT_ENABLE)
/* AT+ECDMPCONFIG */
#define ECDMPCONFIG_0_TYPE_MIN              0
#define ECDMPCONFIG_0_TYPE_MAX              6
#define ECDMPCONFIG_0_TYPE_DEF              0

#define ECDMPCONFIG_1_MODE_STR_LEN              8
#define ECDMPCONFIG_1_MODE_STR_DEF              NULL
#define ECDMPCONFIG_1_MODE_MIN                  0
#define ECDMPCONFIG_1_MODE_MAX                  1
#define ECDMPCONFIG_1_MODE_DEF                  0

#define ECDMPCONFIG_1_IP_STR_LEN              128
#define ECDMPCONFIG_1_IP_STR_DEF              NULL
#define ECDMPCONFIG_2_PORT_STR_LEN              12
#define ECDMPCONFIG_2_PORT_STR_DEF              NULL
#define ECDMPCONFIG_2_PORT_MIN              0
#define ECDMPCONFIG_2_PORT_MAX              65535
#define ECDMPCONFIG_2_PORT_DEF              5683

#define ECDMPCONFIG_3_PERIOD_STR_LEN              16
#define ECDMPCONFIG_3_PERIOD_STR_DEF              NULL

#define ECDMPCONFIG_3_PERIOD_MIN              300
#define ECDMPCONFIG_3_PERIOD_MAX              4294966
#define ECDMPCONFIG_3_PERIOD_DEF              86400
#define ECDMPCONFIG_1_KEY_STR_LEN               128
#define ECDMPCONFIG_1_KEY_STR_DEF               NULL
#define ECDMPCONFIG_2_PASSWD_STR_LEN               128
#define ECDMPCONFIG_2_PASSWD_STR_DEF               NULL

#define ECDMPCONFIG_3_IF_STR_LEN               8
#define ECDMPCONFIG_3_IF_STR_DEF               NULL
#define ECDMPCONFIG_3_IF_MIN                0
#define ECDMPCONFIG_3_IF_MAX                2
#define ECDMPCONFIG_3_IF_DEF                0

#define ECDMPCONFIG_4_IMEI_STR_LEN               17
#define ECDMPCONFIG_4_IMEI_STR_DEF               NULL
#define ECDMPCONFIG_1_PLMM1_STR_LEN               128
#define ECDMPCONFIG_1_PLMM1_STR_DEF               NULL
#define ECDMPCONFIG_2_PLMM2_STR_LEN           128
#define ECDMPCONFIG_2_PLMM2_STR_DEF           NULL
#define ECDMPCONFIG_3_PLMM3_STR_LEN               128
#define ECDMPCONFIG_3_PLMM3_STR_DEF               NULL

#define ECDMPCONFIG_1_QUERY_STR_LEN               8
#define ECDMPCONFIG_1_QUERY_STR_DEF               NULL
#define ECDMPCONFIG_1_QUERY_MIN                0
#define ECDMPCONFIG_1_QUERY_MAX                3
#define ECDMPCONFIG_1_QUERY_DEF                0

#define ECDMPCONFIG_1_ERASE_STR_LEN               8
#define ECDMPCONFIG_1_ERASE_STR_DEF               NULL
#define ECDMPCONFIG_1_ERASE_MIN                   0
#define ECDMPCONFIG_1_ERASE_MAX                   4
#define ECDMPCONFIG_1_ERASE_DEF                   0

#define ECDMPCONFIG_1_STATE_STR_LEN               8
#define ECDMPCONFIG_1_STATE_STR_DEF               NULL
#define ECDMPCONFIG_1_STATE_MIN                0
#define ECDMPCONFIG_1_STATE_MAX                13
#define ECDMPCONFIG_1_STATE_DEF                0

/* AT+ECDMPCFG */
#define ECDMPCFG_0_TYPE_MIN              0
#define ECDMPCFG_0_TYPE_MAX              6
#define ECDMPCFG_0_TYPE_DEF              0

#define ECDMPCFG_1_MODE_STR_LEN              8
#define ECDMPCFG_1_MODE_STR_DEF              NULL
#define ECDMPCFG_1_MODE_MIN                  0
#define ECDMPCFG_1_MODE_MAX                  1
#define ECDMPCFG_1_MODE_DEF                  0

#define ECDMPCFG_1_IP_STR_LEN              128
#define ECDMPCFG_1_IP_STR_DEF              NULL
#define ECDMPCFG_2_PORT_STR_LEN              12
#define ECDMPCFG_2_PORT_STR_DEF              NULL
#define ECDMPCFG_2_PORT_MIN              0
#define ECDMPCFG_2_PORT_MAX              65535
#define ECDMPCFG_2_PORT_DEF              5683

#define ECDMPCFG_3_PERIOD_STR_LEN              16
#define ECDMPCFG_3_PERIOD_STR_DEF              NULL

#define ECDMPCFG_3_PERIOD_MIN              300
#define ECDMPCFG_3_PERIOD_MAX              4294966
#define ECDMPCFG_3_PERIOD_DEF              86400
#define ECDMPCFG_1_KEY_STR_LEN               128
#define ECDMPCFG_1_KEY_STR_DEF               NULL
#define ECDMPCFG_2_PASSWD_STR_LEN               128
#define ECDMPCFG_2_PASSWD_STR_DEF               NULL

#define ECDMPCFG_3_IF_STR_LEN               8
#define ECDMPCFG_3_IF_STR_DEF               NULL
#define ECDMPCFG_3_IF_MIN                0
#define ECDMPCFG_3_IF_MAX                2
#define ECDMPCFG_3_IF_DEF                0

#define ECDMPCFG_4_IMEI_STR_LEN               17
#define ECDMPCFG_4_IMEI_STR_DEF               NULL
#define ECDMPCFG_1_PLMM1_STR_LEN               128
#define ECDMPCFG_1_PLMM1_STR_DEF               NULL
#define ECDMPCFG_2_PLMM2_STR_LEN           128
#define ECDMPCFG_2_PLMM2_STR_DEF           NULL
#define ECDMPCFG_3_PLMM3_STR_LEN               128
#define ECDMPCFG_3_PLMM3_STR_DEF               NULL

#define ECDMPCFG_1_QUERY_STR_LEN               8
#define ECDMPCFG_1_QUERY_STR_DEF               NULL
#define ECDMPCFG_1_QUERY_MIN                0
#define ECDMPCFG_1_QUERY_MAX                3
#define ECDMPCFG_1_QUERY_DEF                0

#define ECDMPCFG_1_ERASE_STR_LEN               8
#define ECDMPCFG_1_ERASE_STR_DEF               NULL
#define ECDMPCFG_1_ERASE_MIN                   0
#define ECDMPCFG_1_ERASE_MAX                   4
#define ECDMPCFG_1_ERASE_DEF                   0

#define ECDMPCFG_1_STATE_STR_LEN               8
#define ECDMPCFG_1_STATE_STR_DEF               NULL
#define ECDMPCFG_1_STATE_MIN                0
#define ECDMPCFG_1_STATE_MAX                13
#define ECDMPCFG_1_STATE_DEF                0


/* AT+ECDMPCFGEX */
#define ECDMPCFGEX_0_TYPE_MIN              0
#define ECDMPCFGEX_0_TYPE_MAX              5
#define ECDMPCFGEX_0_TYPE_DEF              0
#define ECDMPCFGEX_1_ACT_MIN                 0
#define ECDMPCFGEX_1_ACT_MAX                 2
#define ECDMPCFGEX_1_ACT_DEF                 0
#define ECDMPCFGEX_2_APP_STR_LEN              255
#define ECDMPCFGEX_2_APP_STR_DEF              NULL
#define ECDMPCFGEX_2_MAC_STR_LEN              19
#define ECDMPCFGEX_2_MAC_STR_DEF              NULL
#define ECDMPCFGEX_2_ROM_STR_LEN              19
#define ECDMPCFGEX_2_ROM_STR_DEF              NULL
#define ECDMPCFGEX_3_RAM_STR_LEN           19
#define ECDMPCFGEX_3_RAM_STR_DEF           NULL
#define ECDMPCFGEX_4_CPU_STR_LEN              19
#define ECDMPCFGEX_4_CPU_STR_DEF              NULL
#define ECDMPCFGEX_5_OSSYSVER_STR_LEN           47
#define ECDMPCFGEX_5_OSSYSVER_STR_DEF           NULL
#define ECDMPCFGEX_2_SWVER_STR_LEN              47
#define ECDMPCFGEX_2_SWVER_STR_DEF              NULL
#define ECDMPCFGEX_3_SWNAME_STR_LEN           47
#define ECDMPCFGEX_3_SWNAME_STR_DEF           NULL
#define ECDMPCFGEX_2_VOLTE_STR_LEN              7
#define ECDMPCFGEX_2_VOLTE_STR_DEF              NULL
#define ECDMPCFGEX_3_NET_STR_LEN             19
#define ECDMPCFGEX_3_NET_STR_DEF             NULL
#define ECDMPCFGEX_4_ACCOUNT_STR_LEN              47
#define ECDMPCFGEX_4_ACCOUNT_STR_DEF              NULL
#define ECDMPCFGEX_5_PHONENUM_STR_LEN           19
#define ECDMPCFGEX_5_PHONENUM_STR_DEF           NULL
#define ECDMPCFGEX_2_LOCATION_STR_LEN              255
#define ECDMPCFGEX_2_LOCATION_STR_DEF              NULL

#define ECDMPCONFIG_RSPBUFF_LEN                256
#define ECDMPCFG_RSPBUFF_LEN                   256
#define ECDMPCFGEX_RSPBUFF_LEN                 256



#define QSREGENABLE_AUTO_REG_DISABLE       0
#define QSREGENABLE_AUTO_REG_ENABLE          1
#endif
// ******************************  MeiG KT add for BC260Y 2022.09.01  end  ******************************

/* AT+QCCLK */
#define ATC_QCCLK_0_STR_DEFAULT            NULL
#define ATC_QCCLK_0_STR_MAX_LEN            32


/* AT+QVBATR */
#define ATC_QVBATT_0_DEF_MIN            0
#define ATC_QVBATT_0_DEF_DEFAULT        0
#define ATC_QVBATT_0_DEF_MAX            2
#define ATC_QVBATT_1_DEF_MIN            1600
#define ATC_QVBATT_1_DEF_DEFAULT        0
#define ATC_QVBATT_1_DEF_MAX            4900
#define ATC_QVBATT_3_DEF_MIN            0
#define ATC_QVBATT_3_DEF_DEFAULT        0
#define ATC_QVBATT_3_DEF_MAX            1

/* AT+QCFG */
#define QCFG_MAX_SET_PARAMS_NUM    16 //limit input parameter number <= 16
#define ATC_QCFG_0_MIN_PARM_STR_LEN                 10
#define ATC_QCFG_0_MAX_PARM_STR_LEN                 32
#define ATC_QCFG_0_MAX_PARM_STR_DEFAULT             NULL
#define ATC_QCFG_1_EPCO_VAL_MIN                     0
#define ATC_QCFG_1_EPCO_VAL_MAX                     1
#define ATC_QCFG_1_EPCO_VAL_DEFAULT                 -1//0
#define ATC_QCFG_1_T3324_VAL_MIN                    1
#define ATC_QCFG_1_T3324_VAL_MAX                    1677725
#define ATC_QCFG_1_T3324_VAL_DEFAULT                1677725
#define ATC_QCFG_1_wakeupRXD_VAL_MIN                     0
#define ATC_QCFG_1_wakeupRXD_VAL_MAX                     1
#define ATC_QCFG_1_wakeupRXD_VAL_DEFAULT                 0
#define ATC_QCFG_1_AUTOAPN_VAL_MIN                  0
#define ATC_QCFG_1_AUTOAPN_VAL_MAX                  1
#define ATC_QCFG_1_AUTOAPN_VAL_DEFAULT              (-1)
#define ATC_QCFG_1_ROHC_VAL_MIN                     0
#define ATC_QCFG_1_ROHC_VAL_MAX                     1
#define ATC_QCFG_1_ROHC_VAL_DEFAULT                 (-1)
#define ATC_QCFG_1_DIT_VAL_MIN                      0
#define ATC_QCFG_1_DIT_VAL_MAX                      0xff
#define ATC_QCFG_1_DIT_VAL_DEFAULT                  (-1)
#define ATC_QCFG_1_POWERLEVEL_VAL_MIN               0
#define ATC_QCFG_1_POWERLEVEL_VAL_MAX               4
#define ATC_QCFG_1_POWERLEVEL_VAL_DEFAULT           (-1)
#define ATC_QCFG_1_REL_VERSION_VAL_MIN              13
#define ATC_QCFG_1_REL_VERSION_VAL_MAX              14
#define ATC_QCFG_1_REL_VERSION_VAL_DEFAULT          13
#define ATC_QCFG_1_DS_VAL_MIN                    0
#define ATC_QCFG_1_DS_VAL_MAX                    1
#define ATC_QCFG_1_DS_VAL_DEFAULT                0
#define ATC_QCFG_1_STA_VAL_MIN                   0
#define ATC_QCFG_1_STA_VAL_MAX                   600
#define ATC_QCFG_1_STA_VAL_DEFAULT               0
#define ATC_QCFG_LOG_BAUDRATE_VAL_MIN                921600
#define ATC_QCFG_LOG_BAUDRATE_VAL_MAX                6000001
#define ATC_QCFG_LOG_BAUDRATE_VAL_DEFAULT            6000000  /* full functionality */
#define ATC_QCFG_1_slplocktimes_VAL_MIN                     0
#define ATC_QCFG_1_slplocktimes_VAL_MAX                     30
#define ATC_QCFG_1_slplocktimes_VAL_DEFAULT                 10



/* AT+QGACT */
#define ATC_QGACT_0_STATE_VAL_MIN                0
#define ATC_QGACT_0_STATE_VAL_MAX                1
#define ATC_QGACT_0_STATE_VAL_DEFAULT            1  /* activated */
#ifndef FEATURE_BC260Y_AT_ENABLE
#define ATC_QGACT_1_CID_VAL_MIN                1
#define ATC_QGACT_1_CID_VAL_MAX                10
#define ATC_QGACT_1_CID_VAL_DEFAULT            1
#else
#define ATC_QGACT_1_CID_VAL_MIN                0
#define ATC_QGACT_1_CID_VAL_MAX                10
#define ATC_QGACT_1_CID_VAL_DEFAULT            0
#endif

/* AT+QENG*/

#define ATC_QENG_0_STATE_VAL_MIN			0
#define ATC_QENG_0_STATE_VAL_MAX			2
#define ATC_QENG_0_STATE_VAL_DEFAULT		0

#define ATC_ECBCINFO_1_VAL_MIN                  4
#define ATC_ECBCINFO_1_VAL_MAX                  300     /*timeout, MAX: 5 mins*/
#define ATC_QENG_1_VAL_DEFAULT              8       /*default: 8s*/

#define ATC_ECBCINFO_2_VAL_MIN                  0
#define ATC_ECBCINFO_2_VAL_MAX                  1       /*save_for_later*/
#define ATC_ECBCINFO_2_VAL_DEFAULT              0       /*not need to save*/

#define ATC_ECBCINFO_3_VAL_MIN                  1       /*max_cell_number*/
#define ATC_ECBCINFO_3_VAL_MAX                  5       /*max_cell_number, 1 serving cell + 4 neighber cell */
#define ATC_ECBCINFO_3_VAL_DEFAULT              5

#define ATC_ECBCINFO_4_VAL_MIN                  0       /*report mode, 0 - report in AT response */
#define ATC_ECBCINFO_4_VAL_MAX                  1       /*report mode, 1 - report in URC response */
#define ATC_ECBCINFO_4_VAL_DEFAULT              0


/* AT+QLOCKF */
#define ATC_QLOCKF_0_NW_MODE_VAL_MIN                0
#ifdef FEATURE_BC260Y_AT_ENABLE
#define ATC_QLOCKF_0_NW_MODE_VAL_MAX                2
#else
#define ATC_QLOCKF_0_NW_MODE_VAL_MAX                1
#endif
#define ATC_QLOCKF_0_NW_MODE_VAL_DEFAULT            0
#define ATC_QLOCKF_1_EARFCN_VAL_MIN                 0
#define ATC_QLOCKF_1_EARFCN_VAL_MAX                 0x7FFFFFFF
#define ATC_QLOCKF_1_EARFCN_VAL_DEFAULT             0
#define ATC_QLOCKF_2_PHYCELL_VAL_MIN                0
#define ATC_QLOCKF_2_PHYCELL_VAL_MAX                503
#define ATC_QLOCKF_2_PHYCELL_VAL_DEFAULT            0


/* AT+QBAND */
#define ATC_ECBAND_0_NW_MODE_VAL_MIN              0
#define ATC_ECBAND_0_NW_MODE_VAL_MAX              4
#define ATC_ECBAND_0_NW_MODE_VAL_DEFAULT          2
#define ATC_ECBAND_1_BAND_VAL_MIN                 0
#define ATC_ECBAND_1_BAND_VAL_MAX                 85
#define ATC_ECBAND_1_BAND_VAL_DEFAULT             0

/*
 * AT+NPSMR=<n>
 * <n>, bitmap of report level
 * bit[0]: 1 enable unsolicited result code +NPSMR
 *         0 disable unsolicited result code
*/
typedef enum AtcNPSMRValue_Enum
{
    ATC_NPSMR_DISABLE = 0,
    ATC_NPSMR_ENABLE
}AtcNPSMRValue;

/*
 * AT+NPTWEDRXS=2,XX,XX
 * <n>, bitmap of report level
 * bit[0]: 1 enable unsolicited result code +NPTWEDRXP
 *         0 disable unsolicited result code
*/
typedef enum AtcNPTWEDRXSValue_Enum
{
    ATC_NPTWEDRXS_DISABLE = 0,
    ATC_NPTWEDRXS_ENABLE
}AtcNPTWEDRXSValue;


/*
* AT+NPIN=<command>,xx,xx
* <command> refer to PIN operation mode
*/
typedef enum AtcNPINOperationMode_Enum
{
    ATC_NPIN_VERIFY_PIN = 0,
    ATC_NPIN_CHANGE_PIN,
    ATC_NPIN_ENABLE_PIN,
    ATC_NPIN_DISABLE_PIN,
    ATC_NPIN_UNBLOCK_PIN
}
AtcNPINOperationMode;

/*AT+QRST*/
#define ATC_QRST_MAX_DELAY_MS              2000


/******************************************************************************
 *****************************************************************************
 * EXTERNAL API
 *****************************************************************************
******************************************************************************/

CmsRetId nmQBAND(const AtCmdInputContext *pAtCmdReq);
CmsRetId nmQCCID(const AtCmdInputContext *pAtCmdReq);
CmsRetId mmQCCLK(const AtCmdInputContext *pAtCmdReq);
CmsRetId mmQVBATT(const AtCmdInputContext *pAtCmdReq);
CmsRetId pdevQPOWD(const AtCmdInputContext *pAtCmdReq);
CmsRetId psQATWAKEUP(const AtCmdInputContext *pAtCmdReq);
CmsRetId pdevQRST(const AtCmdInputContext *pAtCmdReq);

CmsRetId devQCFG(const AtCmdInputContext *pAtCmdReq);
CmsRetId  BC260Y_devQCFG(const AtCmdInputContext *pAtCmdReq);


CmsRetId refPsNCSEARFCN(const AtCmdInputContext *pAtCmdReq);
CmsRetId refPsNCONFIG(const AtCmdInputContext *pAtCmdReq);
CmsRetId refPsNUESTATS(const AtCmdInputContext *pAtCmdReq);
CmsRetId refPsNCPCDPR(const AtCmdInputContext *pAtCmdReq);
CmsRetId refPsNPTWEDRXS(const AtCmdInputContext *pAtCmdReq);
CmsRetId refPsNPOWERCLASS(const AtCmdInputContext *pAtCmdReq);
CmsRetId refPsNPIN(const AtCmdInputContext *pAtCmdReq);
CmsRetId refPsNUICC(const AtCmdInputContext *pAtCmdReq);


CmsRetId  psQNBIOTRAI(const AtCmdInputContext *pAtCmdReq);
CmsRetId CBC(const AtCmdInputContext *pAtCmdReq);
CmsRetId BC260Y_CBC(const AtCmdInputContext *pAtCmdReq);


CmsRetId pdevQRELLOCK(const AtCmdInputContext *pAtCmdReq);
CmsRetId pdevQSCLK(const AtCmdInputContext *pAtCmdReq);
CmsRetId gcQATW(const AtCmdInputContext *pAtCmdReq);
CmsRetId  mmQEDRXCFG(const AtCmdInputContext *pAtCmdReq);

// ******************************  MeiG KT add for BC260Y 2022.09.08  start ******************************
#if defined(FEATURE_BC260Y_AT_ENABLE)
CmsRetId dmQSREGENABLE(const AtCmdInputContext *pAtCmdReq);
CmsRetId dmPCFG(const AtCmdInputContext *pAtCmdReq);
CmsRetId dmPCFGEX(const AtCmdInputContext *pAtCmdReq);
#endif
// ******************************  MeiG KT add for BC260Y 2022.09.08  start ******************************



CmsRetId nmQGACT(const AtCmdInputContext *pAtCmdReq);
CmsRetId nmQCGDEFCONT(const AtCmdInputContext *pAtCmdReq);
CmsRetId nmQBANDSL(const AtCmdInputContext *pAtCmdReq);
CmsRetId nmQLOCKF(const AtCmdInputContext *pAtCmdReq);
CmsRetId nmQCSEARFCN(const AtCmdInputContext *pAtCmdReq);
CmsRetId nmCPLS(const AtCmdInputContext *pAtCmdReq);
CmsRetId nmCPOL(const AtCmdInputContext *pAtCmdReq);
CmsRetId nmQENG(const AtCmdInputContext *pAtCmdReq);


CmsRetId psQNBIOTEVENT(const AtCmdInputContext *pAtCmdReq);
CmsRetId  mmQPLMNS(const AtCmdInputContext *pAtCmdReq);
CmsRetId QADC(const AtCmdInputContext *pAtCmdReq);

//kt add
CmsRetId atMGSLEEP(const AtCmdInputContext *pAtCmdReq);

#if 1 // added by LGF 20230609 for N23
CmsRetId N23_GMR_req(const AtCmdInputContext *pAtCmdReq);
CmsRetId N23_TUESTATS_req(const AtCmdInputContext *pAtCmdReq);
CmsRetId N23_NVSETBAND_req(const AtCmdInputContext *pAtCmdReq);
CmsRetId N23_ERA_req(const AtCmdInputContext *pAtCmdReq);
#endif

#endif

