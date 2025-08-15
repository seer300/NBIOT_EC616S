/******************************************************************************

*(C) Copyright 2018 EIGENCOMM International Ltd.

* All Rights Reserved

******************************************************************************
*  Filename: atec_dev.c
*
*  Description: Process cloud related AT commands
*
*  History:
*
*  Notes:
*
******************************************************************************/
#include <stdio.h>
#include <string.h>
#include "cmsis_os2.h"
#include "cmimm.h"
#include "at_util.h"
#include "at_mqtt_task.h"
#include "atec_bc26_mqtt.h"
#include "atec_bc26_mqtt_cnf_ind.h"
#include "ec_mqtt_api.h"
#include "app_user_atcmd.h"

//extern ATCAtpCtrl atcmd_ctrl[1];

static mqtt_pub_data mqttPubTempData;
static CHAR *mqttInputDataPtr = NULL;
static INT32 mqttDataTotalLength = 0;

#define _DEFINE_AT_REQ_FUNCTION_LIST_


static bool atParserCheckHexstr(const UINT8* hexStr)
{
    int len = strlen((const char *)hexStr);
    int i = 0;	
    if((len-3) % 2 != 0)
    {    	
        	return 0;
    	}
	
    for(i = 0; i < (len-3); i ++)
    {
        if(!((hexStr[i] >= '0' && hexStr[i] <= '9')
            ||(hexStr[i] >= 'a' && hexStr[i] <= 'f')
            || (hexStr[i] >= 'A' && hexStr[i] <= 'F')))
            {	            
            	return 0;
            	}
    }
    return 1;
}



/**
  \fn          CmsRetId mqttCFG(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   paramValuePtr
  \param[in]   paramNumbMax
  \param[in]   paramNumbReal
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId  mqttBc26CFG(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32 operaType = (UINT32)pAtCmdReq->operaType;
    UINT8 mqttCfg[MQTTCFG_CFG_MAX_LEN+1] = {0};    
    INT32 tcpId;
    INT32 echomode;
    INT32 sendFormat;
    INT32 recvFormat;
    INT32 keepAliveTime;
	INT32 ShowRecvFlag;  //20220915 BC260Y SBT
    INT32 pktTimeout;
    INT32 retryTimeout;
    INT32 timeoutNotice;
    INT32 cleanSession;
    INT32 willFlag;
    INT32 willOptionQos;
    INT32 willOptionRetained;
    UINT8 willOptionTopic[MQTTCFG_5_WILLTOPIC_MAX_LEN+1] = {0};
    UINT8 willOptionMessage[MQTTCFG_6_WILLMSG_MAX_LEN+1] = {0};
    INT32 version;
    CHAR *aliProductKey = NULL;  
    CHAR *aliDeviceName = NULL;  
    CHAR *aliDeviceSecret = NULL;  
    CHAR *aliProductName = NULL;       
    CHAR *aliProductSecret = NULL;    
    CHAR *aliAuthType = NULL;    
    CHAR *aliSignMethod = NULL;    
    CHAR *aliAuthMode = NULL;       
    CHAR *aliSecureMode = NULL;       
    CHAR *instanceId = NULL;       
    INT32 aliDynRegUsed = 0;    
    UINT8 sslType[MQTTCFG_1_SSL_MAX_LEN+1] = {0};
    INT32 cloudType;
    INT32 payloadType;    
    mqtt_cfg_data cfgData;
    UINT16 length = 0;
    mqtt_context *mqttNewContext = NULL;
    CHAR atRspBuf[160] = {0};
    CHAR *atRspBufTemp = NULL;
    CHAR *eccKey = NULL;
    CHAR *caKey = NULL;
    CHAR *pskKey = NULL;
    CHAR *pskIdentity = NULL;
    CHAR *caKeyTemp = NULL;
    CHAR *hostName = NULL;

    memset(&cfgData, 0, sizeof(cfgData));

    switch (operaType)
    {
        case AT_TEST_REQ:            /* AT+QTCFG=? */
        {
        #ifdef FEATURE_BC260Y_AT_ENABLE
			rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+QMTCFG: \"echomode\",(0-4),(0,1)\r\n+QMTCFG: \"dataformat\",(0-4),(0,1),(0,1)\r\n+QMTCFG: \"keepalive\",(0-4),(0-3600)\r\n+QMTCFG: \"session\",(0-4),(0,1)\r\n+QMTCFG: \"timeout\",(0-4),(1-60),(1-10),(0,1)\r\n+QMTCFG: \"will\",(0-4),(0,1),(0-2),(0,1),\"will_topic\",\"will_msg\"\r\n+QMTCFG: \"version\",(0-4),(0,1)\r\n+QMTCFG: \"aliauth\",(0-4),<productkey>,<devicename>,<devicesecret>\r\n\+QMTCFG: \"showrecvlen\",(0-4),(0,1)\r\n");
		#else
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+QMTCFG:\"echomode\",(0),(0,1)\r\n+QMTCFG:\"dataformat\",(0),(0,1),(0,1)\r\n+QMTCFG:\"keepalive\",(0),(0-3600)\r\n+QMTCFG:\"session\",(0),(0,1)\r\n+QMTCFG:\"timeout\",(0),(1-60),(1-10),(0,1)\r\n+QMTCFG:\"will\",(0),(0,1),(0-2),(0,1),\"will_topic\",\"will_msg\"\r\n+QMTCFG:\"version\",(0),(3,4)\r\n+QMTCFG:\"aliauth\",(0),\"productkey\",\"devicename\",\"devicesecret\"\r\n\+QMTCFG:\"showrecvlen\",(0),(0,1)\r\n");
		#endif
			break;
        }

        case AT_SET_REQ:              /* AT+ECMTCFG= */
        {           
            if((ret = atGetStrValue(pAtCmdReq->pParamList, 0, mqttCfg, MQTTCFG_CFG_MAX_LEN, &length , (CHAR *)MQTTCFG_CFG_STR_DEF)) != AT_PARA_ERR)
            {
                if(strcmp((CHAR*)mqttCfg, "echomode") == 0)
                {
                    if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &tcpId, MQTTCFG_TCP_ID_MIN, MQTTCFG_TCP_ID_MAX, MQTTCFG_TCP_ID_DEF)) != AT_PARA_ERR)
                    {
                        if((ret = atGetNumValue(pAtCmdReq->pParamList, 2, &echomode, MQTTCFG_2_ECHO_MIN, MQTTCFG_2_ECHO_MAX, MQTTCFG_2_ECHO_DEF)) == AT_PARA_OK)
                        {
                            cfgData.decParam1 = echomode;
                            ret = mqtt_client_config(MQTT_CONFIG_ECHOMODE, tcpId, &cfgData);
                        }
                        if(ret == AT_PARA_DEFAULT)
                        {
                        	// ********  MeiG KT add for BC260Y 2022.10.22  start ******
							#ifdef FEATURE_BC260Y_AT_ENABLE
							mqttNewContext = bc260y_mqttFindContext(tcpId);
							#else
                            mqttNewContext = mqttFindContext(tcpId);
							#endif
							// ********  MeiG KT add for BC260Y 2022.10.22  end ******
                            if(mqttNewContext != NULL)
                            {
#ifdef FEATURE_BC260Y_AT_ENABLE                              
                                sprintf(atRspBuf, "+QMTCFG: %d",mqttNewContext->echomode);
#else
                                sprintf(atRspBuf, "+QMTCFG: \"echomode\",%d",mqttNewContext->echomode);
#endif
								rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)atRspBuf);
                            }
                            else
                            {
                                rc = atcReply(reqHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_ALLOW, NULL);
                            }
                            break;
                        }
                    }
                }
                else if(strcmp((CHAR*)mqttCfg, "dataformat") == 0)
                {
                    if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &tcpId, MQTTCFG_TCP_ID_MIN, MQTTCFG_TCP_ID_MAX, MQTTCFG_TCP_ID_DEF)) != AT_PARA_ERR)
                    {
                        if((ret = atGetNumValue(pAtCmdReq->pParamList, 2, &sendFormat, MQTTCFG_2_TXFORMAT_MIN, MQTTCFG_2_TXFORMAT_MAX, MQTTCFG_2_TXFORMAT_DEF)) == AT_PARA_OK)
                        {
                            if((ret = atGetNumValue(pAtCmdReq->pParamList, 3, &recvFormat, MQTTCFG_3_RXFORMAT_MIN, MQTTCFG_3_RXFORMAT_MAX, MQTTCFG_3_RXFORMAT_DEF)) != AT_PARA_ERR)
                            {
                                cfgData.decParam1 = sendFormat;
                                cfgData.decParam2 = recvFormat;
                                ret = mqtt_client_config(MQTT_CONFIG_DATAFORMAT, tcpId, &cfgData);
                            }
                        }
                        else
                        {
                            if(ret == AT_PARA_DEFAULT)
                            {
                                // ********  MeiG KT add for BC260Y 2022.10.22  start ******
								#ifdef FEATURE_BC260Y_AT_ENABLE
								mqttNewContext = bc260y_mqttFindContext(tcpId);
								#else
	                            mqttNewContext = mqttFindContext(tcpId);
								#endif
								// ********  MeiG KT add for BC260Y 2022.10.22  end ******
                                if(mqttNewContext != NULL)
                                {
#ifdef FEATURE_BC260Y_AT_ENABLE 
                                    sprintf(atRspBuf, "+QMTCFG: %d,%d",mqttNewContext->send_data_format,mqttNewContext->recv_data_format);
#else
									sprintf(atRspBuf, "+QMTCFG: \"dataformat\",%d,%d",mqttNewContext->send_data_format,mqttNewContext->recv_data_format);
#endif
									rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)atRspBuf);
                                }
                                else
                                {
                                    rc = atcReply(reqHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_ALLOW, NULL);
                                }
                                break;
                            }
                        }
                    }
                }
                else if(strcmp((CHAR*)mqttCfg, "keepalive") == 0)
                {
                    if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &tcpId, MQTTCFG_TCP_ID_MIN, MQTTCFG_TCP_ID_MAX, MQTTCFG_TCP_ID_DEF)) != AT_PARA_ERR)
                    {
                        if((ret = atGetNumValue(pAtCmdReq->pParamList, 2, &keepAliveTime, MQTTCFG_2_KEEPALIVE_MIN, MQTTCFG_2_KEEPALIVE_MAX, MQTTCFG_2_KEEPALIVE_DEF)) == AT_PARA_OK)
                        {
                            cfgData.decParam1 = keepAliveTime;
                            ret = mqtt_client_config(MQTT_CONFIG_KEEPALIVE, tcpId, &cfgData);
                        }
                        if(ret == AT_PARA_DEFAULT)
                        {
                            // ********  MeiG KT add for BC260Y 2022.10.22  start ******
							#ifdef FEATURE_BC260Y_AT_ENABLE
							mqttNewContext = bc260y_mqttFindContext(tcpId);
							#else
                            mqttNewContext = mqttFindContext(tcpId);
							#endif
							// ********  MeiG KT add for BC260Y 2022.10.22  end ******
                            if(mqttNewContext != NULL)
                            {
#ifdef FEATURE_BC260Y_AT_ENABLE 
								sprintf(atRspBuf, "+QMTCFG: %d",mqttNewContext->keepalive);
#else
                                sprintf(atRspBuf, "+QMTCFG: \"keepalive\",%d",mqttNewContext->keepalive);
#endif
                                rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)atRspBuf);
                            }
                            else
                            {
                                rc = atcReply(reqHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_ALLOW, NULL);
                            }
                            break;
                        }
                    }
                }
                else if(strcmp((CHAR*)mqttCfg, "session") == 0)
                {
                    if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &tcpId, MQTTCFG_TCP_ID_MIN, MQTTCFG_TCP_ID_MAX, MQTTCFG_TCP_ID_DEF)) != AT_PARA_ERR)
                    {
                        if((ret = atGetNumValue(pAtCmdReq->pParamList, 2, &cleanSession, MQTTCFG_2_SESSION_MIN, MQTTCFG_2_SESSION_MAX, MQTTCFG_2_SESSION_DEF)) == AT_PARA_OK)
                        {
                            cfgData.decParam1 = cleanSession;
                            ret = mqtt_client_config(MQTT_CONFIG_SEESION, tcpId, &cfgData);
                        }
                        if(ret == AT_PARA_DEFAULT)
                        {
                            // ********  MeiG KT add for BC260Y 2022.10.22  start ******
							#ifdef FEATURE_BC260Y_AT_ENABLE
							mqttNewContext = bc260y_mqttFindContext(tcpId);
							#else
                            mqttNewContext = mqttFindContext(tcpId);
							#endif
							// ********  MeiG KT add for BC260Y 2022.10.22  end ******
                            if(mqttNewContext != NULL)
                            {
#ifdef FEATURE_BC260Y_AT_ENABLE 
								sprintf(atRspBuf, "+QMTCFG: %d",mqttNewContext->session);
#else                            
                                sprintf(atRspBuf, "+QMTCFG: \"session\",%d",mqttNewContext->session);
#endif
								rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)atRspBuf);
                            }
                            else
                            {
                                rc = atcReply(reqHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_ALLOW, NULL);
                            }
                            break;
                        }
                    }
                }
                else if(strcmp((CHAR*)mqttCfg, "timeout") == 0)
                {
                    if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &tcpId, MQTTCFG_TCP_ID_MIN, MQTTCFG_TCP_ID_MAX, MQTTCFG_TCP_ID_DEF)) != AT_PARA_ERR)
                    {
                        if((ret = atGetNumValue(pAtCmdReq->pParamList, 2, &pktTimeout, MQTTCFG_2_PKT_MIN, MQTTCFG_2_PKT_MAX, MQTTCFG_2_PKT_DEF)) == AT_PARA_OK)
                        {
                            if((ret = atGetNumValue(pAtCmdReq->pParamList, 3, &retryTimeout, MQTTCFG_3_RETRY_MIN, MQTTCFG_3_RETRY_MAX, MQTTCFG_3_RETRY_DEF)) != AT_PARA_ERR)
                            {
                                if((ret = atGetNumValue(pAtCmdReq->pParamList, 4, &timeoutNotice, MQTTCFG_4_NOTICE_MIN, MQTTCFG_4_NOTICE_MAX, MQTTCFG_4_NOTICE_DEF)) != AT_PARA_ERR)
                                {
                                    cfgData.decParam1 = pktTimeout;
                                    cfgData.decParam2 = retryTimeout;
                                    cfgData.decParam3 = timeoutNotice;
                                    ret = mqtt_client_config(MQTT_CONFIG_TIMEOUT, tcpId, &cfgData);
                                }
                            }
                        }
                        else
                        {
                            if(ret == AT_PARA_DEFAULT)
                            {
                                // ********  MeiG KT add for BC260Y 2022.10.22  start ******
								#ifdef FEATURE_BC260Y_AT_ENABLE
								mqttNewContext = bc260y_mqttFindContext(tcpId);
								#else
	                            mqttNewContext = mqttFindContext(tcpId);
								#endif
								// ********  MeiG KT add for BC260Y 2022.10.22  end ******
                                if(mqttNewContext != NULL)
                                {
#ifdef FEATURE_BC260Y_AT_ENABLE                                 
									sprintf(atRspBuf, "+QMTCFG: %d,%d,%d",mqttNewContext->pkt_timeout,mqttNewContext->retry_time,mqttNewContext->timeout_notice);
#else
									sprintf(atRspBuf, "+QMTCFG: \"timeout\",%d,%d,%d",mqttNewContext->pkt_timeout,mqttNewContext->retry_time,mqttNewContext->timeout_notice);
#endif
									rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)atRspBuf);
                                }
                                else
                                {
                                    rc = atcReply(reqHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_ALLOW, NULL);
                                }
                                break;
                            }
                        }
                    }
                }
                else if(strcmp((CHAR*)mqttCfg, "will") == 0)
                {
                    if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &tcpId, MQTTCFG_TCP_ID_MIN, MQTTCFG_TCP_ID_MAX, MQTTCFG_TCP_ID_DEF)) != AT_PARA_ERR)
                    {
                        if((ret = atGetNumValue(pAtCmdReq->pParamList, 2, &willFlag, MQTTCFG_2_WILLFLAG_MIN, MQTTCFG_2_WILLFLAG_MAX, MQTTCFG_2_WILLFLAG_DEF)) == AT_PARA_OK)
                        {
                            if((ret = atGetNumValue(pAtCmdReq->pParamList, 3, &willOptionQos, MQTTCFG_3_WILLQOS_MIN, MQTTCFG_3_WILLQOS_MAX, MQTTCFG_3_WILLQOS_DEF)) != AT_PARA_ERR)
                            {
                                if((ret = atGetNumValue(pAtCmdReq->pParamList, 4, &willOptionRetained, MQTTCFG_4_WILLQRETAIN_MIN, MQTTCFG_4_WILLQRETAIN_MAX, MQTTCFG_4_WILLQRETAIN_DEF)) != AT_PARA_ERR)
                                {
                                    if((ret = atGetStrValue(pAtCmdReq->pParamList, 5, willOptionTopic, MQTTCFG_5_WILLTOPIC_MAX_LEN, &length , (CHAR *)MQTTCFG_5_WILLTOPIC_STR_DEF)) != AT_PARA_ERR)
                                    {
                                        if((ret = atGetStrValue(pAtCmdReq->pParamList, 6, willOptionMessage, MQTTCFG_6_WILLMSG_MAX_LEN, &length , (CHAR *)MQTTCFG_6_WILLMSG_STR_DEF)) != AT_PARA_ERR)
                                        {	if(willFlag == 1)
                                        	{
                                        		if(willOptionTopic == NULL || willOptionMessage == NULL)
                                        		{
													rc = atcReply(reqHandle, AT_RC_ERROR, CME_OPERATION_NOT_ALLOW, NULL);
                                        		}
                                        	}
                                            cfgData.decParam1 = willFlag;
                                            cfgData.decParam2 = willOptionQos;
                                            cfgData.decParam3 = willOptionRetained;
                                            cfgData.strParam1 = (CHAR *)willOptionTopic;
                                            cfgData.strParam2 = (CHAR *)willOptionMessage;
                                            ret = mqtt_client_config(MQTT_CONFIG_WILL, tcpId, &cfgData);
                                        }
                                    }
                                }
                            }
                        }
                        else
                        {
                            if(ret == AT_PARA_DEFAULT)
                            {
                                // ********  MeiG KT add for BC260Y 2022.10.22  start ******
								#ifdef FEATURE_BC260Y_AT_ENABLE
								mqttNewContext = bc260y_mqttFindContext(tcpId);
								#else
	                            mqttNewContext = mqttFindContext(tcpId);
								#endif
								// ********  MeiG KT add for BC260Y 2022.10.22  end ******
                                if(mqttNewContext != NULL)
                                {
                                    if(mqttNewContext->mqtt_connect_data.will.topicName.cstring == NULL)
                                    {
                                    #ifdef FEATURE_BC260Y_AT_ENABLE
									if(mqttNewContext->mqtt_connect_data.willFlag == 0)
									{
										sprintf(atRspBuf,"+QMTCFG: 0");
									}
									else
									{
										sprintf(atRspBuf, "+QMTCFG: %d,%d,%d,,",mqttNewContext->mqtt_connect_data.willFlag,mqttNewContext->mqtt_connect_data.will.qos,
										mqttNewContext->mqtt_connect_data.will.retained);

									}
									#else
                                        sprintf(atRspBuf, "+QMTCFG: \"will\",%d,%d,%d,,",mqttNewContext->mqtt_connect_data.willFlag,mqttNewContext->mqtt_connect_data.will.qos,
										mqttNewContext->mqtt_connect_data.will.retained);
									#endif
                                        rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)atRspBuf);
                                    }
                                    else
                                    {
                                        length = strlen(mqttNewContext->mqtt_connect_data.will.topicName.cstring) + strlen(mqttNewContext->mqtt_connect_data.will.message.cstring);
                                        atRspBufTemp = malloc(length+40);
                                        memset(atRspBufTemp, 0, (length+40));
#ifndef FEATURE_BC260Y_AT_ENABLE

										sprintf(atRspBufTemp, "+QMTCFG: \"will\",%d,%d,%d,%s,%s",mqttNewContext->mqtt_connect_data.willFlag,mqttNewContext->mqtt_connect_data.will.qos,
                                            mqttNewContext->mqtt_connect_data.will.retained,mqttNewContext->mqtt_connect_data.will.topicName.cstring,mqttNewContext->mqtt_connect_data.will.message.cstring);
#else
										if(mqttNewContext->mqtt_connect_data.willFlag == 0)
										{
											sprintf(atRspBufTemp,"+QMTCFG: %d",mqttNewContext->mqtt_connect_data.willFlag);
										}
										else
										{
											sprintf(atRspBufTemp, "+QMTCFG: %d,%d,%d,%s,%s",mqttNewContext->mqtt_connect_data.willFlag,mqttNewContext->mqtt_connect_data.will.qos,
												mqttNewContext->mqtt_connect_data.will.retained,mqttNewContext->mqtt_connect_data.will.topicName.cstring,mqttNewContext->mqtt_connect_data.will.message.cstring);
										
										}
#endif
										rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)atRspBufTemp);
                                        free(atRspBufTemp);
                                    }
                                }
                                else
                                {
                                    rc = atcReply(reqHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_ALLOW, NULL);
                                }
                                break;
                            }
                        }
                    }
                }
                else if(strcmp((CHAR*)mqttCfg, "version") == 0)
                {
                    if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &tcpId, MQTTCFG_TCP_ID_MIN, MQTTCFG_TCP_ID_MAX, MQTTCFG_TCP_ID_DEF)) != AT_PARA_ERR)
                    {
                    
#ifdef FEATURE_BC260Y_AT_ENABLE
                        if((ret = atGetNumValue(pAtCmdReq->pParamList, 2, &version, 0, 1, 0)) == AT_PARA_OK)
                        {
							version+=3;	
							cfgData.decParam1 = version;
                            ret = mqtt_client_config(MQTT_CONFIG_VERSION, tcpId, &cfgData);
                        	}
#else
						if((ret = atGetNumValue(pAtCmdReq->pParamList, 2, &version, MQTTCFG_2_VERSION_MIN, MQTTCFG_2_VERSION_MAX, MQTTCFG_2_VERSION_DEF)) == AT_PARA_OK)
						{
							cfgData.decParam1 = version;
                            ret = mqtt_client_config(MQTT_CONFIG_VERSION, tcpId, &cfgData);
						}
#endif

                        if(ret == AT_PARA_DEFAULT)
                        {
                            // ********  MeiG KT add for BC260Y 2022.10.22  start ******
							#ifdef FEATURE_BC260Y_AT_ENABLE
							mqttNewContext = bc260y_mqttFindContext(tcpId);
							#else
                            mqttNewContext = mqttFindContext(tcpId);
							#endif
							// ********  MeiG KT add for BC260Y 2022.10.22  end ******
                            if(mqttNewContext != NULL)
                            {
                            
#ifdef FEATURE_BC260Y_AT_ENABLE
		                    	sprintf(atRspBuf, "+QMTCFG: %d",mqttNewContext->version-3);
#else
                                sprintf(atRspBuf, "+QMTCFG: \"version\",%d",mqttNewContext->version);
#endif
								rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)atRspBuf);
                            }
                            else
                            {
                                rc = atcReply(reqHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_ALLOW, NULL);
                            }
                            break;
                        }
                    }
                }
                else if(strcmp((CHAR*)mqttCfg, "aliauth") == 0)
                {
                    if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &tcpId, MQTTCFG_TCP_ID_MIN, MQTTCFG_TCP_ID_MAX, MQTTCFG_TCP_ID_DEF)) != AT_PARA_ERR)
                    {
                        if((ret = atCheckParaDefaultFlag(pAtCmdReq, 2)) == AT_PARA_OK)
                        {
                            aliProductKey = malloc(MQTTCFG_2_PRODKEY_MAX_LEN+1);
                            memset(aliProductKey, 0, (MQTTCFG_2_PRODKEY_MAX_LEN+1));
                            atGetStrValue(pAtCmdReq->pParamList, 2, (UINT8 *)aliProductKey, MQTTCFG_2_PRODKEY_MAX_LEN, &length , (CHAR *)MQTTCFG_2_PRODKEY_STR_DEF);
                        }
                        else
                        {
                            if(ret == AT_PARA_DEFAULT)
                            {
                                // ********  MeiG KT add for BC260Y 2022.10.22  start ******
								#ifdef FEATURE_BC260Y_AT_ENABLE
								mqttNewContext = bc260y_mqttFindContext(tcpId);
								#else
	                            mqttNewContext = mqttFindContext(tcpId);
								#endif
								// ********  MeiG KT add for BC260Y 2022.10.22  end ******
                                if(mqttNewContext != NULL)
                                {
                                    if(mqttNewContext->aliAuth.device_name == NULL)
                                    {
#ifdef FEATURE_BC260Y_AT_ENABLE
									   // ********	MeiG KT add for BC260Y 2022.10.22  start ******
	                                   sprintf(atRspBuf, "+QMTCFG: ,,,");
										// ********  MeiG KT add for BC260Y 2022.10.22  end ******
#else
	                                   sprintf(atRspBuf, "+QMTCFG: \"aliauth\",,,");
#endif
     
                                        rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)atRspBuf);
                                    }
                                    else
                                    {
#ifdef FEATURE_BC260Y_AT_ENABLE
										sprintf(atRspBuf, "+QMTCFG: %s,%s,%s",mqttNewContext->aliAuth.device_name,mqttNewContext->aliAuth.device_secret,mqttNewContext->aliAuth.product_key);
#else
										sprintf(atRspBuf, "+QMTCFG: \"aliauth\",%s,%s,%s",mqttNewContext->aliAuth.device_name,mqttNewContext->aliAuth.device_secret,mqttNewContext->aliAuth.product_key);
#endif
                                        rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)atRspBuf);
                                    }
                                }
                                else
                                {
                                    rc = atcReply(reqHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_ALLOW, NULL);
                                }
                                break;
                            }
                        }
                        if((ret = atCheckParaDefaultFlag(pAtCmdReq, 3)) == AT_PARA_OK)
                        {
                            aliDeviceName = malloc(MQTTCFG_3_DEVICENAME_MAX_LEN+1);
                            memset(aliDeviceName, 0, (MQTTCFG_3_DEVICENAME_MAX_LEN+1));
                            atGetStrValue(pAtCmdReq->pParamList, 3, (UINT8 *)aliDeviceName, MQTTCFG_3_DEVICENAME_MAX_LEN, &length , (CHAR *)MQTTCFG_3_DEVICENAME_STR_DEF);
                        }
                        if((ret = atCheckParaDefaultFlag(pAtCmdReq, 4)) == AT_PARA_OK)
                        {
                            aliDeviceSecret = malloc(MQTTCFG_4_DEVICESECRET_MAX_LEN+1);
                            memset(aliDeviceSecret, 0, (MQTTCFG_4_DEVICESECRET_MAX_LEN+1));
                            atGetStrValue(pAtCmdReq->pParamList, 4, (UINT8 *)aliDeviceSecret, MQTTCFG_4_DEVICESECRET_MAX_LEN, &length , (CHAR *)MQTTCFG_4_DEVICESECRET_STR_DEF);
                        }
                        if((ret = atCheckParaDefaultFlag(pAtCmdReq, 5)) == AT_PARA_OK)
                        {
                            aliProductName = malloc(MQTTCFG_5_PRODNAME_MAX_LEN+1);
                            memset(aliProductName, 0, (MQTTCFG_5_PRODNAME_MAX_LEN+1));
                            atGetStrValue(pAtCmdReq->pParamList, 5, (UINT8 *)aliProductName, MQTTCFG_5_PRODNAME_MAX_LEN, &length , (CHAR *)MQTTCFG_5_PRODNAME_STR_DEF);
                        }
                        if((ret = atCheckParaDefaultFlag(pAtCmdReq, 6)) == AT_PARA_OK)
                        {
                            aliProductSecret = malloc(MQTTCFG_6_PRODSECRET_MAX_LEN+1);
                            memset(aliProductSecret, 0, (MQTTCFG_6_PRODSECRET_MAX_LEN+1));
                            atGetStrValue(pAtCmdReq->pParamList, 6, (UINT8 *)aliProductSecret, MQTTCFG_6_PRODSECRET_MAX_LEN, &length , (CHAR *)MQTTCFG_6_PRODSECRET_STR_DEF);
                        }
                        if((ret = atCheckParaDefaultFlag(pAtCmdReq, 7)) == AT_PARA_OK)       /*register, regnwl*/ 
                        {
                            aliAuthType = malloc(MQTTCFG_7_AUTHTYPE_MAX_LEN+1);
                            memset(aliAuthType, 0, (MQTTCFG_7_AUTHTYPE_MAX_LEN+1));
                            atGetStrValue(pAtCmdReq->pParamList, 7, (UINT8 *)aliAuthType, MQTTCFG_7_AUTHTYPE_MAX_LEN, &length , (CHAR *)MQTTCFG_7_AUTHTYPE_STR_DEF);
                        }
                        if((ret = atCheckParaDefaultFlag(pAtCmdReq, 8)) == AT_PARA_OK)       /*hmac_sha1, hmac_sha256, hmac_md5*/  
                        {
                            aliSignMethod = malloc(MQTTCFG_8_SIGNMETHOD_MAX_LEN+1);
                            memset(aliSignMethod, 0, (MQTTCFG_8_SIGNMETHOD_MAX_LEN+1));
                            atGetStrValue(pAtCmdReq->pParamList, 8, (UINT8 *)aliSignMethod, MQTTCFG_8_SIGNMETHOD_MAX_LEN, &length , (CHAR *)MQTTCFG_8_SIGNMETHOD_STR_DEF);
                        }
                        if((ret = atCheckParaDefaultFlag(pAtCmdReq, 9)) == AT_PARA_OK)       /*tls-psk, tls-ca*/
                        {
                            aliAuthMode = malloc(MQTTCFG_9_AUTHMODE_MAX_LEN+1);
                            memset(aliAuthMode, 0, (MQTTCFG_9_AUTHMODE_MAX_LEN+1));
                            atGetStrValue(pAtCmdReq->pParamList, 9, (UINT8 *)aliAuthMode, MQTTCFG_9_AUTHMODE_MAX_LEN, &length , (CHAR *)MQTTCFG_9_AUTHMODE_STR_DEF);
                        }
                        if((ret = atCheckParaDefaultFlag(pAtCmdReq, 10)) == AT_PARA_OK)       /*secure mode, -2  2*/
                        {
                            aliSecureMode = malloc(MQTTCFG_10_SECUREMODE_MAX_LEN+1);
                            memset(aliSecureMode, 0, (MQTTCFG_10_SECUREMODE_MAX_LEN+1));
                            atGetStrValue(pAtCmdReq->pParamList, 10, (UINT8 *)aliSecureMode, MQTTCFG_10_SECUREMODE_MAX_LEN, &length , (CHAR *)MQTTCFG_10_SECUREMODE_STR_DEF);
                        }
                        if((ret = atCheckParaDefaultFlag(pAtCmdReq, 11)) == AT_PARA_OK)       /*instanceId,  */
                        {
                            instanceId = malloc(MQTTCFG_11_INSTANCEID_MAX_LEN+1);
                            memset(instanceId, 0, (MQTTCFG_11_INSTANCEID_MAX_LEN+1));
                            atGetStrValue(pAtCmdReq->pParamList, 11, (UINT8 *)instanceId, MQTTCFG_11_INSTANCEID_MAX_LEN, &length , (CHAR *)MQTTCFG_11_INSTANCEID_STR_DEF);
                        }
                        
                        if((ret = atCheckParaDefaultFlag(pAtCmdReq, 12)) == AT_PARA_OK)
                        {
                            atGetNumValue(pAtCmdReq->pParamList, 12, &aliDynRegUsed, MQTTCFG_12_DYNREGUSED_MIN, MQTTCFG_12_DYNREGUSED_MAX, MQTTCFG_12_DYNREGUSED_DEF);
                        }

                        cfgData.strParam1 = (CHAR *)aliProductKey;
                        cfgData.strParam2 = (CHAR *)aliDeviceName;
                        cfgData.strParam3 = (CHAR *)aliDeviceSecret;
                        cfgData.strParam4 = (CHAR *)aliProductName;
                        cfgData.strParam5 = (CHAR *)aliProductSecret;
                        cfgData.strParam6 = (CHAR *)aliAuthType;
                        cfgData.strParam7 = (CHAR *)aliSignMethod;
                        cfgData.strParam8 = (CHAR *)aliAuthMode;
                        cfgData.strParam9 = (CHAR *)aliSecureMode;
                        cfgData.strParam10 = (CHAR *)instanceId;
                        cfgData.decParam1 = aliDynRegUsed;
                        
                        ret = mqtt_client_config(MQTT_CONFIG_ALIAUTH, tcpId, &cfgData);                        
                    }
                }
                else if(strcmp((CHAR*)mqttCfg, "cloud") == 0)
                {
                    if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &tcpId, MQTTCFG_TCP_ID_MIN, MQTTCFG_TCP_ID_MAX, MQTTCFG_TCP_ID_DEF)) != AT_PARA_ERR)
                    {
                        if((ret = atGetNumValue(pAtCmdReq->pParamList, 2, &cloudType, MQTTCFG_2_CLOUD_MIN, MQTTCFG_2_CLOUD_MAX, MQTTCFG_2_CLOUD_DEF)) == AT_PARA_OK)
                        {
                            if((ret = atGetNumValue(pAtCmdReq->pParamList, 3, &payloadType, MQTTCFG_3_PAYLOADTYPE_MIN, MQTTCFG_3_PAYLOADTYPE_MAX, MQTTCFG_3_PAYLOADTYPE_DEF)) == AT_PARA_OK)
                            {
                                cfgData.decParam1 = cloudType;
                                cfgData.decParam2 = payloadType;
                                ret = mqtt_client_config(MQTT_CONFIG_CLOUD, tcpId, &cfgData);
                            }
                        }
                        else
                        {
                            if(ret == AT_PARA_DEFAULT)
                            {
                                // ********  MeiG KT add for BC260Y 2022.10.22  start ******
								#ifdef FEATURE_BC260Y_AT_ENABLE
								mqttNewContext = bc260y_mqttFindContext(tcpId);
								#else
	                            mqttNewContext = mqttFindContext(tcpId);
								#endif
								// ********  MeiG KT add for BC260Y 2022.10.22  end ******
                                if(mqttNewContext != NULL)
                                {
                                
#ifdef FEATURE_BC260Y_AT_ENABLE
                                    sprintf(atRspBuf, "+ECMTCFG: %d,%d",mqttNewContext->cloud_type,mqttNewContext->payloadType);
#else
									sprintf(atRspBuf, "+ECMTCFG: \"cloud\",%d,%d",mqttNewContext->cloud_type,mqttNewContext->payloadType);	
#endif
                                    rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)atRspBuf);
                                }
                                else
                                {
                                    rc = atcReply(reqHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_ALLOW, NULL);
                                }
                                break;
                            }
                        }
                    }
                }  
                else if(strcmp((CHAR*)mqttCfg, "ssl") == 0)
                {
                    if((ret = atGetStrValue(pAtCmdReq->pParamList, 1, sslType, MQTTCFG_1_SSL_MAX_LEN, &length , (CHAR *)MQTTCFG_1_SSL_STR_DEF)) == AT_PARA_OK)
                    {
                        if(strcmp((CHAR*)sslType, "psk") == 0)
                        {
                            length = 0;
                            atGetStrLength(pAtCmdReq->pParamList, 2, &length);
                            if(length > 0)
                            {
                                pskKey = malloc(length+1);
                                memset(pskKey, 0, (length+1));
                            }
                            if((ret = atGetStrValue(pAtCmdReq->pParamList, 2, (UINT8 *)pskKey, MQTTCFG_2_PSK_MAX_LEN, &length , (CHAR *)MQTTCFG_2_PSK_STR_DEF)) == AT_PARA_OK)
                            {
                                length = 0;
                                atGetStrLength(pAtCmdReq->pParamList, 3, &length);
                                if(length > 0)
                                {
                                    pskIdentity = malloc(length+1);
                                    memset(pskIdentity, 0, (length+1));
                                }
                                if((ret = atGetStrValue(pAtCmdReq->pParamList, 3, (UINT8 *)pskIdentity, MQTTCFG_3_PSKID_MAX_LEN, &length , (CHAR *)MQTTCFG_3_PSKID_STR_DEF)) == AT_PARA_OK)
                                {
                                    cfgData.decParam1 = MQTT_SSL_PSK;
                                    cfgData.strParam1 = pskKey;
                                    cfgData.strParam2 = pskIdentity;
                                    ret = mqtt_client_config(MQTT_CONFIG_SSL, 0, &cfgData);
                                }
                            }
                        }
                        else if(strcmp((CHAR*)sslType, "ecc") == 0)
                        {
                            length = 0;
                            atGetStrLength(pAtCmdReq->pParamList, 2, &length);
                            if(length > 0)
                            {
                                eccKey = malloc(length+1);
                                memset(eccKey, 0, (length+1));
                            }
                            if((ret = atGetStrValue(pAtCmdReq->pParamList, 2, (UINT8 *)eccKey, MQTTCFG_2_ECC_MAX_LEN, &length , (CHAR *)MQTTCFG_2_ECC_STR_DEF)) == AT_PARA_OK)
                            {
                                cfgData.decParam1 = MQTT_SSL_ECC;
                                cfgData.strParam1 = eccKey;
                                ret = mqtt_client_config(MQTT_CONFIG_SSL, 0, &cfgData);
                            }
                        }
                        else if(strcmp((CHAR*)sslType, "ca") == 0)
                        {
                            length = 0;
                            atGetStrLength(pAtCmdReq->pParamList, 2, &length);
                            if(length > 0)
                            {
                                caKey = malloc(length+1);
                                memset(caKey, 0, (length+1));
                            }
                            if((ret = atGetStrValue(pAtCmdReq->pParamList, 2, (UINT8 *)caKey, MQTTCFG_2_CA_MAX_LEN, &length , (CHAR *)MQTTCFG_2_CA_STR_DEF)) == AT_PARA_OK)
                            {
                                int count = 0;
                                int hh = 0;
                                cfgData.decParam1 = MQTT_SSL_CA;
                                //cfgData.strParam1 = caKey;
                                if(length >= MQTT_TLS_CA_SUB_SEQ_LEN)
                                {
                                    count = (length/MQTT_TLS_CA_SUB_SEQ_LEN);
                                }
                                
                                cfgData.strParam1 = malloc(length+count*6+80);
                                memset(cfgData.strParam1, 0, (length+count*6+80));
                                
                                sprintf((char*)cfgData.strParam1, "-----BEGIN CERTIFICATE-----\r\n");
                                
                                for(hh=0; hh<count; hh++)
                                {
                                    caKeyTemp = caKey+MQTT_TLS_CA_SUB_SEQ_LEN*hh;

                                    snprintf((char*)atRspBuf, MQTT_TLS_CA_SUB_SEQ_LEN+1, "%s", caKeyTemp);
                                    
                                    strcat(cfgData.strParam1, atRspBuf);
                                    memset(atRspBuf, 0, 128);
                                    strcat(cfgData.strParam1, "\r\n");
                                }
                                if((length%MQTT_TLS_CA_SUB_SEQ_LEN) > 0)
                                {
                                    memset(atRspBuf, 0, 128);
                                    caKeyTemp = caKey+MQTT_TLS_CA_SUB_SEQ_LEN*hh;
                                    length = (length%MQTT_TLS_CA_SUB_SEQ_LEN);
                                    snprintf((char*)atRspBuf, length+1, "%s", caKeyTemp);
                                    strcat(cfgData.strParam1, atRspBuf);
                                    strcat(cfgData.strParam1, "\r\n");
                                }
                                memset(atRspBuf, 0, 128);
                                sprintf((char*)atRspBuf, "-----END CERTIFICATE-----\r\n");
                                strcat(cfgData.strParam1, atRspBuf);

                                length = 0;
                                atGetStrLength(pAtCmdReq->pParamList, 3, &length);
                                if(length > 0)
                                {
                                    hostName = malloc(length+1);
                                    memset(hostName, 0, (length+1));
                                    if((ret = atGetStrValue(pAtCmdReq->pParamList, 3, (UINT8 *)hostName, MQTTCFG_3_NAME_MAX_LEN, &length , (CHAR *)MQTTCFG_3_NAME_STR_DEF)) == AT_PARA_OK)
                                    {
                                        cfgData.strParam2 = hostName;                                   
                                    }
                                }

                                ret = mqtt_client_config(MQTT_CONFIG_SSL, 0, &cfgData);
                            }
                        }
                    }
                } 
#ifdef FEATURE_BC260Y_AT_ENABLE                
				else if(strcmp((CHAR*)mqttCfg, "showrecvlen") == 0)
                {
                    if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &tcpId, MQTTCFG_TCP_ID_MIN, MQTTCFG_TCP_ID_MAX, MQTTCFG_TCP_ID_DEF)) != AT_PARA_ERR)
                    {
                        if((ret = atGetNumValue(pAtCmdReq->pParamList, 2, &ShowRecvFlag, 0, 1, 0)) == AT_PARA_OK)  //20220915 BC260Y SBT
                        {
                            cfgData.decParam1 = ShowRecvFlag;   //20220915 BC260Y SBT
                            ret = mqtt_client_config(MQTT_SHOW_FLAG, tcpId, &cfgData);
                        }
                        if(ret == AT_PARA_DEFAULT)
                        {
                            // ********  MeiG KT add for BC260Y 2022.10.22  start ******
							#ifdef FEATURE_BC260Y_AT_ENABLE
							mqttNewContext = bc260y_mqttFindContext(tcpId);
							#else
                            mqttNewContext = mqttFindContext(tcpId);
							#endif
							// ********  MeiG KT add for BC260Y 2022.10.22  end ******
                            if(mqttNewContext != NULL)
                            {
                                sprintf(atRspBuf, "+QMTCFG: %d",mqttNewContext->show_flag);
                                rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)atRspBuf);
                            }
                            else
                            {
                                rc = atcReply(reqHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_ALLOW, NULL);
                            }
                            break;
                        }
                    }
                }
#endif                
                else
                {
                    ret = MQTT_PARAM_ERR;
                }
            }

            if(MQTT_OK == ret)
            {
                rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
            }
            else
            {
                rc = atcReply(reqHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_ALLOW, NULL);
            }
            break;
        }

        default:
        {
            rc = atcReply(reqHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_ALLOW, NULL);
            break;
        }
    }

    return rc;
}


/**
  \fn          CmsRetId mqttOPEN(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   paramValuePtr
  \param[in]   paramNumbMax
  \param[in]   paramNumbReal
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId  mqttBc26OPEN(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32   operaType = (UINT32)pAtCmdReq->operaType;
    UINT8 mqttHost[MQTTOPEN_1_HOST_MAX_LEN+1] = {0};
    INT32 mqttPort;
    INT32 tcpId;
    UINT16 length = 0;
    CHAR   rspBuf[128] = {0};
    mqtt_context *mqttNewContext = NULL;

    switch (operaType)
    {
        case AT_TEST_REQ:            /* AT+QMTOPEN=? */
        {
#ifdef FEATURE_BC260Y_AT_ENABLE  
			//**************kt change for BC260Y 2022-10-31*****start*****/
			rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+QMTOPEN: (0-4),<host_name>,(1-65535)");//kt
			//**************kt change for BC260Y 2022-10-31*****end*****/
#else
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+QMTOPEN: (0),<host_name>,<port>");
#endif
            break;
        }
        case AT_READ_REQ:            /* AT+QMTOPEN? */
        {
//**************kt change for BC260Y 2022-11-9*****start*****/ 
#ifdef FEATURE_BC260Y_AT_ENABLE  			       
        	int id = 0;
			int maxid = 0;
			CHAR   maxIdRspBuf[32] = {0};
			for(id=MQTTOPEN_TCP_ID_MAX;id>=0;id--)
			{
				mqttNewContext = mqttFindContext(id);
	            if(mqttNewContext != NULL)
	            {
	                maxid = id;
					if(mqttNewContext->mqtt_uri != NULL)
					{
						sprintf((char*)maxIdRspBuf, "+QMTOPEN: %d,\"%s\",%d\r\n",maxid,mqttNewContext->mqtt_uri, mqttNewContext->port);
					}											
					break;
	            }
			}
			
			for(id=0;id<maxid;id++)
			{
				mqttNewContext = mqttFindContext(id);
	            if(mqttNewContext != NULL)
	            {
	                if(mqttNewContext->mqtt_uri != NULL)
	                {

	                    sprintf((char*)rspBuf, "+QMTOPEN: %d,\"%s\",%d",id,mqttNewContext->mqtt_uri, mqttNewContext->port);
	                    rc = atcReply(reqHandle, AT_RC_CONTINUE, ATC_SUCC_CODE, (CHAR *)rspBuf);
	                }
	            }
			}
			
			rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, maxIdRspBuf);
			break;
#else		
            mqttNewContext = mqttFindContext(0);
            if(mqttNewContext != NULL)
            {
                if(mqttNewContext->mqtt_uri != NULL)
                {
                    sprintf((char*)rspBuf, "+QMTOPEN:0,\"%s\",%d",mqttNewContext->mqtt_uri, mqttNewContext->port);
                    rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)rspBuf);
                }
                else
                {
                    rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
                }
            }
            else
            {
                rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
            }
            break;
#endif
//**************kt change for BC260Y 2022-11-9*****end*****/			
        }

        case AT_SET_REQ:              /* AT+QMTOPEN= */
        {
            if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &tcpId, MQTTOPEN_TCP_ID_MIN, MQTTOPEN_TCP_ID_MAX, MQTTOPEN_TCP_ID_DEF)) != AT_PARA_ERR)
            {
                if((ret = atGetStrValue(pAtCmdReq->pParamList, 1, mqttHost, MQTTOPEN_1_HOST_MAX_LEN, &length , (CHAR *)MQTTOPEN_1_HOST_STR_DEF)) != AT_PARA_ERR)
                {
                    if((ret = atGetNumValue(pAtCmdReq->pParamList, 2, &mqttPort, MQTTOPEN_2_PORT_MIN, MQTTOPEN_2_PORT_MAX, MQTTOPEN_2_PORT_DEF)) != AT_PARA_ERR)
                    {
                    	mqttNewContext = mqttFindContext(tcpId);
	            		if(mqttNewContext != NULL && (mqttNewContext->is_used == MQTT_CONTEXT_USED || mqttNewContext->is_used== MQTT_CONTEXT_OPENED))
	            		{
							rc = atcReply(reqHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_ALLOW, NULL);
							break;
						}
                        ret = mqtt_client_open(reqHandle, tcpId, (CHAR *)mqttHost, mqttPort);
                    }
                }
            }

            if(MQTT_OK == ret)
            {
                rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
            }
            else
            {
                rc = atcReply(reqHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_ALLOW, NULL);
            }
            break;
        }

        default:
        {
            rc = atcReply(reqHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_ALLOW, NULL);
            break;
        }
    }

    return rc;
}

/**
  \fn          CmsRetId mqttCLOSE(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   paramValuePtr
  \param[in]   paramNumbMax
  \param[in]   paramNumbReal
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId  mqttBc26CLOSE(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32 operaType = (UINT32)pAtCmdReq->operaType;
    INT32 tcpId;

    switch (operaType)
    {
        case AT_TEST_REQ:            /* AT+QMTCLOSE=? */
        {
#ifdef FEATURE_BC260Y_AT_ENABLE  
			//**************kt change for BC260Y 2022-11-9*****start*****/
			rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+QMTCLOSE: (0-4)");
			//**************kt change for BC260Y 2022-11-9*****end*****/
#else
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+ECMTCLOSE: (0)");
#endif
            break;
        }

        case AT_SET_REQ:              /* AT+QMTCLOSE= */
        {
            if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &tcpId, MQTTOPEN_TCP_ID_MIN, MQTTOPEN_TCP_ID_MAX, MQTTOPEN_TCP_ID_DEF)) != AT_PARA_ERR)
            {
                ret = mqtt_client_close(reqHandle, tcpId);
            }

            if(MQTT_OK == ret)
            {
                rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);				
            }
            else
            {
                rc = atcReply(reqHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_ALLOW, NULL);
            }
            break;
        }

        default:
        {
            rc = atcReply(reqHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_ALLOW, NULL);
            break;
        }
    }

    return rc;
}

/**
  \fn          CmsRetId mqttCONN(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   paramValuePtr
  \param[in]   paramNumbMax
  \param[in]   paramNumbReal
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId  mqttBc26CONN(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32 operaType = (UINT32)pAtCmdReq->operaType;
    UINT8 mqttClient[MQTTCONN_1_CLIENTID_MAX_LEN+1] = {0};
    UINT8 mqttUsername[MQTTCONN_2_USERNAME_MAX_LEN+1] = {0};
    UINT8 mqttPassword[MQTTCONN_3_PWD_MAX_LEN+1] = {0};
    INT32 tcpId;
    UINT16 length = 0;
    CHAR   rspBuf[32] = {0};
    mqtt_context *mqttNewContext = NULL;

    switch (operaType)
    {
        case AT_TEST_REQ:         /* AT+QMTCONN=? */
        {
        	//**************kt change for BC260Y 2022-11-9*****start*****/
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+QMTCONN: (0-4),\"<clientID>\"[,\"<username>\"[,,\"<password>\"]]");
			//**************kt change for BC260Y 2022-11-9*****end*****/
            break;
        }

        case AT_READ_REQ:         /* AT+QMTCONN? */
        {
		//**************kt change for BC260Y 2022-11-9*****start*****/ 
		#ifdef FEATURE_BC260Y_AT_ENABLE 
			int id = 0;
			int maxid = 0;
			CHAR   maxIdRspBuf[32] = {0};
			for(id=MQTTOPEN_TCP_ID_MAX;id>=0;id--)
			{
				mqttNewContext = mqttFindContext(id);
	            if(mqttNewContext != NULL)
	            {
	                maxid = id;
					if((mqttNewContext->is_connected == MQTT_CONN_DISCONNECTED)||(mqttNewContext->is_connected == MQTT_CONN_CLOSED))
	                {
	                    sprintf((char*)maxIdRspBuf, "+QMTCONN: %d,4\r\n",id);
	                }
	                else if(mqttNewContext->is_connected == MQTT_CONN_CONNECTED)
	                {
	                    if(mqttNewContext->processing == MQTT_MSG_CONNECTING)
	                	{
							sprintf((char*)maxIdRspBuf, "+QMTCONN: %d,2",id);
						}
						else
						{	
	                    	sprintf((char*)maxIdRspBuf, "+QMTCONN: %d,3",id);
						}
	                }
	                else if(mqttNewContext->is_connected == MQTT_CONN_IS_CONNECTING)
	                {
	                    sprintf((char*)maxIdRspBuf, "+QMTCONN: %d,2\r\n",id);
	                }
	                else
	                {
	                    sprintf((char*)maxIdRspBuf, "+QMTCONN: %d,1\r\n",id);
	                }
					break;
	            }
			}
			for(id=0;id<maxid;id++)
			{
				mqttNewContext = mqttFindContext(id);
	            if(mqttNewContext != NULL)
	            {
	                if((mqttNewContext->is_connected == MQTT_CONN_DISCONNECTED)||(mqttNewContext->is_connected == MQTT_CONN_CLOSED))
	                {
	                    sprintf((char*)rspBuf, "+QMTCONN: %d,4",id);
	                }
	                else if(mqttNewContext->is_connected == MQTT_CONN_CONNECTED)
	                {
	                	if(mqttNewContext->processing == MQTT_MSG_CONNECTING)
	                	{
							sprintf((char*)rspBuf, "+QMTCONN: %d,2",id);
						}
						else
						{	
	                    	sprintf((char*)rspBuf, "+QMTCONN: %d,3",id);
						}
	                }
	                else if(mqttNewContext->is_connected == MQTT_CONN_IS_CONNECTING)
	                {
	                    sprintf((char*)rspBuf, "+QMTCONN: %d,2",id);
	                }
	                else
	                {
	                    sprintf((char*)rspBuf, "+QMTCONN: %d,1",id);
	                }
	                	rc = atcReply(reqHandle, AT_RC_CONTINUE, ATC_SUCC_CODE, (CHAR *)rspBuf);
		       }
			}
			rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, maxIdRspBuf);	

		#else
            mqttNewContext = mqttFindContext(0);
            if(mqttNewContext != NULL)
            {
                if((mqttNewContext->is_connected == MQTT_CONN_DISCONNECTED)||(mqttNewContext->is_connected == MQTT_CONN_CLOSED))
                {
                    sprintf((char*)rspBuf, "+QMTCONN:0,4");
                }
                else if(mqttNewContext->is_connected == MQTT_CONN_CONNECTED)
                {
                    sprintf((char*)rspBuf, "+QMTCONN:0,3");
                }
                else if(mqttNewContext->is_connected == MQTT_CONN_IS_CONNECTING)
                {
                    sprintf((char*)rspBuf, "+QMTCONN:0,2");
                }
                else
                {
                    sprintf((char*)rspBuf, "+QMTCONN:0,1");
                }
                rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)rspBuf);
            }
            else
            {
                rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
            }
		#endif
		// ********  MeiG KT add for BC260Y 2022.11.9  end ******	
            break;
        }

        case AT_SET_REQ:         /* AT+QMTCONN= */
        {
            if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &tcpId, MQTTCONN_TCP_ID_MIN, MQTTCONN_TCP_ID_MAX, MQTTCONN_TCP_ID_DEF)) != AT_PARA_ERR)
            {
                if((ret = atGetStrValue(pAtCmdReq->pParamList, 1, mqttClient, MQTTCONN_1_CLIENTID_MAX_LEN, &length , (CHAR *)MQTTCONN_1_CLIENTID_STR_DEF)) != AT_PARA_ERR)
                {
                    if((ret = atGetStrValue(pAtCmdReq->pParamList, 2, mqttUsername, MQTTCONN_2_USERNAME_MAX_LEN, &length , (CHAR *)MQTTCONN_2_USERNAME_STR_DEF)) != AT_PARA_ERR)
                    {
                        if((ret = atGetStrValue(pAtCmdReq->pParamList, 3, mqttPassword, MQTTCONN_3_PWD_MAX_LEN, &length , (CHAR *)MQTTCONN_3_PWD_STR_DEF)) != AT_PARA_ERR)
                        {
                        	mqttNewContext = mqttFindContext(tcpId);
		            		if(mqttNewContext == NULL || mqttNewContext->is_used != MQTT_CONTEXT_USED)
		            		{
								rc = atcReply(reqHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_ALLOW, NULL);
								break;
							}
                            ret = mqtt_client_connect(reqHandle, tcpId, (mqttClient[0]!=0?(CHAR *)mqttClient:NULL), (mqttUsername[0]!=0?(CHAR *)mqttUsername:NULL), (mqttPassword[0]!=0?(CHAR *)mqttPassword:NULL));
                        }
                    }
                }
            }

            if(MQTT_OK == ret)
            {
                rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
            }
            else
            {
                rc = atcReply(reqHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_ALLOW, NULL);
            }
            break;
        }

        default:
        {
            rc = atcReply(reqHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_ALLOW, NULL);
            break;
        }
    }

    return rc;
}

/**
  \fn          CmsRetId mqttDISC(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   paramValuePtr
  \param[in]   paramNumbMax
  \param[in]   paramNumbReal
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId  mqttBc26DISC(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32 operaType = (UINT32)pAtCmdReq->operaType;
    INT32 tcpId;

    switch (operaType)
    {
        case AT_TEST_REQ:         /* AT+QMTDISC=? */
        {
        
#ifdef FEATURE_BC260Y_AT_ENABLE 
			//**************kt change for BC260Y 2022-11-9*****start*****/
			rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+QMTDISC: (0-4)");
			//**************kt change for BC260Y 2022-11-9*****end*****/
#else
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+QMTDISC: (0)");
#endif
            break;
        }

        case AT_SET_REQ:         /* AT+QMTDISC= */
        {
            if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &tcpId, MQTTDISC_TCP_ID_MIN, MQTTDISC_TCP_ID_MAX, MQTTDISC_TCP_ID_DEF)) != AT_PARA_ERR)
            {
                ret = mqtt_client_disconnect(reqHandle, tcpId);
            }

            if(MQTT_OK == ret)
            {
                rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
            }
            else
            {
                rc = atcReply(reqHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_ALLOW, NULL);
            }
            break;
        }

        default:
        {
            rc = atcReply(reqHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_ALLOW, NULL);
            break;
        }
    }

    return rc;
}

/**
  \fn          CmsRetId mqttSUB(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   paramValuePtr
  \param[in]   paramNumbMax
  \param[in]   paramNumbReal
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId  mqttBc26SUB(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32 operaType = (UINT32)pAtCmdReq->operaType;
    UINT8 mqttTopic0[MQTTSUB_2_TOPIC_MAX_LEN+1] = {0};
    INT32 tcpId;
    INT32 msgId;
    INT32 qos;
    UINT16 length = 0;

    switch (operaType)
    {
        case AT_TEST_REQ:         /* AT+QMTSUB=? */
        {
#ifdef FEATURE_BC260Y_AT_ENABLE
			//**************kt change for BC260Y 2022-11-9*****start*****/
			rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+QMTSUB: (0-4),<1-65535>,<topic>,(0-2),<topic>,(0-2),...");
			//**************kt change for BC260Y 2022-11-9*****end*****/

#else
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+QMTSUB: (0),<msgID>,\"<topic>\",<qos>");
#endif
            break;
        }

        case AT_SET_REQ:         /* AT+QMTSUB= */
        {
            if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &tcpId, MQTTSUB_TCP_ID_MIN, MQTTSUB_TCP_ID_MAX, MQTTSUB_TCP_ID_DEF)) != AT_PARA_ERR)
            {
                if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &msgId, MQTTSUB_1_MSGID_MIN, MQTTSUB_1_MSGID_MAX, MQTTSUB_1_MSGID_DEF)) != AT_PARA_ERR)
                {
                    if((ret = atGetStrValue(pAtCmdReq->pParamList, 2, mqttTopic0, MQTTSUB_2_TOPIC_MAX_LEN, &length , (CHAR *)MQTTSUB_2_TOPIC_STR_DEF)) != AT_PARA_ERR)
                    {
                        if((ret = atGetNumValue(pAtCmdReq->pParamList, 3, &qos, MQTTSUB_3_QOS_MIN, MQTTSUB_3_QOS_MAX, MQTTSUB_3_QOS_DEF)) != AT_PARA_ERR)
                        {
                            ret = mqtt_client_sub(reqHandle, tcpId, msgId, (CHAR *)mqttTopic0, qos);
                        }
                    }
                }
            }

            if(MQTT_OK == ret)
            {
                rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
            }
            else
            {
                rc = atcReply(reqHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_ALLOW, NULL);
            }
            break;
        }

        default:
        {
            rc = atcReply(reqHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_ALLOW, NULL);
            break;
        }
    }

    return rc;
}

/**
  \fn          CmsRetId mqttUNS(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   paramValuePtr
  \param[in]   paramNumbMax
  \param[in]   paramNumbReal
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId  mqttBc26UNS(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32 operaType = (UINT32)pAtCmdReq->operaType;
    UINT8 mqttTopic0[MQTTUNSUB_2_TOPIC_MAX_LEN+1] = {0};
    INT32 tcpId;
    INT32 msgId;
    UINT16 length = 0;

    switch (operaType)
    {
        case AT_TEST_REQ:         /* AT+QMTUNS=? */
        {
#ifdef FEATURE_BC260Y_AT_ENABLE  
			//**************kt change for BC260Y 2022-11-9*****start*****/
			rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+QMTUNS: (0-4),(1-65535),<topic>,<topic>,...");
			//**************kt change for BC260Y 2022-11-9*****end*****/

#else
			rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+QMTUNS: (0),<msgID>,\"<topic>\"");
#endif
			break;
        }

        case AT_SET_REQ:         /* AT+QMTUNS= */
        {
            if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &tcpId, MQTTUNSUB_TCP_ID_MIN, MQTTUNSUB_TCP_ID_MAX, MQTTUNSUB_TCP_ID_DEF)) != AT_PARA_ERR)
            {
                if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &msgId, MQTTUNSUB_1_MSGID_MIN, MQTTUNSUB_1_MSGID_MAX, MQTTUNSUB_1_MSGID_DEF)) != AT_PARA_ERR)
                {
                    if((ret = atGetStrValue(pAtCmdReq->pParamList, 2, mqttTopic0, MQTTUNSUB_2_TOPIC_MAX_LEN, &length , (CHAR *)MQTTUNSUB_2_TOPIC_STR_DEF)) != AT_PARA_ERR)
                    {
                        ret = mqtt_client_unsub(reqHandle, tcpId, msgId, (CHAR *)mqttTopic0);
                    }
                }
            }

            if(MQTT_OK == ret)
            {
                rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
            }
            else
            {
                rc = atcReply(reqHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_ALLOW, NULL);
            }
            break;
        }

        default:
        {
            rc = atcReply(reqHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_ALLOW, NULL);
            break;
        }
    }

    return rc;
}

/**
  \fn          CmsRetId mqttPUB(const AtCmdInputContext *pAtCmdReq)
  \brief       at cmd req function
  \param[in]   operaType
  \param[in]   paramValuePtr
  \param[in]   paramNumbMax
  \param[in]   paramNumbReal
  \param[in]   *handIdPtr
  \returns     CmsRetId
*/
CmsRetId  mqttBc26PUB(const AtCmdInputContext *pAtCmdReq)
{
    CmsRetId rc = CMS_FAIL;
    INT32 ret = AT_PARA_ERR;
    UINT32 reqHandle = AT_SET_SRC_HANDLER(pAtCmdReq->tid, CMS_BC26_SUB_AT_1_ID, pAtCmdReq->chanId);
    UINT32 operaType = (UINT32)pAtCmdReq->operaType;
    UINT8 mqttTopic[MQTTPUB_4_TOPIC_MAX_LEN+1] = {0};
    INT32 tcpId;
    INT32 msgId;
    INT32 qos;
    INT32 retainOrRai;
    INT32 defaultFlag = 0;
    UINT8 *mqttMsg = NULL;	
    UINT8 *mqttMsg1 = NULL;
    UINT8 topicLen = 0;
    UINT16 length = 0;
    INT32 cloud;
    INT32 msgType;
    INT32 rai;
	INT32 dataLen;
	
    UINT16 length1 = 0;
    switch (operaType)
    {
        case AT_TEST_REQ:         /* AT+QMTPUB=? */
        {
#ifdef FEATURE_BC260Y_AT_ENABLE  
			// ******************************  MeiG KT add for BC260Y 2022.10.08  start ******************************
			rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+QMTPUB: (0-4),<0-65535>,<0-2>,<0-1>,<topic>,(0-1460),<msg>");   
			// ******************************  MeiG KT add for BC260Y 2022.10.08  start ******************************
#else
            rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, (CHAR *)"+QMTPUB: (0),<msgID>,<qos>,<retain>,\"<topic>\"[,\"<payload>\"]");
#endif
            break;
        }

        case AT_SET_REQ:            /* AT+QMTPUB= */
        {            
            if((ret = atGetNumValue(pAtCmdReq->pParamList, 0, &tcpId, MQTTPUB_TCP_ID_MIN, MQTTPUB_TCP_ID_MAX, MQTTPUB_TCP_ID_DEF)) != AT_PARA_ERR)
            {
                if((ret = atGetNumValue(pAtCmdReq->pParamList, 1, &msgId, MQTTPUB_1_MSGID_MIN, MQTTPUB_1_MSGID_MAX, MQTTPUB_1_MSGID_DEF)) != AT_PARA_ERR)
                {
                    if((ret = atGetNumValue(pAtCmdReq->pParamList, 2, &qos, MQTTPUB_2_QOS_MIN, MQTTPUB_2_QOS_MAX, MQTTPUB_2_QOS_DEF)) != AT_PARA_ERR)
                    {
                        if((ret = atGetNumValue(pAtCmdReq->pParamList, 3, &retainOrRai, MQTTPUB_3_RETRAINED_MIN, MQTTPUB_3_RETRAINED_MAX, MQTTPUB_3_RETRAINED_DEF)) != AT_PARA_ERR)
                        {
                            if(((retainOrRai%10) > 1)||((retainOrRai/10) > 3))
                            {
                                rc = atcReply(reqHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_ALLOW, NULL);
                                break;
                            }
#ifdef FEATURE_BC260Y_AT_ENABLE  

							if((ret = atGetStrValue(pAtCmdReq->pParamList, 4, mqttTopic, MQTTPUB_4_TOPIC_MAX_LEN, &length , (CHAR *)MQTTPUB_4_TOPIC_STR_DEF)) != AT_PARA_ERR)

#else
                            if((ret = atGetStrValue(pAtCmdReq->pParamList, 4, mqttTopic, MQTTPUB_4_TOPIC_MAX_LEN, &length , (CHAR *)MQTTPUB_4_TOPIC_STR_DEF)) != AT_PARA_ERR)
#endif
                            {

#ifdef FEATURE_BC260Y_AT_ENABLE
								// ******************************  MeiG KT add for BC260Y 2022.10.08  start ******************************
								//if((ret = atGetNumValue(pAtCmdReq->pParamList, 5, &dataLen, 0, 1024, 0)) == AT_PARA_ERR)   //wsl  1460-->1024
								if((ret = atGetNumValue(pAtCmdReq->pParamList, 5, &dataLen, 0, 1460, 0)) == AT_PARA_ERR)   
								// ******************************  MeiG KT add for BC260Y 2022.10.08  start ******************************
								{
									
									rc = atcReply(reqHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_ALLOW, NULL);
									break;
								}
								defaultFlag = atCheckParaDefaultFlag(pAtCmdReq, 6);
#else
								defaultFlag = atCheckParaDefaultFlag(pAtCmdReq, 5);
#endif
	
			
                                if(defaultFlag == AT_PARA_DEFAULT) /*default is NULL*/
                                {
                               		if(mqttInputDataPtr != NULL)
	            					{
	                					free(mqttInputDataPtr);
	                					mqttInputDataPtr = NULL;										
										mqttDataTotalLength = 0;
										
	            					}
                                    //atcmd_ctrl[0].bDataEntryModeOn = AT_DATA_MODE_MQTT;
                                    mqttPubTempData.reqHandle = reqHandle;
                                    mqttPubTempData.tcpId = tcpId;
                                    mqttPubTempData.msgId = msgId;
                                    mqttPubTempData.qos = qos;
                                    mqttPubTempData.retained = (retainOrRai%10);
                                    mqttPubTempData.rai = (retainOrRai/10);
                                    mqttPubTempData.dataLen = dataLen;
                                    topicLen = strlen((CHAR *)mqttTopic);
                                    mqttPubTempData.mqttTopic = malloc(topicLen+1);
                                    memset(mqttPubTempData.mqttTopic, 0, (topicLen+1));
                                    memcpy(mqttPubTempData.mqttTopic, mqttTopic, topicLen);
                                    atcChangeChannelState(pAtCmdReq->chanId, ATC_MQTT_PUB_DATA_STATE);
                                    
                                    ret = MQTT_CONTINUE;//mqtt_client_pub(reqHandle, tcpId, msgId, qos, retain, MQTT_PUB_CTRLZ, mqttTopic, PNULL);
                                    atcReply(reqHandle, AT_RC_RAW_INFO_CONTINUE, ATC_SUCC_CODE, "\r\n> ");
                                }
                                else
                                {
#ifdef FEATURE_BC260Y_AT_ENABLE
									atGetStrLength(pAtCmdReq->pParamList, 6, &length);

									
									mqtt_context *mqttNewContext = NULL;
									//**************kt change for BC260Y 2022-11-9*****start*****/ 
									mqttNewContext = mqttFindContext(tcpId);
									//**************kt change for BC260Y 2022-11-9*****end*****/ 
									if(mqttNewContext != NULL)
									{
										if(mqttNewContext->send_data_format == 0)
										{																					
											if(dataLen > length)										
											{
		                                        rc = atcReply(reqHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
		                                        break;										
											}
										}
									}
									//user_printf("dataLen:%d  inputLen:%d\n",dataLen,length);

									mqttMsg1 = malloc(length+4);
									memset(mqttMsg1, 0, (length+4)); 
									mqttMsg = malloc(length+4);
									memset(mqttMsg, 0, (length+4)); 									
									if((ret = atGetLastMixStrValue(pAtCmdReq->pParamList, 6, mqttMsg1, MQTTPUB_5_MSG_MAX_LEN, &length , (CHAR *)MQTTPUB_5_MSG_STR_DEF)) != AT_PARA_ERR)

#else
						//			atGetStrLength(pAtCmdReq->pParamList, 5, &length);
						//			mqttMsg = malloc(length+4);
						//			memset(mqttMsg, 0, (length+4)); 								   
						//			if((ret = atGetLastMixStrValue(pAtCmdReq->pParamList, 5, mqttMsg, MQTTPUB_5_MSG_MAX_LEN, &length , (CHAR *)MQTTPUB_5_MSG_STR_DEF)) != AT_PARA_ERR)
#endif
                                    {

#ifdef FEATURE_BC260Y_AT_ENABLE
									UINT8 * outStr = NULL;
									if(mqttNewContext->send_data_format == 1)
									{													
										if((mqttMsg1[0] == '"')&&(mqttMsg1[length-1] == '"'))
										{											
											if(dataLen != ((length-2)/2))
											{
												//user_printf("111111111111\n");
												rc = atcReply(reqHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
												break;	
											}
											// ******************************  MeiG KT add for BC260Y 2022.10.08  start ******************************
											//if(dataLen > 514)
											if(dataLen > 732)
											// ******************************  MeiG KT add for BC260Y 2022.10.08  end ******************************
											{
												rc = atcReply(reqHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
												break;	
											}	
										}
										else
										{
											if(dataLen != length/2)
											{
												rc = atcReply(reqHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
												break;	
											}
											// ******************************  MeiG KT add for BC260Y 2022.10.08  start ******************************
											//if(dataLen > 512)
											if(dataLen > 730)
											// ******************************  MeiG KT add for BC260Y 2022.10.08  end ******************************	
											{
												rc = atcReply(reqHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
												break;	
											}	
										}

									
										outStr = malloc(dataLen+4);
										memset(outStr,0,sizeof(outStr));
										if((mqttMsg1[0] == '"')&&(mqttMsg1[length-1] == '"'))
										{
											if(cmsHexStrToHex(outStr,dataLen,mqttMsg1+1,dataLen*2) != dataLen)
											{												
									            free(mqttMsg);
	                                            free(mqttMsg1);		
												free(outStr);											
												rc = atcReply(reqHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
												break;		
											}	
										}
										else 
										{
											if(cmsHexStrToHex(outStr,dataLen,mqttMsg1,dataLen*2) != dataLen)
											{
									            free(mqttMsg);
	                                            free(mqttMsg1);		
												free(outStr);											
												rc = atcReply(reqHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
												break;		
											}	
										}
										memcpy(mqttMsg,outStr,dataLen);

									//	user_printf("outStr[dataLen-1]=%02x,outStr[dataLen-2]=%02x,outStr=%s\n",outStr[dataLen-1],outStr[dataLen-2],outStr);
										
										free(outStr);
									}
									else
									{
										if(mqttMsg1[0] == '"')
										{
											if((dataLen > length-2) && (mqttMsg1[length-1] == '"'))										
											{
												free(mqttMsg);
                                                free(mqttMsg1);
		                                        rc = atcReply(reqHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
		                                        break;										
											}										
											memcpy(mqttMsg,mqttMsg1+1,dataLen);
										}
										else if(mqttMsg1[length-1] == '"')
										{
											if(dataLen > length-1)									
											{
												free(mqttMsg);
                                                free(mqttMsg1);
		                                        rc = atcReply(reqHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
		                                        break;										
											}										
											memcpy(mqttMsg,mqttMsg1,dataLen-1);
										}
										else
										{
											memcpy(mqttMsg,mqttMsg1,dataLen);
										}
										
									}
#endif
                                        rai = (retainOrRai/10);										
                                    
                                        if((length > (MQTTPUB_5_MSG_MAX_LEN-1)) && (mqttNewContext->send_data_format == 0))
                                        {
                                            if((mqttMsg[0] != '"')&&(mqttMsg[length-1] != '"'))
                                            {
                                                free(mqttMsg);
                                                free(mqttMsg1);
                                                rc = atcReply(reqHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_ALLOW, NULL);
                                                break;
                                            }
                                        }										
										if((mqttMsg1[0] == '"')&&(mqttMsg1[length-1] == '"')&&(mqttNewContext->send_data_format == 1))
										{
											// ******************************  MeiG KT add for BC260Y 2022.10.08  start ******************************
											ret = mqtt_client_pub(reqHandle, tcpId, msgId, qos, (retainOrRai%10), MQTT_PUB_AT, (CHAR *)mqttTopic, dataLen, (CHAR *)mqttMsg, cloud, msgType, rai);
											//ret = mqtt_client_pub(reqHandle, tcpId, msgId, qos, (retainOrRai%10), MQTT_PUB_AT, (CHAR *)mqttTopic, length-2, (CHAR *)mqttMsg, cloud, msgType, rai);
											// ******************************  MeiG KT add for BC260Y 2022.10.08  end ******************************

										}
										else
										{
											//*****************kongtao change for hex data 2022-9-27**********start********/ 
											ret = mqtt_client_pub(reqHandle, tcpId, msgId, qos, (retainOrRai%10), MQTT_PUB_AT, (CHAR *)mqttTopic, dataLen, (CHAR *)mqttMsg, cloud, msgType, rai);
                                        	//ret = mqtt_client_pub(reqHandle, tcpId, msgId, qos, (retainOrRai%10), MQTT_PUB_AT, (CHAR *)mqttTopic, length, (CHAR *)mqttMsg, cloud, msgType, rai);
                                        	//*****************kongtao change for hex data 2022-9-27**********end********/ 
										}
                                    }
                                    free(mqttMsg);
									free(mqttMsg1);
                                }
                            }
                        }
                    }
                }
            }

            if(MQTT_OK == ret)
            {
                rc = atcReply(reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
            }
            else if(MQTT_CONTINUE == ret)
            {
                rc = CMS_RET_SUCC;
            }
            else
            {
                rc = atcReply(reqHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_ALLOW, NULL);
            }
            break;
        }

        default:
        {
            rc = atcReply(reqHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_ALLOW, NULL);
            break;
        }
    }

    return rc;
}

CmsRetId  mqttBc26PUBInputData(UINT8 chanId, UINT8 *pData, INT16 dataLength)
{
    CmsRetId rc = CMS_RET_SUCC;
    INT32 ret = AT_PARA_ERR;
    INT32 inputDataLength = 0;
    CHAR *mqttInputDataHexPtr = NULL;

    if(mqttInputDataPtr == NULL)
    {
        mqttInputDataPtr = malloc(MQTTPUB_5_MSG_MAX_LEN+1);
        memset(mqttInputDataPtr, 0, (MQTTPUB_5_MSG_MAX_LEN+1));
    }
	
	if((pData[dataLength-1] == '\r' || pData[dataLength-1] == '\n')&&(pData[dataLength-2] == '\r' || pData[dataLength-2] == '\n'))
	{
		dataLength = dataLength -2;
	}
		
    inputDataLength = dataLength;   /**/
    if((mqttDataTotalLength+inputDataLength) > MQTTPUB_5_MSG_MAX_LEN)
    {
        rc = CMS_FAIL;
    }
    else
    {
		mqtt_context *mqttNewContext = NULL;
		//**************kt change for BC260Y 2022-11-9*****start*****/ 
		mqttNewContext = mqttFindContext(mqttPubTempData.tcpId);
		//**************kt change for BC260Y 2022-11-9*****end*****/
    	if(mqttPubTempData.dataLen > 0)
    	{
			if(mqttNewContext != NULL)
			{
				if(mqttNewContext->send_data_format == 1)
				{					
					memcpy(&mqttInputDataPtr[mqttDataTotalLength], pData, inputDataLength);
					mqttDataTotalLength+=inputDataLength;				
					if(mqttDataTotalLength >= mqttPubTempData.dataLen *2)
					{
						CHAR *buf  = malloc(mqttPubTempData.dataLen +1);
						memset(buf,0,sizeof(buf));
						if(cmsHexStrToHex(buf,mqttPubTempData.dataLen,&mqttInputDataPtr[0],mqttPubTempData.dataLen*2) != mqttPubTempData.dataLen)
						{
							 return CME_SOCK_MGR_ERROR_PARAM_ERROR;
						}

				        ret = mqtt_client_pub(mqttPubTempData.reqHandle, mqttPubTempData.tcpId, mqttPubTempData.msgId, mqttPubTempData.qos, mqttPubTempData.retained, MQTT_PUB_CTRLZ, mqttPubTempData.mqttTopic, mqttPubTempData.dataLen, (CHAR *)buf, MQTTPUB_6_CLOUD_DEF, MQTTPUB_7_RETRAINED_DEF, 0);
			            if(MQTT_OK == ret)
			            {
			                rc = atcReply(mqttPubTempData.reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
			            }
			            else
			            {
			                rc = atcReply(mqttPubTempData.reqHandle, AT_RC_ERROR, CME_OPERATION_NOT_ALLOW, NULL);
			            }
			            atcChangeChannelState(chanId, ATC_ONLINE_CMD_STATE);
			            free(mqttPubTempData.mqttTopic);
			            mqttPubTempData.mqttTopic = NULL;
			            mqttDataTotalLength = 0;
			            if(mqttInputDataPtr != NULL)
			            {
			                free(mqttInputDataPtr);
			                mqttInputDataPtr = NULL;
			            }
						if(buf != NULL)
						{
							free(buf);
							buf = NULL;
						}
			            if(mqttInputDataHexPtr != NULL)
			            {
			                free(mqttInputDataHexPtr);
			                mqttInputDataHexPtr = NULL;
			            }	
					}
					else
					{
						//******kt change bug for bc260y 2022-10-26********start****/							
						#ifndef FEATURE_BC260Y_AT_ENABLE
						rc = atcReply(mqttPubTempData.reqHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
						#endif
						//******kt change bug for bc260y 2022-10-26********end****/
					}
				}
				else
				{
					memcpy(&mqttInputDataPtr[mqttDataTotalLength], pData, inputDataLength);
					mqttDataTotalLength+=inputDataLength;
			        if(mqttDataTotalLength >= mqttPubTempData.dataLen) 
			        {
			         	ret = mqtt_client_pub(mqttPubTempData.reqHandle, mqttPubTempData.tcpId, mqttPubTempData.msgId, mqttPubTempData.qos, mqttPubTempData.retained, MQTT_PUB_CTRLZ, mqttPubTempData.mqttTopic, mqttPubTempData.dataLen, (CHAR *)mqttInputDataPtr, MQTTPUB_6_CLOUD_DEF, MQTTPUB_7_RETRAINED_DEF, 0);
						rc = atcReply(mqttPubTempData.reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
						atcChangeChannelState(chanId, ATC_ONLINE_CMD_STATE);
			            free(mqttPubTempData.mqttTopic);
			            mqttPubTempData.mqttTopic = NULL;
			            mqttDataTotalLength = 0;
			            if(mqttInputDataPtr != NULL)
			            {
			                free(mqttInputDataPtr);
			                mqttInputDataPtr = NULL;
			            }
			            if(mqttInputDataHexPtr != NULL)
			            {
			                free(mqttInputDataHexPtr);
			                mqttInputDataHexPtr = NULL;
			            }
			        }
					else
					{
						//******kt change bug for bc260y 2022-10-26********start****/							
						#ifndef FEATURE_BC260Y_AT_ENABLE
						rc = atcReply(mqttPubTempData.reqHandle, AT_RC_CME_ERROR, CME_INCORRECT_PARAM, NULL);
						#endif
						//******kt change bug for bc260y 2022-10-26********end****/
					}
					
				}
			}
    	}
		else
		{
	        memcpy(&mqttInputDataPtr[mqttDataTotalLength], pData, inputDataLength);
	        if(mqttInputDataPtr[mqttDataTotalLength+inputDataLength-1] == AT_ASCI_CTRL_Z) //0x1A
	        {
	        	if(mqttNewContext != NULL)
				{
					
					if(mqttNewContext->send_data_format == 1)
					{					
						if((mqttDataTotalLength == 0)||(!atParserCheckHexstr(mqttInputDataPtr)))
						{
							rc = MQTT_ERR;
						}
						else
						{
							CHAR *buf  = malloc(mqttDataTotalLength);
							memset(buf,0,sizeof(buf));
							if(cmsHexStrToHex(buf,mqttDataTotalLength/2,mqttInputDataPtr,mqttDataTotalLength) != mqttDataTotalLength/2)
							{
								 return CME_SOCK_MGR_ERROR_PARAM_ERROR;
							}
							ret = mqtt_client_pub(mqttPubTempData.reqHandle, mqttPubTempData.tcpId, mqttPubTempData.msgId, mqttPubTempData.qos, mqttPubTempData.retained, MQTT_PUB_CTRLZ, mqttPubTempData.mqttTopic, (mqttDataTotalLength/2), (CHAR *)buf, MQTTPUB_6_CLOUD_DEF, MQTTPUB_7_RETRAINED_DEF, 0);							
						}
					}
					else
					{
						mqttInputDataPtr[mqttDataTotalLength+inputDataLength-1] = 0;
						ret = mqtt_client_pub(mqttPubTempData.reqHandle, mqttPubTempData.tcpId, mqttPubTempData.msgId, mqttPubTempData.qos, mqttPubTempData.retained, MQTT_PUB_CTRLZ, mqttPubTempData.mqttTopic, (mqttDataTotalLength+inputDataLength-1), (CHAR *)mqttInputDataPtr, MQTTPUB_6_CLOUD_DEF, MQTTPUB_7_RETRAINED_DEF, 0);
					}

	        	}	

            if(MQTT_OK == ret)
            {
                rc = atcReply(mqttPubTempData.reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
            }
            else
            {
                rc = atcReply(mqttPubTempData.reqHandle, AT_RC_CME_ERROR, CME_OPERATION_NOT_ALLOW, NULL);
            }
            atcChangeChannelState(chanId, ATC_ONLINE_CMD_STATE);
            free(mqttPubTempData.mqttTopic);
            mqttPubTempData.mqttTopic = NULL;
            mqttDataTotalLength = 0;
            if(mqttInputDataPtr != NULL)
            {
                free(mqttInputDataPtr);
                mqttInputDataPtr = NULL;
            }
            if(mqttInputDataHexPtr != NULL)
            {
                free(mqttInputDataHexPtr);
                mqttInputDataHexPtr = NULL;
            }
        }
        else if(mqttInputDataPtr[mqttDataTotalLength+inputDataLength-1] == AT_ASCI_ESC) //0x1B
        {
            atcChangeChannelState(chanId, ATC_ONLINE_CMD_STATE);
            mqttPUBCancel();
            mqttDataTotalLength = 0;
            rc = atcReply(mqttPubTempData.reqHandle, AT_RC_OK, ATC_SUCC_CODE, NULL);
        }
        else
        {
            mqttDataTotalLength = mqttDataTotalLength+dataLength;
            rc = CMS_RET_SUCC;
        }
    }

    }

    return rc;
}

CmsRetId  mqttBc26PUBCancel(void)
{
    CmsRetId rc = CMS_RET_SUCC;

    if(mqttInputDataPtr != NULL)
    {
        free(mqttInputDataPtr);
        mqttInputDataPtr = NULL;
    }
    if(mqttInputDataPtr != NULL)
    {
        free(mqttPubTempData.mqttTopic);
        mqttPubTempData.mqttTopic = NULL;
    }
    
    return rc;
}


