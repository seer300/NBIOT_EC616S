/******************************************************************************

*(C) Copyright 2018 EIGENCOMM International Ltd.

* All Rights Reserved

******************************************************************************
*  Filename: atec_mqtt_cnf_ind.h
*
*  Description: Process MQTT related AT commands
*
*  History:
*
*  Notes:
*
******************************************************************************/
#ifndef _ATEC_BC26_MQTT_CNF_IND_H
#define _ATEC_BC26_MQTT_CNF_IND_H

#include "at_util.h"
#include "atec_mqtt.h"

CmsRetId mqttBc26OpenInd(UINT16 indHandle, void *paras);
CmsRetId mqttBc26CloseInd(UINT16 indHandle, void *paras);
CmsRetId mqttBc26ConnInd(UINT16 indHandle, void *paras);
CmsRetId mqttBc26DiscInd(UINT16 indHandle, void *paras);
CmsRetId mqttBc26SubInd(UINT16 indHandle, void *paras);
CmsRetId mqttBc26UnSubInd(UINT16 indHandle, void *paras);
CmsRetId mqttBc26PubInd(UINT16 indHandle, void *paras);

CmsRetId mqttBc26StatInd(UINT16 indHandle, void *paras);
CmsRetId mqttBc26RecvInd(UINT16 indHandle, void *paras);

void atBc26ApplMqttProcCmsCnf(CmsApplCnf *pCmsCnf);
void atBc26ApplMqttProcCmsInd(CmsApplInd *pCmsInd);
#endif

