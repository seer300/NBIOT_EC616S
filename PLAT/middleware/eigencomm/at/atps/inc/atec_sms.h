/******************************************************************************

*(C) Copyright 2018 EIGENCOMM International Ltd.

* All Rights Reserved

******************************************************************************
*  Filename: atec_sms.h
*
*  Description: SMS AT commands implementation
*
*  History:
*
*  Notes:
*
******************************************************************************/
#ifndef _ATEC_SMS_H
#define _ATEC_SMS_H

#include "commontypedef.h"
#include "ps_sms_if.h"

/******************************************************************************
 *****************************************************************************
 * AT SMS COMMON MARCO
 *****************************************************************************
******************************************************************************/

typedef enum atecMtSmsType_enum
{
    ATEC_MT_DELIVER_SMS = 0,
    ATEC_MT_SUBMIT_SMS = 1,
    ATEC_MT_COMMAND_SMS = 2,
    ATEC_MT_STATUS_REPORT_SMS = ATEC_MT_COMMAND_SMS
}atecMtSmsType;

#define ATEC_MT_SMS_TYPE_MASK             0x03       /* SMS Message-Type Indicator mask */


/* AT+CSMS */
#define ATC_CSMS_0_SERVICE_VAL_MIN                   0
#define ATC_CSMS_0_SERVICE_VAL_MAX                   127
#define ATC_CSMS_0_SERVICE_VAL_DEFAULT               0


/* AT+CSCA */
#define ATC_CSCA_0_ADDR_STR_MAX_LEN             21
#define ATC_CSCA_0_ADDR_STR_DEFAULT             NULL
#define ATC_CSCA_1_TYPE_VAL_MIN                 0
#define ATC_CSCA_1_TYPE_VAL_MAX                 255
#define ATC_CSCA_1_TYPE_VAL_DEFAULT             PSIL_SMS_TOA_NUMBER_INTERNATIONAL

/* AT+CMGF */
#define ATC_CMGF_0_MODE_VAL_MIN                   0
#define ATC_CMGF_0_MODE_VAL_MAX                   1
#define ATC_CMGF_0_MODE_VAL_DEFAULT               0


/* AT+CMGS */
#define ATC_CMGS_0_PDU_LENGTH_MIN               1
#define ATC_CMGS_0_PDU_LENGTH_MAX               PSIL_SMS_MAX_PDU_SIZE
#define ATC_CMGS_0_PDU_LENGTH_DEFAULT           1


#define ATC_ADDR_STR_MAX_LEN                    (CMI_SMS_MAX_LENGTH_OF_ADDRESS_VALUE + 1)
#define ATC_ADDR_STR_DEFAULT                    PNULL
#define ATC_ADDR_TYPE_OCT_MIN                   0
#define ATC_ADDR_TYPE_OCT_MAX                   255
#define ATC_ADDR_TYPE_OCT_DEFAULT               PSIL_SMS_TOA_NUMBER_UNKNOWN


/* AT+CMMS */
#define ATC_CMMS_0_MODE_VAL_MIN                   0
#define ATC_CMMS_0_MODE_VAL_MAX                   2
#define ATC_CMMS_0_MODE_VAL_DEFAULT               0

/* AT+CNMA */
#define ATC_CNMA_0_REPLY_VAL_MIN                   0
#define ATC_CNMA_0_REPLY_VAL_MAX                   2
#define ATC_CNMA_0_REPLY_VAL_DEFAULT               0

/* AT+CSMP */
#define ATC_CSMP_0_FO_VAL_MIN                    0
#define ATC_CSMP_0_FO_VAL_MAX                    255
#define ATC_CSMP_1_VP_VAL_MIN                      0
#define ATC_CSMP_1_VP_VAL_MAX                      255
#define ATC_CSMP_2_PID_VAL_MIN                   0
#define ATC_CSMP_2_PID_VAL_MAX                   1
#define ATC_CSMP_2_PID_VAL_DEFAULT               0
#define ATC_CSMP_3_DCS_VAL_MIN                     0
#define ATC_CSMP_3_DCS_VAL_MAX                     255
#define ATC_CSMP_3_DCS_VAL_DEFAULT                 0

/* AT+ECSMSSEND */
#define ATC_ECSMSSEND_0_MODE_VAL_MIN            0
#define ATC_ECSMSSEND_0_MODE_VAL_MAX            1
#define ATC_ECSMSSEND_0_MODE_VAL_DEFAULT        0xff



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
CmsRetId  smsCSCA(const AtCmdInputContext *pAtCmdReq);
CmsRetId  smsCMGS(const AtCmdInputContext *pAtCmdReq);
CmsRetId  smsCMGC(const AtCmdInputContext *pAtCmdReq);
CmsRetId  smsCMGF(const AtCmdInputContext *pAtCmdReq);
CmsRetId  smsECSMSSEND(const AtCmdInputContext *pAtCmdReq);
CmsRetId  smsCSMP(const AtCmdInputContext *pAtCmdReq);
CmsRetId  smsCSMS(const AtCmdInputContext *pAtCmdReq);
CmsRetId  smsCNMA(const AtCmdInputContext *pAtCmdReq);
CmsRetId smsCMGSCMGCInputData(UINT8 chanId, UINT8 *pInput, UINT16 length);
void smsCMGSCMGCCancel(void);
CmsRetId  smsCMMS(const AtCmdInputContext *pAtCmdReq);



#endif

