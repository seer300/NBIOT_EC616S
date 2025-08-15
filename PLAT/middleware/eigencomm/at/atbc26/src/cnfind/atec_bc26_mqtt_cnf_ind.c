/******************************************************************************

*(C) Copyright 2018 EIGENCOMM International Ltd.

* All Rights Reserved

******************************************************************************
*  Filename: atec_mqtt_cnf_ind.c
*
*  Description: Process MQTT related AT commands RESP/URC
*
*  History:
*
*  Notes:
*
******************************************************************************/
#include <stdio.h>
#include <string.h>
#include "atec_bc26_mqtt_cnf_ind.h"
#include "ec_mqtt_api.h"
#include "atec_bc26_mqtt.h"
#include "at_mqtt_task.h"
#include "atc_reply.h"


/******************************************************************************
 * mqttCmsCnfHdrList
 * const table, should store in FLASH memory
******************************************************************************/
static const ApplCnfFuncMapList mqttBc26CmsCnfHdrList[] =
{

    {APPL_MQTT_PRIM_ID_END, PNULL}  /* this should be the last */
};

/******************************************************************************
 * mqttCmsIndHdrList
 * const table, should store in FLASH memory
******************************************************************************/
static const ApplIndFuncMapList mqttBc26CmsIndHdrList[] =
{
    {APPL_MQTT_OPEN_IND,                mqttBc26OpenInd},
    {APPL_MQTT_CLOSE_IND,               mqttBc26CloseInd},
    {APPL_MQTT_CONN_IND,                mqttBc26ConnInd},
    {APPL_MQTT_DISC_IND,                mqttBc26DiscInd},
    {APPL_MQTT_SUB_IND,                 mqttBc26SubInd},
    {APPL_MQTT_UNSUB_IND,               mqttBc26UnSubInd},
    {APPL_MQTT_PUB_IND,                 mqttBc26PubInd},
    {APPL_MQTT_STAT_IND,                mqttBc26StatInd},
    {APPL_MQTT_RECV_IND,                mqttBc26RecvInd},

    {APPL_MQTT_PRIM_ID_END, PNULL}  /* this should be the last */
};

#define _DEFINE_AT_CNF_FUNCTION_LIST_

#define _DEFINE_AT_IND_FUNCTION_LIST_
/******************************************************************************
 * atMmCOPSSetAutoConf
 * Description: Process CMI cnf msg of AT+COPS=0  set auto plmn
 * input: UINT16 primId;  //prim ID
 *        UINT16 reqHandle;   //req handler
          UINT16 rc;  //
 *        void *paras;
 * output: void
 * Comment:
******************************************************************************/
CmsRetId mqttBc26OpenInd(UINT16 reqhandle, void *paras)
{
    CmsRetId ret = CMS_RET_SUCC;
    CHAR RespBuf[32] = {0};
    mqtt_message *mqttPara = (mqtt_message*)paras;
    UINT32 chanId = AT_GET_HANDLER_CHAN_ID(reqhandle);

    sprintf((char *)RespBuf, "+QMTOPEN: %d,%d",(CHAR)mqttPara->tcp_id,(CHAR *)mqttPara->ret);
    atcURC(chanId, RespBuf);
    return ret;
}

CmsRetId mqttBc26CloseInd(UINT16 reqhandle, void *paras)
{
    CmsRetId ret = CMS_RET_SUCC;
    CHAR RespBuf[32] = {0};
    mqtt_message *mqttPara = (mqtt_message*)paras;
    UINT32 chanId = AT_GET_HANDLER_CHAN_ID(reqhandle);

    sprintf((char *)RespBuf, "+QMTCLOSE: %d,%d",(CHAR)mqttPara->tcp_id,mqttPara->ret);
    atcURC(chanId, RespBuf);
    return ret;
}

CmsRetId mqttBc26ConnInd(UINT16 reqhandle, void *paras)
{
    CmsRetId ret = CMS_RET_SUCC;
    CHAR RespBuf[32] = {0};
    mqtt_message *mqttPara = (mqtt_message*)paras;
    UINT32 chanId = AT_GET_HANDLER_CHAN_ID(reqhandle);
	
    sprintf((char *)RespBuf, "+QMTCONN: %d,%d,%d",(CHAR)mqttPara->tcp_id,mqttPara->ret, mqttPara->conn_ret_code);
    atcURC(chanId, RespBuf);
    return ret;
}

CmsRetId mqttBc26DiscInd(UINT16 reqhandle, void *paras)
{
    CmsRetId ret = CMS_RET_SUCC;
    CHAR RespBuf[32] = {0};
    mqtt_message *mqttPara = (mqtt_message*)paras;
    UINT32 chanId = AT_GET_HANDLER_CHAN_ID(reqhandle);

    sprintf((char *)RespBuf, "+QMTDISC: %d,%d",(CHAR)mqttPara->tcp_id, mqttPara->ret);
    atcURC(chanId, RespBuf);
    return ret;
}

CmsRetId mqttBc26SubInd(UINT16 reqhandle, void *paras)
{
    CmsRetId ret = CMS_RET_SUCC;
    CHAR RespBuf[32] = {0};
    mqtt_message *mqttPara = (mqtt_message*)paras;
    UINT32 chanId = AT_GET_HANDLER_CHAN_ID(reqhandle);

    sprintf((char *)RespBuf, "+QMTSUB: %d,%d,%d,%d",(CHAR)mqttPara->tcp_id, mqttPara->msg_id, mqttPara->ret, mqttPara->sub_ret_value);
    atcURC(chanId, RespBuf);
    return ret;
}

CmsRetId mqttBc26UnSubInd(UINT16 reqhandle, void *paras)
{
    CmsRetId ret = CMS_RET_SUCC;
    CHAR RespBuf[32] = {0};
    mqtt_message *mqttPara = (mqtt_message*)paras;
    UINT32 chanId = AT_GET_HANDLER_CHAN_ID(reqhandle);

    sprintf((char *)RespBuf, "+QMTUNS: %d,%d,%d",(CHAR)mqttPara->tcp_id, mqttPara->msg_id, mqttPara->ret);
    atcURC(chanId, RespBuf);
    return ret;
}

CmsRetId mqttBc26PubInd(UINT16 reqhandle, void *paras)
{
    CmsRetId ret = CMS_RET_SUCC;
    CHAR RespBuf[32] = {0};
    mqtt_message *mqttPara = (mqtt_message*)paras;
    UINT32 chanId = AT_GET_HANDLER_CHAN_ID(reqhandle);

    sprintf((char *)RespBuf, "+QMTPUB: %d,%d,%d",(CHAR)mqttPara->tcp_id, mqttPara->msg_id, mqttPara->ret);
    atcURC(chanId, RespBuf);
    return ret;
}

CmsRetId mqttBc26StatInd(UINT16 reqhandle, void *paras)
{
    CmsRetId ret = CMS_FAIL;
    CHAR RespBuf[32] = {0};
    mqtt_message *mqttPara = (mqtt_message*)paras;
    UINT32 chanId = AT_GET_HANDLER_CHAN_ID(reqhandle);
    sprintf((char *)RespBuf, "+QMTSTAT: %d,%d",(CHAR)mqttPara->tcp_id, mqttPara->ret);
    ret = atcURC(chanId, (CHAR *)RespBuf);
    return ret;
}

CmsRetId mqttBc26RecvInd(UINT16 reqhandle, void *paras)
{
    CmsRetId ret = CMS_FAIL;
    CHAR *RespBuf = NULL;
    CHAR *RespBufTemp = NULL;
    int i=0;
	int len = 0;	
    mqtt_context *mqttNewContext = NULL;
    mqtt_message *mqttPara = (mqtt_message*)paras;
    UINT32 chanId = AT_GET_HANDLER_CHAN_ID(reqhandle);

    {
    	
		// ******************************  MeiG KT add for BC260Y 2022.12.05  start ******************************
		#ifdef FEATURE_BC260Y_AT_ENABLE
        mqttNewContext = mqttFindContext(mqttPara->tcp_id);
		#else
		mqttNewContext = mqttFindContext(0);
		#endif
		// ******************************  MeiG KT add for BC260Y 2022.12.05  end ******************************
		
    	if(mqttNewContext->recv_data_format == 1)    	
        {
       	 	RespBuf = malloc(mqttPara->mqtt_topic_len+mqttPara->mqtt_payload_len*2+32);
        	RespBufTemp = RespBuf;
        	memset(RespBuf, 0, (mqttPara->mqtt_topic_len+mqttPara->mqtt_payload_len*2+32));
			
   		}

		else
		{
			RespBuf = malloc(mqttPara->mqtt_topic_len+mqttPara->mqtt_payload_len+32);
        	RespBufTemp = RespBuf;
        	memset(RespBuf, 0, (mqttPara->mqtt_topic_len+mqttPara->mqtt_payload_len+32));
		}

        sprintf((char *)RespBuf, "+QMTRECV: %d,%d,\"",(CHAR)mqttPara->tcp_id, mqttPara->msg_id);

		len+=strlen(RespBuf);
        RespBuf = RespBuf+strlen(RespBuf);

        if(mqttPara->mqtt_topic != NULL)
        {
            memcpy(RespBuf, mqttPara->mqtt_topic, mqttPara->mqtt_topic_len);
			
			
#ifdef FEATURE_BC260Y_AT_ENABLE            
			if(mqttNewContext->show_flag == 0)
			{
				strcat(RespBuf, "\",\"");
				RespBuf = RespBuf+strlen(mqttPara->mqtt_topic)+3;
				len+=strlen(mqttPara->mqtt_topic)+3;
				
			}
            else
#endif                
            {
				sprintf(RespBuf+mqttPara->mqtt_topic_len,"\",%d,\"",mqttPara->mqtt_payload_len);
				/********MG 20220915 add ****BC260Y***SBT***/
				if(mqttPara->mqtt_payload_len<10)
				{
					RespBuf = RespBuf+strlen(mqttPara->mqtt_topic)+5;
					len+=strlen(mqttPara->mqtt_topic)+5;
				}
				else if((mqttPara->mqtt_payload_len<100)&&(mqttPara->mqtt_payload_len >= 10))
				{
					RespBuf = RespBuf+strlen(mqttPara->mqtt_topic)+6;
					len+=strlen(mqttPara->mqtt_topic)+6;            	
				}
				else if((mqttPara->mqtt_payload_len<1000)&&(mqttPara->mqtt_payload_len >= 100))
				{
					RespBuf = RespBuf+strlen(mqttPara->mqtt_topic)+7;
					len+=strlen(mqttPara->mqtt_topic)+7;
				}
				else
				{
					RespBuf = RespBuf+strlen(mqttPara->mqtt_topic)+8;
					len+=strlen(mqttPara->mqtt_topic)+8;
				}
				/********MG 20220915 end ****BC260Y***SBT***/
            }
			

        }
        else
        {
            strcat(RespBuf, ",");
            RespBuf = RespBuf+1;
			len+=1;
        }

        if(mqttPara->mqtt_payload != NULL)
        {
			//*********kt change for BC260Y 2022-11-02*******start*******/        
			#ifdef FEATURE_BC260Y_AT_ENABLE
			if(mqttNewContext->recv_data_format == 1)
			{				
				char *buf =malloc(mqttPara->mqtt_payload_len*2+1);
				if(buf == NULL)
				{						
					return ret;
				}
				memset(buf,'\0',sizeof(buf));		
			  if(cmsHexToHexStr(buf, (mqttPara->mqtt_payload_len*2) , mqttPara->mqtt_payload, mqttPara->mqtt_payload_len) == (mqttPara->mqtt_payload_len*2))
				{					
					memcpy(RespBuf, buf, (mqttPara->mqtt_payload_len*2));
				}
				free(buf);
			}
			else
			{
				memcpy(RespBuf, mqttPara->mqtt_payload, mqttPara->mqtt_payload_len);
			}
			#else
			if(mqttPara->mqtt_payload[0] != 0)
            {            
				if(mqttNewContext->recv_data_format == 1)
				{				
					char *buf =malloc(mqttPara->mqtt_payload_len*2+1);
					if(buf == NULL)
					{						
						return ret;
					}
					memset(buf,'\0',sizeof(buf));		
				  if(cmsHexToHexStr(buf, (mqttPara->mqtt_payload_len*2) , mqttPara->mqtt_payload, mqttPara->mqtt_payload_len) == (mqttPara->mqtt_payload_len*2))
					{					
						memcpy(RespBuf, buf, (mqttPara->mqtt_payload_len*2));
				    }
					free(buf);
				}
				else
				{
               		memcpy(RespBuf, mqttPara->mqtt_payload, mqttPara->mqtt_payload_len);
				}
            }
            else
            {
                for(i=0; i<mqttPara->mqtt_payload_len; i++)
                {
                    if(mqttPara->mqtt_payload[i] != 0)
                    {
                        break;
                    }
                }
                memcpy(RespBuf, (mqttPara->mqtt_payload+i), (mqttPara->mqtt_payload_len-i));
            }
			#endif
			//*********kt change for BC260Y 2022-11-02*******end*******/ 
        }
		
		strcat(RespBuf, "\"");
		
		if(mqttNewContext->recv_data_format == 1)
		{
			len+= (mqttPara->mqtt_payload_len * 2);
		}
		else
		{
			len+= mqttPara->mqtt_payload_len;
		}
		len++;
        ret = atcURC2(chanId, (CHAR *)RespBufTemp,len);

        if(mqttPara->mqtt_topic != NULL)
        {
            memset(mqttPara->mqtt_topic, 0, strlen(mqttPara->mqtt_topic));
            free(mqttPara->mqtt_topic);
            mqttPara->mqtt_topic = NULL;
        }

        if(mqttPara->mqtt_payload != NULL)
        {
            memset(mqttPara->mqtt_payload, 0, strlen(mqttPara->mqtt_payload));
            free(mqttPara->mqtt_payload);
            mqttPara->mqtt_payload = NULL;
        }
        free(RespBufTemp);
    }
    return ret;
}


#define _DEFINE_AT_CNF_IND_INTERFACE_

void atBc26ApplMqttProcCmsCnf(CmsApplCnf *pCmsCnf)
{
    UINT8 hdrIndex = 0;
    ApplCnfHandler applCnfHdr = PNULL;
    UINT16 primId = 0;

    OsaDebugBegin(pCmsCnf != NULL, 0, 0, 0);
    //return;
    OsaDebugEnd();

    primId  = AT_GET_CMI_PRIM_ID(pCmsCnf->header.primId);

    while (mqttBc26CmsCnfHdrList[hdrIndex].primId != 0)
    {
        if (mqttBc26CmsCnfHdrList[hdrIndex].primId == primId)
        {
            applCnfHdr = mqttBc26CmsCnfHdrList[hdrIndex].applCnfHdr;
            break;
        }
        hdrIndex++;
    }

    if (applCnfHdr != PNULL)
    {
        (*applCnfHdr)(pCmsCnf->header.srcHandler, pCmsCnf->header.rc, pCmsCnf->body);
    }
    else
    {
        OsaDebugBegin(applCnfHdr != NULL, 0, 0, 0);

        OsaDebugEnd();
    }

    return;
}

void atBc26ApplMqttProcCmsInd(CmsApplInd *pCmsInd)
{
    UINT8 hdrIndex = 0;
    ApplIndHandler applIndHdr = PNULL;
    UINT16 primId = 0;

    OsaDebugBegin(pCmsInd != NULL, 0, 0, 0);
    //return;
    OsaDebugEnd();

    primId  = AT_GET_CMI_PRIM_ID(pCmsInd->header.primId);

    while (mqttBc26CmsIndHdrList[hdrIndex].primId != 0)
    {
        if (mqttBc26CmsIndHdrList[hdrIndex].primId == primId)
        {
            applIndHdr = mqttBc26CmsIndHdrList[hdrIndex].applIndHdr;
            break;
        }
        hdrIndex++;
    }

    if (applIndHdr != PNULL)
    {
        (*applIndHdr)(pCmsInd->header.reqHandler, pCmsInd->body);
    }
    else
    {
        OsaDebugBegin(applIndHdr != NULL, 0, 0, 0);

        OsaDebugEnd();
    }

    return;
}


