/*******************************************************************************
 *
 * Copyright (c) 2013, 2014 Intel Corporation and others.
 * All rights reserved. This program and the accompanying materials
 * are made available under the terms of the Eclipse Public License v2.0
 * and Eclipse Distribution License v1.0 which accompany this distribution.
 *
 * The Eclipse Public License is available at
 *    http://www.eclipse.org/legal/epl-v20.html
 * The Eclipse Distribution License is available at
 *    http://www.eclipse.org/org/documents/edl-v10.php.
 *
 * Contributors:
 *    David Navarro, Intel Corporation - initial API and implementation
 *    domedambrosio - Please refer to git log
 *    Fabien Fleutot - Please refer to git log
 *    Simon Bernard - Please refer to git log
 *    Toby Jaffey - Please refer to git log
 *    Manuel Sangoi - Please refer to git log
 *    Julien Vermillard - Please refer to git log
 *    Bosch Software Innovations GmbH - Please refer to git log
 *    Pascal Rieux - Please refer to git log
 *    Scott Bertin - Please refer to git log
 *
 *******************************************************************************/

/*
 Copyright (c) 2013, 2014 Intel Corporation

 Redistribution and use in source and binary forms, with or without modification,
 are permitted provided that the following conditions are met:

     * Redistributions of source code must retain the above copyright notice,
       this list of conditions and the following disclaimer.
     * Redistributions in binary form must reproduce the above copyright notice,
       this list of conditions and the following disclaimer in the documentation
       and/or other materials provided with the distribution.
     * Neither the name of Intel Corporation nor the names of its contributors
       may be used to endorse or promote products derived from this software
       without specific prior written permission.

 THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
 ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
 IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT,
 INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING,
 BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
 LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF
 THE POSSIBILITY OF SUCH DAMAGE.

 David Navarro <david.navarro@intel.com>

*/

#include "internals.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "debug_log.h"

#include "at_lwm2m_task.h" //kt add


#define MAX_LOCATION_LENGTH 10      // strlen("/rd/65534") + 1

#ifdef LWM2M_CLIENT_MODE

static int prv_getRegistrationQueryLength(lwm2m_context_t * contextP,
                                          lwm2m_server_t * server)
{
    int index;
    int res;
    char buffer[21];

    index = strlen(QUERY_STARTER QUERY_VERSION_FULL QUERY_DELIMITER QUERY_NAME);
    index += strlen(contextP->endpointName);

    if (NULL != contextP->msisdn)
    {
        index += strlen(QUERY_DELIMITER QUERY_SMS);
        index += strlen(contextP->msisdn);
    }

    switch (server->binding)
    {
    case BINDING_U:
        index += strlen("&b=U");
        break;
    case BINDING_UQ:
        index += strlen("&b=UQ");
        break;
    case BINDING_S:
        index += strlen("&b=S");
        break;
    case BINDING_SQ:
        index += strlen("&b=SQ");
        break;
    case BINDING_US:
        index += strlen("&b=US");
        break;
    case BINDING_UQS:
        index += strlen("&b=UQS");
        break;
    default:
        return 0;
    }

    if (0 != server->lifetime)
    {
        index += strlen(QUERY_DELIMITER QUERY_LIFETIME);
        res = utils_intToText(server->lifetime, (uint8_t*)buffer, sizeof(buffer));
        if (res == 0) return 0;
        index += res;
    }

    return index + 1;
}

static int prv_getRegistrationQuery(lwm2m_context_t * contextP,
                                    lwm2m_server_t * server,
                                    char * buffer,
                                    size_t length)
{
    int index;
    int res;

    index = utils_stringCopy(buffer, length, QUERY_STARTER QUERY_VERSION_FULL QUERY_DELIMITER QUERY_NAME);
    if (index < 0) return 0;
    res = utils_stringCopy(buffer + index, length - index, contextP->endpointName);
    if (res < 0) return 0;
    index += res;

    if (NULL != contextP->msisdn)
    {
        res = utils_stringCopy(buffer + index, length - index, QUERY_DELIMITER QUERY_SMS);
        if (res < 0) return 0;
        index += res;
        res = utils_stringCopy(buffer + index, length - index, contextP->msisdn);
        if (res < 0) return 0;
        index += res;
    }

    switch (server->binding)
    {
    case BINDING_U:
        res = utils_stringCopy(buffer + index, length - index, "&b=U");
        break;
    case BINDING_UQ:
        res = utils_stringCopy(buffer + index, length - index, "&b=UQ");
        break;
    case BINDING_S:
        res = utils_stringCopy(buffer + index, length - index, "&b=S");
        break;
    case BINDING_SQ:
        res = utils_stringCopy(buffer + index, length - index, "&b=SQ");
        break;
    case BINDING_US:
        res = utils_stringCopy(buffer + index, length - index, "&b=US");
        break;
    case BINDING_UQS:
        res = utils_stringCopy(buffer + index, length - index, "&b=UQS");
        break;
    default:
        res = -1;
    }
    if (res < 0) return 0;
    index += res;

    if (0 != server->lifetime)
    {
        res = utils_stringCopy(buffer + index, length - index, QUERY_DELIMITER QUERY_LIFETIME);
        if (res < 0) return 0;
        index += res;
        res = utils_intToText(server->lifetime, (uint8_t*)(buffer + index), length - index);
        if (res == 0) return 0;
        index += res;
    }

    if(index < (int)length)
    {
        buffer[index++] = '\0';
    }
    else
    {
        return 0;
    }

    return index;
}

static void prv_handleRegistrationReply(lwm2m_transaction_t * transacP,
                                        void * message)
{
    coap_packet_t * packet = (coap_packet_t *)message;
    lwm2m_server_t * targetP = (lwm2m_server_t *)(transacP->userData);
    char logbuf[32] = {0};
    snprintf(logbuf,32,"%s",STR_STATUS(targetP->status));
    ECOMM_STRING(UNILOG_LWM2M, prv_handleRegistrationReply_1, P_INFO, "targetP->status=%s",(uint8_t*)logbuf);

    lwm2m_context_t* mContextP = (lwm2m_context_t *)(transacP->contextP);//EC add

    if (targetP->status == STATE_REG_PENDING)
    {
        time_t tv_sec = lwm2m_gettime();
        //if (tv_sec >= 0)
        //{
            targetP->registration = tv_sec;
        //}
        if (packet != NULL && packet->code == COAP_201_CREATED)
        {
            targetP->status = STATE_REGISTERED;
            if (NULL != targetP->location)
            {
                lwm2m_free(targetP->location);
            }
            targetP->location = coap_get_multi_option_as_string(packet->location_path);
            mContextP->location = targetP->location;
            ECOMM_STRING(UNILOG_LWM2M, prv_handleRegistrationReply_1_1, P_INFO, "location:(%s)", (uint8_t*)mContextP->location);
            ECOMM_TRACE(UNILOG_LWM2M, prv_handleRegistrationReply_2, P_INFO, 0, "Registration successful");
            LOG("Registration successful");
            if (mContextP->notifyCallback != NULL) mContextP->notifyCallback(LWM2M_NOTIFY_TYPE_REG, LWM2M_NOTIFY_CODE_SUCCESS, mContextP->clientId);
        }
        else
        {
            targetP->status = STATE_REG_FAILED;
            ECOMM_TRACE(UNILOG_LWM2M, prv_handleRegistrationReply_3, P_INFO, 0, "Registration failed");
            LOG("Registration failed");
            if (mContextP->notifyCallback != NULL) {
                if (packet != NULL && packet->code == COAP_400_BAD_REQUEST) mContextP->notifyCallback(LWM2M_NOTIFY_TYPE_REG, LWM2M_NOTIFY_CODE_BAD_REQUEST, mContextP->clientId);
                else if (packet != NULL && (packet->code == COAP_403_FORBIDDEN || packet->code == COAP_401_UNAUTHORIZED)) mContextP->notifyCallback(LWM2M_NOTIFY_TYPE_REG, LWM2M_NOTIFY_CODE_FORBIDDEN, mContextP->clientId);
                else if (packet != NULL && packet->code == COAP_412_PRECONDITION_FAILED) mContextP->notifyCallback(LWM2M_NOTIFY_TYPE_REG, LWM2M_NOTIFY_CODE_PRECONDITION_FAILED, mContextP->clientId);
                else mContextP->notifyCallback(LWM2M_NOTIFY_TYPE_REG, LWM2M_NOTIFY_CODE_TIMEOUT, mContextP->clientId);
            }
        }
    }
}

// send the registration for a single server
extern uint16_t SerReqMid; //MG add 20221205
static uint8_t prv_register(lwm2m_context_t * contextP,
                            lwm2m_server_t * server)
{
    char * query = NULL;
    int query_length;
    uint8_t * payload;
    int payload_length;
    lwm2m_transaction_t * transaction;

    payload_length = object_getRegisterPayloadBufferLength(contextP);
    if(payload_length == 0) return COAP_500_INTERNAL_SERVER_ERROR;
    payload = lwm2m_malloc(payload_length);
    if(!payload) return COAP_500_INTERNAL_SERVER_ERROR;
    payload_length = object_getRegisterPayload(contextP, payload, payload_length);
    if(payload_length == 0)
    {
        lwm2m_free(payload);
        return COAP_500_INTERNAL_SERVER_ERROR;
    }

    query_length = prv_getRegistrationQueryLength(contextP, server);
    if(query_length == 0)
    {
        lwm2m_free(payload);
        return COAP_500_INTERNAL_SERVER_ERROR;
    }

    if(contextP->contextType == 1 && contextP->extendQueryLen > 0 && contextP->extendQuery != NULL)
    {
        query = lwm2m_malloc(query_length + contextP->extendQueryLen);
        if(query == NULL)
        {
            lwm2m_free(payload);
            return COAP_500_INTERNAL_SERVER_ERROR;
        }
        if(prv_getRegistrationQuery(contextP, server, query, query_length) != query_length)
        {
            lwm2m_free(payload);
            lwm2m_free(query);
            return COAP_500_INTERNAL_SERVER_ERROR;
        }
        
        strcat(query, contextP->extendQuery);
        //sprintf(query,"%s%s",query,extend_query);
        
        lwm2m_free(contextP->extendQuery);
    }
    else
    {
        query = lwm2m_malloc(query_length);
        if(!query)
        {
            lwm2m_free(payload);
            return COAP_500_INTERNAL_SERVER_ERROR;
        }
        if(prv_getRegistrationQuery(contextP, server, query, query_length) != query_length)
        {
            lwm2m_free(payload);
            lwm2m_free(query);
            return COAP_500_INTERNAL_SERVER_ERROR;
        }
    }

    if (server->sessionH == NULL)
    {
        //EC add begin
        if (contextP->connectServerCallback) {
            ECOMM_TRACE(UNILOG_LWM2M, prv_register_1, P_INFO, 0, "call connectSeverCallback to get sessionH");
            server->sessionH = contextP->connectServerCallback(server->secObjInstID, contextP->userData);
        } else {
            server->sessionH = lwm2m_connect_server(server->secObjInstID, contextP->userData);
        }
        //EC add end
    }

    if (NULL == server->sessionH)
    {
        ECOMM_TRACE(UNILOG_LWM2M, prv_register_2, P_INFO, 0, "get sessionH is NULL");
        lwm2m_free(payload);
        lwm2m_free(query);
        //EC add begin
        if (contextP->notifyCallback != NULL) contextP->notifyCallback(LWM2M_NOTIFY_TYPE_REG, LWM2M_NOTIFY_CODE_LWM2M_SESSION_INVALID, contextP->clientId);
        //EC add end
        return COAP_503_SERVICE_UNAVAILABLE;
    }
	SerReqMid = contextP->nextMID++;//MG add 20221205
	//atUartPrint("\r\nserver req MID:%d",SerReqMid);
    transaction = lwm2m_transaction_new(server->sessionH, COAP_POST, NULL, NULL, SerReqMid, 4, NULL);
    if (transaction == NULL)
    {
        lwm2m_free(payload);
        lwm2m_free(query);
        return COAP_503_SERVICE_UNAVAILABLE;
    }

    coap_set_header_uri_path(transaction->message, "/"URI_REGISTRATION_SEGMENT);
    coap_set_header_uri_query(transaction->message, query);
    coap_set_header_content_type(transaction->message, LWM2M_CONTENT_LINK);
    coap_set_payload(transaction->message, payload, payload_length);

    transaction->callback = prv_handleRegistrationReply;
    transaction->userData = (void *) server;
    transaction->contextP = (void *) contextP; //EC add

    contextP->transactionList = (lwm2m_transaction_t *)LWM2M_LIST_ADD(contextP->transactionList, transaction);
	//kt add
	#if 0
    if (lwm2m_transaction_send(contextP, transaction) != 0)
    {
        ECOMM_TRACE(UNILOG_LWM2M, prv_register_3, P_INFO, 0, "call lwm2m_transaction_send fail");
        //lwm2m_free(payload); EC add
        //lwm2m_free(query);  EC add
        return COAP_503_SERVICE_UNAVAILABLE;
    }
	#endif
    ECOMM_TRACE(UNILOG_LWM2M, prv_register_4, P_INFO, 0, "call lwm2m_transaction_send success");

    //lwm2m_free(payload); EC add
    lwm2m_free(query); //EC add
    server->status = STATE_REG_PENDING;

    return COAP_NO_ERROR;
}

/*********MG 0809 add - hejiaqin***************/							
//send 
//extern uint8_t Enter_SendTask_Flag;
extern time_t start_send;
static uint8_t prv_send(lwm2m_context_t * contextP,
                            lwm2m_server_t * server,UINT8 raimode)
{
    uint8_t ret = COAP_NO_ERROR;
    lwm2m_context_t *context = contextP;
    lwm2m_transaction_t * transaction = NULL;
    int query_length1;
    int query_length2;
    int query_length;
    char *query;
    uint8_t * payload;
    int payload_length;
    uint16_t SendMID;

	ECOMM_TRACE(UNILOG_LWM2M, prv_send_0, P_INFO, 0, "call prv_send");
	
	if(context->notifyDataP == NULL || context->notifyDataP->value.asBuffer.buffer ==NULL)//kt flag 4
	{
		ret = COAP_503_SERVICE_UNAVAILABLE;
		goto ERROR;
	}

	query_length1 = strlen("?ep=");
	query_length2 = strlen(context->endpointName);
	query_length = query_length1 + query_length2;
	query = (char *)lwm2m_malloc(query_length);

//atUartPrint("\r\n query_length1:%d query_length2:%d query_length:%d",query_length1,query_length2,query_length);

	strcpy(query, "?ep=");
	strcat(query, context->endpointName);
	
//atUartPrint("\r\nquery:%s\r\n", query);

    payload = NULL;
    payload_length = 0;
	payload_length = strlen((char *)context->notifyDataP->value.asBuffer.buffer);
	payload = lwm2m_malloc(payload_length+1);
	strcpy((char *)payload,(char *)context->notifyDataP->value.asBuffer.buffer);

	//atUartPrint("\r\npayload:%s\r\n",payload);
	
	//ECOMM_TRACE(UNILOG_LWM2M, prv_register_3, P_INFO, 0, "call lwm2m_transaction_send fail");
	//atUartPrint("\r\nendpoint: %s\r\n", context->endpointName);	
	//atUartPrint("query: %s\n", query);
	//char query[20]="?ep=869033020000056";
	//uint8_t payload[83]="[{\"n\":\"/19/1/0\",\"vs\":{\"batteryLevel\":\"100\",\"physicalState\":\"0\",\"smokeStatus\":\"0\"}}]";
	//atUartPrint("\r\npayload %s\r\n", (char *)context->notifyDataP->value.asBuffer.buffer);
	
	SendMID = contextP->nextMID++;
	//SendMid_CON = SendMID;	
	//atUartPrint("\r\nSendMID:%d",SendMID);
    //transaction = lwm2m_transaction_new(server->sessionH, COAP_POST, NULL, NULL, contextP->nextMID++, 4, NULL);
	transaction = lwm2m_transaction_new(server->sessionH, COAP_POST, NULL, NULL, SendMID, 4, NULL);
	
	if (transaction == NULL)
	 {	 			
	 	ret = COAP_503_SERVICE_UNAVAILABLE;
		goto ERROR;
	 }

	//setting of packet
    coap_set_header_uri_path(transaction->message, "/"URI_SEND_SEGMENT);
	coap_set_header_uri_query(transaction->message, query);
	coap_set_header_content_type(transaction->message, LWM2M_CONTENT_JSON);
   
    coap_set_payload(transaction->message, payload, payload_length);

	transaction->lwm2m_send_rai = raimode;//kt add	
	transaction->response_timeout = 4;//kt add for AT+LWM2MSEND 3s+4x4s=19s
	
    //transaction->callback = prv_handleRegistrationReply;
    transaction->userData = (void *) server;
    contextP->transactionList = (lwm2m_transaction_t *)LWM2M_LIST_ADD(contextP->transactionList, transaction);

	ECOMM_TRACE(UNILOG_LWM2M, prv_send_1, P_INFO, 1, "rai_mode:%d",raimode);

#if 0	
	if(rai_mode)
	{
		if (RAI_lwm2m_transaction_send(contextP, transaction) != 0)
	    {
	    	//Enter_SendTask_Flag =0;
	        ECOMM_TRACE(UNILOG_LWM2M, prv_send_2, P_INFO, 0, "call RAI_lwm2m_transaction_send fail");
	        ret = COAP_503_SERVICE_UNAVAILABLE;
			goto ERROR;
	    }		
	}
	else
	{
		if (lwm2m_transaction_send(contextP, transaction) != 0)
		{
			//Enter_SendTask_Flag =0;
			ECOMM_TRACE(UNILOG_LWM2M, prv_send_3, P_INFO, 0, "call lwm2m_transaction_send fail");
			ret = COAP_503_SERVICE_UNAVAILABLE;
			goto ERROR;
		}	
	}
#endif
ERROR:

	//Enter_SendTask_Flag =0;
	
	if(query)
	{
		lwm2m_free(query);
	}
	
	if(contextP->notifyDataP != NULL)
	{
		ECOMM_TRACE(UNILOG_LWM2M, prv_send_3_0, P_INFO, 0, "free notifyDataP");
		lwm2m_data_free( 1 ,contextP->notifyDataP); 
		//lwm2m_free(contextP->notifyDataP);
		contextP->notifyDataP = NULL;
	}
	
#if 0	
	lwm2m_free(payload);
	if(transaction->message != NULL)
	{
		ECOMM_TRACE(UNILOG_LWM2M, prv_send_3_1, P_INFO, 0, "free message");
		coap_free_header(transaction->message);
        //coap_free_payload(transaction->message);
		lwm2m_free(transaction->message);
		transaction->message = NULL;
	}
	if(transaction->buffer != NULL)
	{
		lwm2m_free(transaction->buffer);
		transaction->buffer = NULL;	
	}
	/*if(transaction->userData)
	{
		lwm2m_free(transaction->userData);
		//transaction->userData = NULL; 
	}
	if(transaction->next)
	{
		lwm2m_free(transaction->userData);
		//transaction->userData = NULL; 
	}*/

	if(transaction)
	{
		lwm2m_free(transaction);
		transaction = NULL;
	}
#endif

    ECOMM_TRACE(UNILOG_LWM2M, prv_send_4, P_INFO, 0, "call lwm2m_transaction_send success");


    return ret;

}
/*********MG 0809 end - hejiaqin***************/


/************************Revise andlink*******************************/
//update con msg get ack  ����con��Ϣ��ȡget
static void prv_handleRegistrationUpdateReply(lwm2m_transaction_t * transacP,
                                              void * message)
{
    coap_packet_t * packet = (coap_packet_t *)message;
    lwm2m_server_t * targetP = (lwm2m_server_t *)(transacP->userData);
    lwm2m_context_t* mContextP = (lwm2m_context_t *)(transacP->contextP);//EC add

    ECOMM_TRACE(UNILOG_LWM2M, prv_handleRegistrationUpdateReply_1, P_INFO, 0, "update con msg get ack");

    if (targetP->status == STATE_REG_UPDATE_PENDING)
    {
        time_t tv_sec = lwm2m_gettime();
        //if (tv_sec >= 0)
        //{
            targetP->registration = tv_sec;
            ECOMM_TRACE(UNILOG_LWM2M, prv_handleRegistrationUpdateReply_2, P_INFO, 1, "change reg time to %d",targetP->registration);
        //}
        if (packet != NULL && packet->code == COAP_204_CHANGED)
        {
            targetP->status = STATE_REGISTERED;
            LOG("Registration update successful");
            ECOMM_TRACE(UNILOG_LWM2M, prv_handleRegistrationUpdateReply_3, P_INFO, 0, "204 change reg status to STATE_REGISTERED");
            //EC add begin
            if (mContextP->notifyCallback != NULL) 
                mContextP->notifyCallback(LWM2M_NOTIFY_TYPE_PING, LWM2M_NOTIFY_CODE_SUCCESS, mContextP->updateMode);
            //EC add end
        }
        else
        {
        	//kt add
        	if(mContextP->updateMode != LWM2M_OBJECT_UPDATE && mContextP->contextType != 1)//ctwing:contextType == 1
	        {
				targetP->status = STATE_REGISTERED;//just notify up level and maintain the previous state
        	}
			else
			{
				targetP->status = STATE_REG_FAILED; 
			}
            ECOMM_TRACE(UNILOG_LWM2M, prv_handleRegistrationUpdateReply_4, P_INFO, 1, "packet->code:%d reg failed",packet->code);
            LOG("Registration update failed");
            if (mContextP->notifyCallback != NULL) {
                if (packet != NULL && packet->code == COAP_400_BAD_REQUEST) mContextP->notifyCallback(LWM2M_NOTIFY_TYPE_PING, LWM2M_NOTIFY_CODE_BAD_REQUEST, mContextP->updateMode);
                else if (packet != NULL && (packet->code == COAP_403_FORBIDDEN || packet->code == COAP_401_UNAUTHORIZED)) mContextP->notifyCallback(LWM2M_NOTIFY_TYPE_PING, LWM2M_NOTIFY_CODE_FORBIDDEN, mContextP->updateMode);
                else if (packet != NULL && packet->code == COAP_404_NOT_FOUND) mContextP->notifyCallback(LWM2M_NOTIFY_TYPE_PING, LWM2M_NOTIFY_CODE_NOT_FOUND, mContextP->updateMode);
				else if(mContextP->updateMode == LWM2M_OBJECT_ADD) 
				{
					mContextP->notifyCallback(LWM2M_NOTIFY_TYPE_PING, LWM2M_NOTIFY_CODE_ADD_OBJECT_FAILED, mContextP->updateMode);
				}
				else if(mContextP->updateMode == LWM2M_OBJECT_DELETE) 
				{
					mContextP->notifyCallback(LWM2M_NOTIFY_TYPE_PING, LWM2M_NOTIFY_CODE_SUCCESS, mContextP->updateMode);
				}
                else mContextP->notifyCallback(LWM2M_NOTIFY_TYPE_PING, LWM2M_NOTIFY_CODE_TIMEOUT, mContextP->updateMode);
            }
        }
    }
}

static int prv_updateRegistration(lwm2m_context_t * contextP,
                                  lwm2m_server_t * server,
                                  bool withObjects)
{
    lwm2m_transaction_t * transaction;
    uint8_t * payload = NULL;
    int payload_length;

    ECOMM_TRACE(UNILOG_LWM2M, prv_updateRegistration_1, P_INFO, 0, "to update");
    transaction = lwm2m_transaction_new(server->sessionH, COAP_POST, NULL, NULL, contextP->nextMID++, 4, NULL);
    if (transaction == NULL) return COAP_500_INTERNAL_SERVER_ERROR;

    coap_set_header_uri_path(transaction->message, server->location);
    
    coap_packet_t* messageP = (coap_packet_t*)(transaction->message);
    messageP->sendOption=SEND_OPTION_RAI_DL_FOLLOWED;

    if (withObjects == true)
    {
        payload_length = object_getRegisterPayloadBufferLength(contextP);
        if(payload_length == 0)
        {
            lwm2m_transaction_free(transaction);
            return COAP_500_INTERNAL_SERVER_ERROR;
        }

        payload = lwm2m_malloc(payload_length);
        if(!payload)
        {
            lwm2m_transaction_free(transaction);
            return COAP_500_INTERNAL_SERVER_ERROR;
        }

        payload_length = object_getRegisterPayload(contextP, payload, payload_length);
        if(payload_length == 0)
        {
            lwm2m_transaction_free(transaction);
            lwm2m_free(payload);
            return COAP_500_INTERNAL_SERVER_ERROR;
        }
        coap_set_payload(transaction->message, payload, payload_length);
    }

    transaction->callback = prv_handleRegistrationUpdateReply;
    transaction->userData = (void *) server;
    transaction->contextP = (void *) contextP; //EC add
    transaction->buffer=NULL;
    transaction->buffer_len=0;

    contextP->transactionList = (lwm2m_transaction_t *)LWM2M_LIST_ADD(contextP->transactionList, transaction);

    //if (lwm2m_transaction_send(contextP, transaction) == 0)
    //{
        server->status = STATE_REG_UPDATE_PENDING;
    //}

    if (withObjects == true)
    {
        //lwm2m_free(payload); EC add
    }
    return COAP_NO_ERROR;
}

// update the registration of a given server
int lwm2m_update_registration(lwm2m_context_t * contextP,
                              uint16_t shortServerID,
                              bool withObjects)
{
    lwm2m_server_t * targetP;
    uint8_t result;

    LOG_ARG("State: %s, shortServerID: %d", STR_STATE(contextP->state), shortServerID);

    result = COAP_NO_ERROR;

    targetP = contextP->serverList;
    if (targetP == NULL)
    {
        if (object_getServers(contextP, false) == -1)
        {
            LOG("No server found");
            return COAP_404_NOT_FOUND;
        }
    }
    while (targetP != NULL && result == COAP_NO_ERROR)
    {
        if (shortServerID != 0)
        {
            if (targetP->shortID == shortServerID)
            {
                // found the server, trigger the update transaction
                if (targetP->status == STATE_REGISTERED
                 || targetP->status == STATE_REG_UPDATE_PENDING)
                {
                    if (withObjects == true)
                    {
                        targetP->status = STATE_REG_FULL_UPDATE_NEEDED;
                    }
                    else
                    {
                        targetP->status = STATE_REG_UPDATE_NEEDED;
                    }
                    return COAP_NO_ERROR;
                }
                else if ((targetP->status == STATE_REG_FULL_UPDATE_NEEDED)
                      || (targetP->status == STATE_REG_UPDATE_NEEDED))
                {
                    // if REG (FULL) UPDATE is already set, returns COAP_NO_ERROR
                    if (withObjects == true)
                    {
                        targetP->status = STATE_REG_FULL_UPDATE_NEEDED;
                    }
                    return COAP_NO_ERROR;
                }
                else
                {
                    return COAP_400_BAD_REQUEST;
                }
            }
        }
        else
        {
            if (targetP->status == STATE_REGISTERED
             || targetP->status == STATE_REG_UPDATE_PENDING)
            {
                if (withObjects == true)
                {
                    targetP->status = STATE_REG_FULL_UPDATE_NEEDED;
                }
                else
                {
                    targetP->status = STATE_REG_UPDATE_NEEDED;
                }
            }
        }
        targetP = targetP->next;
    }

    if (shortServerID != 0
     && targetP == NULL)
    {
        // no server found
        result = COAP_404_NOT_FOUND;
    }

    return result;
}

extern lwm2mClientContext gLwm2mClient[LWM2M_CLIENT_MAX_INSTANCE_NUM];	
extern void MG_lwm2m_send_response(int send_code);

/*********MG 0809 add - hejiaqin***************/
uint8_t send_start(lwm2m_context_t * contextP,UINT8 raimode)
{
    lwm2m_server_t * targetP;
    uint8_t result = COAP_NO_ERROR;
	UINT8 rai_mode=0;

	//kt add	
	rai_mode = raimode;
	
    targetP = contextP->serverList;
    while (targetP != NULL)
    {
    	//kt add ����ʱ�����߻��Ѻ����ڻỰδ�ָ���������ֱ�ӱ���
		if(targetP->sessionH == NULL)
		{			
			//lwm2mClientContext *pContext = &gLwm2mClient[0];
			if((lwm2m_gettime() - start_send) >= 19)//19s
			{
				MG_lwm2m_send_response(AT_RC_ERROR);
				return result;				
			}
			
			osDelay(100);
			continue;
		}
		
       //if (targetP->status == STATE_SEND_NEED)
        //{
            result = prv_send(contextP, targetP,rai_mode);
        //}
        targetP = targetP->next;
    }
    return result;
}
/*********MG 0809 end - hejiaqin***************/


uint8_t registration_start(lwm2m_context_t * contextP)
{
    lwm2m_server_t * targetP;
    uint8_t result;

    LOG_ARG("State: %s", STR_STATE(contextP->state));

    result = COAP_NO_ERROR;

    targetP = contextP->serverList;
    while (targetP != NULL && result == COAP_NO_ERROR)
    {
        char logbuf[32] = {0};
        snprintf(logbuf,32,"%s",STR_STATUS(targetP->status));
        ECOMM_STRING(UNILOG_LWM2M, registration_start_1, P_INFO, "server's registrate status:%s",(uint8_t*)logbuf);
        if (targetP->status == STATE_DEREGISTERED
         || targetP->status == STATE_REG_FAILED)
        {
            result = prv_register(contextP, targetP);
        }
        targetP = targetP->next;
    }

    return result;
}


/*
 * Returns STATE_REG_PENDING if at least one registration is still pending
 * Returns STATE_REGISTERED if no registration is pending and there is at least one server the client is registered to
 * Returns STATE_REG_FAILED if all registration failed.
 */
lwm2m_status_t registration_getStatus(lwm2m_context_t * contextP)
{
    lwm2m_server_t * targetP;
    lwm2m_status_t reg_status;

    //ECOMM_TRACE(UNILOG_LWM2M, registration_getStatus_1, P_INFO, 0, "enter");
    LOG_ARG("State: %s", STR_STATE(contextP->state));

    targetP = contextP->serverList;
    reg_status = STATE_REG_FAILED;

    while (targetP != NULL)
    {
        LOG_ARG("targetP->status: %s", STR_STATUS(targetP->status));
        //char logbuf[32] = {0};
        //snprintf(logbuf,32,"%s",STR_STATUS(targetP->status));
        //ECOMM_STRING(UNILOG_LWM2M, registration_getStatus_2, P_INFO, "targetP->status:%s", (uint8_t*)logbuf);
        switch (targetP->status)
        {
            case STATE_REGISTERED:
            case STATE_REG_UPDATE_NEEDED:
            case STATE_REG_FULL_UPDATE_NEEDED:
            case STATE_REG_UPDATE_PENDING:
                if (reg_status == STATE_REG_FAILED)
                {
                    reg_status = STATE_REGISTERED;
                }
                break;

            case STATE_REG_PENDING:
                reg_status = STATE_REG_PENDING;
                break;

            case STATE_DEREG_PENDING://EC add for complete deregister process
                reg_status = STATE_DEREG_PENDING;
                break;
            case STATE_REG_FAILED:
                reg_status = STATE_REG_FAILED;//EC add
                break;
            case STATE_DEREGISTERED:
                reg_status = STATE_DEREGISTERED;//EC add
                break; 
            default:
                break;
        }
        LOG_ARG("reg_status: %s", STR_STATUS(reg_status));
        //snprintf(logbuf,32,"%s",STR_STATUS(reg_status));
        //ECOMM_STRING(UNILOG_LWM2M, registration_getStatus_3, P_INFO, "reg_status:%s", (uint8_t*)logbuf);

        targetP = targetP->next;
    }

    return reg_status;
}

static void prv_handleDeregistrationReply(lwm2m_transaction_t * transacP,
                                          void * message)
{
    lwm2m_server_t * targetP;
    ECOMM_TRACE(UNILOG_LWM2M, prv_handleDeregistrationReply_1, P_INFO, 0, "enter userData:0x%x", transacP->userData);

    targetP = (lwm2m_server_t *)(transacP->userData);
    if (NULL != targetP)
    {
        ECOMM_TRACE(UNILOG_LWM2M, prv_handleDeregistrationReply_2, P_INFO, 1, "targetP->status=%",targetP->status);
        if (targetP->status == STATE_DEREG_PENDING)
        {
            targetP->status = STATE_DEREGISTERED;
            //EC add begin
            lwm2m_context_t* mContextP = (lwm2m_context_t *)transacP->contextP;
            if (mContextP->notifyCallback != NULL) 
                mContextP->notifyCallback(LWM2M_NOTIFY_TYPE_DEREG, LWM2M_NOTIFY_CODE_SUCCESS, 0);
            //EC add end
        }
    }
}

void registration_deregister(lwm2m_context_t * contextP,
                             lwm2m_server_t * serverP)
{
    lwm2m_transaction_t * transaction;

    LOG_ARG("State: %s, serverP->status: %s", STR_STATE(contextP->state), STR_STATUS(serverP->status));
    ECOMM_TRACE(UNILOG_LWM2M, registration_deregister_1, P_INFO, 1, "serverP->status:%d",serverP->status);

    if (serverP->status == STATE_DEREGISTERED
     || serverP->status == STATE_REG_PENDING
     || serverP->status == STATE_DEREG_PENDING
     || serverP->status == STATE_REG_FAILED
     || serverP->location == NULL)
    {
        return;
    }
    //EC add begin
    if (serverP->sessionH == NULL)
    {
        if (contextP->connectServerCallback) {
            ECOMM_TRACE(UNILOG_LWM2M, registration_deregister_2, P_INFO, 0, "call connectSeverCallback to get sessionH");
            serverP->sessionH = contextP->connectServerCallback(serverP->secObjInstID, contextP->userData);
        } else {
            serverP->sessionH = lwm2m_connect_server(serverP->secObjInstID, contextP->userData);
        }
    }

    if (NULL == serverP->sessionH)
    {
        ECOMM_TRACE(UNILOG_LWM2M, registration_deregister_3, P_INFO, 0, "get sessionH is NULL");
        if (contextP->notifyCallback != NULL) contextP->notifyCallback(LWM2M_NOTIFY_TYPE_DEREG, LWM2M_NOTIFY_CODE_LWM2M_SESSION_INVALID, contextP->clientId);
        return ;
    }
    //EC add end

    ECOMM_TRACE(UNILOG_LWM2M, registration_deregister_4, P_INFO, 1, "send deregister package msgid:%d",contextP->nextMID);
    transaction = lwm2m_transaction_new(serverP->sessionH, COAP_DELETE, NULL, NULL, contextP->nextMID++, 4, NULL);
    if (transaction == NULL) return;

    coap_set_header_uri_path(transaction->message, serverP->location);

    transaction->callback = prv_handleDeregistrationReply;
    transaction->userData = (void *) serverP;
    transaction->contextP = (void *) contextP; //EC add

    contextP->transactionList = (lwm2m_transaction_t *)LWM2M_LIST_ADD(contextP->transactionList, transaction);
    //if (lwm2m_transaction_send(contextP, transaction) == 0)
    //{
        serverP->status = STATE_DEREG_PENDING;
    //}
}
                             
void ct_registration_deregister(lwm2m_context_t * contextP,
                             lwm2m_server_t * serverP)
{
    coap_packet_t message[1];
    uint8_t       temp_token[COAP_TOKEN_LEN];
    time_t        tv_sec = lwm2m_gettime();
    uint16_t      mID    = contextP->nextMID++;
    
    LOG_ARG("State: %s, serverP->status: %s", STR_STATE(contextP->state), STR_STATUS(serverP->status));

    if (serverP->status == STATE_DEREGISTERED
     || serverP->status == STATE_REG_PENDING
     || serverP->status == STATE_DEREG_PENDING
     || serverP->status == STATE_REG_FAILED
     || serverP->location == NULL)
    {
        return;
    }

    coap_init_message(message, COAP_TYPE_CON, COAP_DELETE, mID);
    coap_set_header_uri_path(message,serverP->location);

    temp_token[0] = mID;
    temp_token[1] = mID >> 8;
    temp_token[2] = tv_sec;
    temp_token[3] = tv_sec >> 8;
    temp_token[4] = tv_sec >> 16;
    temp_token[5] = tv_sec >> 24;
    coap_set_header_token(message, temp_token, 4);
    message_send(contextP, message, serverP->sessionH);
}
#endif

void ct_lwm2m_deregister(lwm2m_context_t * context)
{
    lwm2m_server_t * server = context->serverList;

    LOG("Entering");
    while (NULL != server)
    {
        ct_registration_deregister(context, server);
        server = server->next;
    }
}

int updateRegistration(lwm2m_context_t * contextP,lwm2m_server_t * server)
{
    return prv_updateRegistration(contextP,server,false);
}

#ifdef LWM2M_SERVER_MODE
static void prv_freeClientObjectList(lwm2m_client_object_t * objects)
{
    while (objects != NULL)
    {
        lwm2m_client_object_t * objP;

        while (objects->instanceList != NULL)
        {
            lwm2m_list_t * target;

            target = objects->instanceList;
            objects->instanceList = objects->instanceList->next;
            lwm2m_free(target);
        }

        objP = objects;
        objects = objects->next;
        lwm2m_free(objP);
    }
}

static int prv_getParameters(multi_option_t * query,
                             char ** nameP,
                             uint32_t * lifetimeP,
                             char ** msisdnP,
                             lwm2m_binding_t * bindingP,
                             char ** versionP)
{
    *nameP = NULL;
    *lifetimeP = 0;
    *msisdnP = NULL;
    *bindingP = BINDING_UNKNOWN;
    *versionP = NULL;

    while (query != NULL)
    {
        if (lwm2m_strncmp((char *)query->data, QUERY_NAME, QUERY_NAME_LEN) == 0)
        {
            if (*nameP != NULL) goto error;
            if (query->len == QUERY_NAME_LEN) goto error;

            *nameP = (char *)lwm2m_malloc(query->len - QUERY_NAME_LEN + 1);
            if (*nameP != NULL)
            {
                memcpy(*nameP, query->data + QUERY_NAME_LEN, query->len - QUERY_NAME_LEN);
                (*nameP)[query->len - QUERY_NAME_LEN] = 0;
            }
        }
        else if (lwm2m_strncmp((char *)query->data, QUERY_SMS, QUERY_SMS_LEN) == 0)
        {
            if (*msisdnP != NULL) goto error;
            if (query->len == QUERY_SMS_LEN) goto error;

            *msisdnP = (char *)lwm2m_malloc(query->len - QUERY_SMS_LEN + 1);
            if (*msisdnP != NULL)
            {
                memcpy(*msisdnP, query->data + QUERY_SMS_LEN, query->len - QUERY_SMS_LEN);
                (*msisdnP)[query->len - QUERY_SMS_LEN] = 0;
            }
        }
        else if (lwm2m_strncmp((char *)query->data, QUERY_LIFETIME, QUERY_LIFETIME_LEN) == 0)
        {
            int i;

            if (*lifetimeP != 0) goto error;
            if (query->len == QUERY_LIFETIME_LEN) goto error;

            for (i = QUERY_LIFETIME_LEN ; i < query->len ; i++)
            {
                if (query->data[i] < '0' || query->data[i] > '9') goto error;
                *lifetimeP = (*lifetimeP * 10) + (query->data[i] - '0');
            }
        }
        else if (lwm2m_strncmp((char *)query->data, QUERY_VERSION, QUERY_VERSION_LEN) == 0)
        {
            if (*versionP != NULL) goto error;
            if (query->len == QUERY_VERSION_LEN) goto error;

            *versionP = (char *)lwm2m_malloc(query->len - QUERY_VERSION_LEN + 1);
            if (*versionP != NULL)
            {
                memcpy(*versionP, query->data + QUERY_VERSION_LEN, query->len - QUERY_VERSION_LEN);
                (*versionP)[query->len - QUERY_VERSION_LEN] = 0;
            }
        }
        else if (lwm2m_strncmp((char *)query->data, QUERY_BINDING, QUERY_BINDING_LEN) == 0)
        {
            if (*bindingP != BINDING_UNKNOWN) goto error;
            if (query->len == QUERY_BINDING_LEN) goto error;

            *bindingP = utils_stringToBinding(query->data + QUERY_BINDING_LEN, query->len - QUERY_BINDING_LEN);
        }
        query = query->next;
    }

    return 0;

error:
    if (*nameP != NULL) lwm2m_free(*nameP);
    if (*msisdnP != NULL) lwm2m_free(*msisdnP);
    if (*versionP != NULL) lwm2m_free(*versionP);

    return -1;
}

static uint16_t prv_splitLinkAttribute(uint8_t * data,
                                       uint16_t length,
                                       uint16_t * keyStart,
                                       uint16_t * keyLength,
                                       uint16_t * valueStart,
                                       uint16_t * valueLength)
{
    uint16_t index;
    uint16_t end;

    index = 0;
    while (index < length && data[index] == ' ') index++;
    if (index == length) return 0;

    if (data[index] == REG_ATTR_SEPARATOR)
    {
        index++;
    }
    if (index == length) return 0;

    *keyStart = index;

    while (index < length && data[index] != REG_ATTR_EQUALS) index++;
    if (index == *keyStart || index == length) return 0;

    *keyLength = index - *keyStart;

    index++;
    while (index < length && data[index] == ' ') index++;
    if (index == length) return 0;

    *valueStart = index;

    while (index < length && data[index] != REG_ATTR_SEPARATOR) index++;
    end = index;

    index--;
    while (index > *valueStart && data[index] == ' ') index--;
    if (index == *valueStart) return 0;

    *valueLength = index - *valueStart + 1;

    return end;
}

static int prv_parseLinkAttributes(uint8_t * data,
                                   uint16_t length,
                                   bool * supportJSON,
                                   char ** altPath)
{
    uint16_t index;
    uint16_t pathStart;
    uint16_t pathLength;
    bool isValid;

    isValid = false;

    // Expecting application/link-format (RFC6690)
    // leading space were removed before. Remove trailing spaces.
    while (length > 0 && data[length-1] == ' ') length--;

    // strip open tag
    if (length >= 2 && data[0] == REG_URI_START)
    {
        data += 1;
        length -= 1;
    }
    else
    {
        return 0;
    }

    pathStart = 0;
    index = length - 1;
    while (index > 0 && data[index] != REG_URI_END) index--;
    // link attributes are required
    if (index == 0 || index == length - 1) return 0;

    // If there is a preceding /, remove it
    if (data[pathStart] == '/')
    {
        pathStart += 1;
    }
    pathLength = index - pathStart;

    index++;
    if (index >= length || data[index] != REG_ATTR_SEPARATOR) return 0;
    index++;

    while (index < length)
    {
        uint16_t result;
        uint16_t keyStart;
        uint16_t keyLength;
        uint16_t valueStart;
        uint16_t valueLength;

        result = prv_splitLinkAttribute(data + index, length - index, &keyStart, &keyLength, &valueStart, &valueLength);
        if (result == 0) return 0;

        if (keyLength == REG_ATTR_TYPE_KEY_LEN
         && 0 == lwm2m_strncmp(REG_ATTR_TYPE_KEY, (char*)data + index + keyStart, keyLength))
        {
            if (isValid == true) return 0; // declared twice
            if (valueLength != REG_ATTR_TYPE_VALUE_LEN
             || 0 != lwm2m_strncmp(REG_ATTR_TYPE_VALUE, (char*)data + index + valueStart, valueLength))
            {
                return 0;
            }
            isValid = true;
        }
        else if (keyLength == REG_ATTR_CONTENT_KEY_LEN
              && 0 == lwm2m_strncmp(REG_ATTR_CONTENT_KEY, (char*)data + index + keyStart, keyLength))
        {
            if (*supportJSON == true) return 0; // declared twice
            if (valueLength == REG_ATTR_CONTENT_JSON_LEN
             && 0 == lwm2m_strncmp(REG_ATTR_CONTENT_JSON, (char*)data + index + valueStart, valueLength))
            {
                *supportJSON = true;
            }
            else
            {
                return 0;
            }
        }
        // else ignore this one

        index += result;
    }

    if (isValid == false) return 0;

    if (pathLength != 0)
    {
        *altPath = (char *)lwm2m_malloc(pathLength + 1);
        if (*altPath == NULL) return 0;
        memcpy(*altPath, data + pathStart, pathLength);
        (*altPath)[pathLength] = 0;
    }

    return 1;
}

static int prv_getId(uint8_t * data,
                     uint16_t length,
                     uint16_t * objId,
                     uint16_t * instanceId)
{
    int value;
    uint16_t limit;

    // Expecting application/link-format (RFC6690)
    // leading space were removed before. Remove trailing spaces.
    while (length > 0 && data[length-1] == ' ') length--;

    // strip open and close tags
    if (length >= 1 && data[0] == REG_URI_START && data[length-1] == REG_URI_END)
    {
        data += 1;
        length -= 2;
    }
    else
    {
        return 0;
    }

    // If there is a preceding /, remove it
    if (length >= 1 && data[0] == '/')
    {
        data += 1;
        length -= 1;
    }

    limit = 0;
    while (limit < length && data[limit] != '/') limit++;
    value = lwm2m_uri_getNumber(data, limit);
    if (value < 0 || value >= LWM2M_MAX_ID) return 0;
    *objId = value;

    if (limit < length)
    {
        limit += 1;
        data += limit;
        length -= limit;

        if (length > 0)
        {
            value = lwm2m_uri_getNumber(data, length);
            if (value >= 0 && value < LWM2M_MAX_ID)
            {
                *instanceId = value;
                return 2;
            }
            else
            {
                return 0;
            }
        }
    }

    return 1;
}

static lwm2m_client_object_t * prv_decodeRegisterPayload(uint8_t * payload,
                                                         uint16_t payloadLength,
                                                         bool * supportJSON,
                                                         char ** altPath)
{
    uint16_t index;
    lwm2m_client_object_t * objList;
    bool linkAttrFound;

    *altPath = NULL;
    *supportJSON = false;
    objList = NULL;
    linkAttrFound = false;
    index = 0;

    while (index <= payloadLength)
    {
        uint16_t start;
        uint16_t length;
        int result;
        uint16_t id;
        uint16_t instance;

        while (index < payloadLength && payload[index] == ' ') index++;
        if (index == payloadLength) break;

        start = index;
        while (index < payloadLength && payload[index] != REG_DELIMITER) index++;
        length = index - start;

        result = prv_getId(payload + start, length, &id, &instance);
        if (result != 0)
        {
            lwm2m_client_object_t * objectP;

            objectP = (lwm2m_client_object_t *)lwm2m_list_find((lwm2m_list_t *)objList, id);
            if (objectP == NULL)
            {
                objectP = (lwm2m_client_object_t *)lwm2m_malloc(sizeof(lwm2m_client_object_t));
                memset(objectP, 0, sizeof(lwm2m_client_object_t));
                if (objectP == NULL) goto error;
                objectP->id = id;
                objList = (lwm2m_client_object_t *)LWM2M_LIST_ADD(objList, objectP);
            }
            if (result == 2)
            {
                lwm2m_list_t * instanceP;

                instanceP = lwm2m_list_find(objectP->instanceList, instance);
                if (instanceP == NULL)
                {
                    instanceP = (lwm2m_list_t *)lwm2m_malloc(sizeof(lwm2m_list_t));
                    memset(instanceP, 0, sizeof(lwm2m_list_t));
                    instanceP->id = instance;
                    objectP->instanceList = LWM2M_LIST_ADD(objectP->instanceList, instanceP);
                }
            }
        }
        else if (linkAttrFound == false)
        {
            result = prv_parseLinkAttributes(payload + start, length, supportJSON, altPath);
            if (result == 0) goto error;

            linkAttrFound = true;
        }
        else goto error;

        index++;
    }

    return objList;

error:
    if (*altPath != NULL)
    {
        lwm2m_free(*altPath);
        *altPath = NULL;
    }
    prv_freeClientObjectList(objList);

    return NULL;
}

static lwm2m_client_t * prv_getClientByName(lwm2m_context_t * contextP,
                                            char * name)
{
    lwm2m_client_t * targetP;

    targetP = contextP->clientList;
    while (targetP != NULL && strcmp(name, targetP->name) != 0)
    {
        targetP = targetP->next;
    }

    return targetP;
}

void registration_freeClient(lwm2m_client_t * clientP)
{
    LOG("Entering");
    if (clientP->name != NULL) lwm2m_free(clientP->name);
    if (clientP->msisdn != NULL) lwm2m_free(clientP->msisdn);
    if (clientP->altPath != NULL) lwm2m_free(clientP->altPath);
    prv_freeClientObjectList(clientP->objectList);
    while(clientP->observationList != NULL)
    {
        lwm2m_observation_t * targetP;

        targetP = clientP->observationList;
        clientP->observationList = clientP->observationList->next;
        lwm2m_free(targetP);
    }
    lwm2m_free(clientP);
}

static int prv_getLocationString(uint16_t id,
                                 char location[MAX_LOCATION_LENGTH])
{
    int index;
    int result;

    memset(location, 0, MAX_LOCATION_LENGTH);

    result = utils_stringCopy(location, MAX_LOCATION_LENGTH, "/"URI_REGISTRATION_SEGMENT"/");
    if (result < 0) return 0;
    index = result;

    result = utils_intToText(id, (uint8_t*)location + index, MAX_LOCATION_LENGTH - index);
    if (result == 0) return 0;

    return index + result;
}

uint8_t registration_handleRequest(lwm2m_context_t * contextP,
                                   lwm2m_uri_t * uriP,
                                   void * fromSessionH,
                                   coap_packet_t * message,
                                   coap_packet_t * response)
{
    uint8_t result;
    time_t tv_sec;

    LOG_URI(uriP);
    tv_sec = lwm2m_gettime();
    if (tv_sec < 0) return COAP_500_INTERNAL_SERVER_ERROR;

    switch(message->code)
    {
    case COAP_POST:
    {
        char * name = NULL;
        uint32_t lifetime;
        char * msisdn;
        char * altPath;
        char * version;
        lwm2m_binding_t binding;
        lwm2m_client_object_t * objects;
        bool supportJSON;
        lwm2m_client_t * clientP;
        char location[MAX_LOCATION_LENGTH];

        if (0 != prv_getParameters(message->uri_query, &name, &lifetime, &msisdn, &binding, &version))
        {
            return COAP_400_BAD_REQUEST;
        }
        if (message->content_type != (coap_content_type_t)LWM2M_CONTENT_LINK
         && message->content_type != (coap_content_type_t)LWM2M_CONTENT_TEXT)
        {
            return COAP_400_BAD_REQUEST;
        }

        objects = prv_decodeRegisterPayload(message->payload, message->payload_len, &supportJSON, &altPath);

        switch (uriP->flag & LWM2M_URI_MASK_ID)
        {
        case 0:
            // Register operation
            // Version is mandatory
            if (version == NULL)
            {
                if (name != NULL) lwm2m_free(name);
                if (msisdn != NULL) lwm2m_free(msisdn);
                return COAP_400_BAD_REQUEST;
            }
            // Endpoint client name is mandatory
            if (name == NULL)
            {
                lwm2m_free(version);
                if (msisdn != NULL) lwm2m_free(msisdn);
                return COAP_400_BAD_REQUEST;
            }
            // Object list is mandatory
            if (objects == NULL)
            {
                lwm2m_free(version);
                lwm2m_free(name);
                if (msisdn != NULL) lwm2m_free(msisdn);
                return COAP_400_BAD_REQUEST;
            }
            // version must be 1.0
            if (strlen(version) != LWM2M_VERSION_LEN
                || lwm2m_strncmp(version, LWM2M_VERSION, LWM2M_VERSION_LEN))
            {
                lwm2m_free(version);
                lwm2m_free(name);
                if (msisdn != NULL) lwm2m_free(msisdn);
                return COAP_412_PRECONDITION_FAILED;
            }

            if (lifetime == 0)
            {
                lifetime = LWM2M_DEFAULT_LIFETIME;
            }

            clientP = prv_getClientByName(contextP, name);
            if (clientP != NULL)
            {
                // we reset this registration
                lwm2m_free(clientP->name);
                if (clientP->msisdn != NULL) lwm2m_free(clientP->msisdn);
                if (clientP->altPath != NULL) lwm2m_free(clientP->altPath);
                prv_freeClientObjectList(clientP->objectList);
                clientP->objectList = NULL;
            }
            else
            {
                clientP = (lwm2m_client_t *)lwm2m_malloc(sizeof(lwm2m_client_t));
                if (clientP == NULL)
                {
                    lwm2m_free(name);
                    lwm2m_free(altPath);
                    if (msisdn != NULL) lwm2m_free(msisdn);
                    prv_freeClientObjectList(objects);
                    return COAP_500_INTERNAL_SERVER_ERROR;
                }
                memset(clientP, 0, sizeof(lwm2m_client_t));
                clientP->internalID = lwm2m_list_newId((lwm2m_list_t *)contextP->clientList);
                contextP->clientList = (lwm2m_client_t *)LWM2M_LIST_ADD(contextP->clientList, clientP);
            }
            clientP->name = name;
            clientP->binding = binding;
            clientP->msisdn = msisdn;
            clientP->altPath = altPath;
            clientP->supportJSON = supportJSON;
            clientP->lifetime = lifetime;
            clientP->endOfLife = tv_sec + lifetime;
            clientP->objectList = objects;
            clientP->sessionH = fromSessionH;

            if (prv_getLocationString(clientP->internalID, location) == 0)
            {
                registration_freeClient(clientP);
                return COAP_500_INTERNAL_SERVER_ERROR;
            }
            if (coap_set_header_location_path(response, location) == 0)
            {
                registration_freeClient(clientP);
                return COAP_500_INTERNAL_SERVER_ERROR;
            }

            if (contextP->monitorCallback != NULL)
            {
                contextP->monitorCallback(clientP->internalID, NULL, COAP_201_CREATED, LWM2M_CONTENT_TEXT, NULL, 0, contextP->monitorUserData);
            }
            result = COAP_201_CREATED;
            break;

        case LWM2M_URI_FLAG_OBJECT_ID:
            clientP = (lwm2m_client_t *)lwm2m_list_find((lwm2m_list_t *)contextP->clientList, uriP->objectId);
            if (clientP == NULL) return COAP_404_NOT_FOUND;

            // Endpoint client name MUST NOT be present
            if (name != NULL)
            {
                lwm2m_free(name);
                if (msisdn != NULL) lwm2m_free(msisdn);
                return COAP_400_BAD_REQUEST;
            }

            if (binding != BINDING_UNKNOWN)
            {
                clientP->binding = binding;
            }
            if (msisdn != NULL)
            {
                if (clientP->msisdn != NULL) lwm2m_free(clientP->msisdn);
                clientP->msisdn = msisdn;
            }
            if (lifetime != 0)
            {
                clientP->lifetime = lifetime;
            }
            // client IP address, port or MSISDN may have changed
            clientP->sessionH = fromSessionH;

            if (objects != NULL)
            {
                lwm2m_observation_t * observationP;

                // remove observations on object/instance no longer existing
                observationP = clientP->observationList;
                while (observationP != NULL)
                {
                    lwm2m_client_object_t * objP;
                    lwm2m_observation_t * nextP;

                    nextP = observationP->next;

                    objP = (lwm2m_client_object_t *)lwm2m_list_find((lwm2m_list_t *)objects, observationP->uri.objectId);
                    if (objP == NULL)
                    {
                        observationP->callback(clientP->internalID,
                                               &observationP->uri,
                                               COAP_202_DELETED,
                                               LWM2M_CONTENT_TEXT, NULL, 0,
                                               observationP->userData);
                        observe_remove(observationP);
                    }
                    else
                    {
                        if ((observationP->uri.flag & LWM2M_URI_FLAG_INSTANCE_ID) != 0)
                        {
                            if (lwm2m_list_find((lwm2m_list_t *)objP->instanceList, observationP->uri.instanceId) == NULL)
                            {
                                observationP->callback(clientP->internalID,
                                                       &observationP->uri,
                                                       COAP_202_DELETED,
                                                       LWM2M_CONTENT_TEXT, NULL, 0,
                                                       observationP->userData);
                                observe_remove(observationP);
                            }
                        }
                    }

                    observationP = nextP;
                }

                prv_freeClientObjectList(clientP->objectList);
                clientP->objectList = objects;
            }

            clientP->endOfLife = tv_sec + clientP->lifetime;

            if (contextP->monitorCallback != NULL)
            {
                contextP->monitorCallback(clientP->internalID, NULL, COAP_204_CHANGED, LWM2M_CONTENT_TEXT, NULL, 0, contextP->monitorUserData);
            }
            result = COAP_204_CHANGED;
            break;

            default:
                return COAP_400_BAD_REQUEST;
        }
    }
    break;

    case COAP_DELETE:
    {
        lwm2m_client_t * clientP;

        if ((uriP->flag & LWM2M_URI_MASK_ID) != LWM2M_URI_FLAG_OBJECT_ID) return COAP_400_BAD_REQUEST;

        contextP->clientList = (lwm2m_client_t *)LWM2M_LIST_RM(contextP->clientList, uriP->objectId, &clientP);
        if (clientP == NULL) return COAP_400_BAD_REQUEST;
        if (contextP->monitorCallback != NULL)
        {
            contextP->monitorCallback(clientP->internalID, NULL, COAP_202_DELETED, LWM2M_CONTENT_TEXT, NULL, 0, contextP->monitorUserData);
        }
        registration_freeClient(clientP);
        result = COAP_202_DELETED;
    }
    break;

    default:
        return COAP_400_BAD_REQUEST;
    }

    return result;
}

void lwm2m_set_monitoring_callback(lwm2m_context_t * contextP,
                                   lwm2m_result_callback_t callback,
                                   void * userData)
{
    LOG("Entering");
    contextP->monitorCallback = callback;
    contextP->monitorUserData = userData;
}
#endif

extern uint8_t gCtiotCoapAckTimeout; 

static uint32_t ctiot_getCoapMaxTransmitWaitTime(void)//for ctlwm2m
{
    return ((gCtiotCoapAckTimeout * ( (1 << (COAP_MAX_RETRANSMIT + 1) ) - 1) * COAP_ACK_RANDOM_FACTOR));
}

// for each server update the registration if needed
// for each client check if the registration expired
void registration_step(lwm2m_context_t * contextP,
                       time_t currentTime,
                       time_t * timeoutP)
{
#ifdef LWM2M_CLIENT_MODE
    lwm2m_server_t * targetP = contextP->serverList;

    LOG_ARG("State: %s", STR_STATE(contextP->state));

    targetP = contextP->serverList;
    while (targetP != NULL)
    {
        switch (targetP->status)
        {
        case STATE_REGISTERED:
        {
            if(contextP->noHeartBeat == 1)
                break;
            time_t nextUpdate;
            int interval;

            nextUpdate = targetP->lifetime;
            if(contextP->contextType == 1){
                #ifndef FEATURE_REF_AT_ENABLE
                if (ctiot_getCoapMaxTransmitWaitTime() < nextUpdate)
                {
                    nextUpdate -= ctiot_getCoapMaxTransmitWaitTime();
                }
                else
                {
                    nextUpdate = nextUpdate >> 1;
                }
                #else
                nextUpdate = (nextUpdate * 9) / 10;
                #endif
          }else{
                if (COAP_MAX_TRANSMIT_WAIT < nextUpdate)
                {
                    nextUpdate -= COAP_MAX_TRANSMIT_WAIT;
                }
                else
                {
                    nextUpdate = nextUpdate >> 1;
                }
            }

            interval = targetP->registration + nextUpdate - currentTime;
            if (0 >= interval)
            {
                ECOMM_TRACE(UNILOG_LWM2M, registration_step_1, P_INFO, 3, "time's up to update! lastupdatetime:%d,nextUpdate:%d,currentTime:%d",targetP->registration,nextUpdate,currentTime);
                LOG("Updating registration");
				//kt add
				contextP->updateMode = LWM2M_OBJECT_UPDATE;
                prv_updateRegistration(contextP, targetP, false);
            }
            else if (interval < *timeoutP)
            {
                *timeoutP = interval;
            }
        }
        break;

        case STATE_REG_UPDATE_NEEDED:
			ECOMM_TRACE(UNILOG_LWM2M, registration_step_2, P_INFO, 0,"update needed");
            prv_updateRegistration(contextP, targetP, false);
            break;

        case STATE_REG_FULL_UPDATE_NEEDED:
			ECOMM_TRACE(UNILOG_LWM2M, registration_step_3, P_INFO, 0,"full update");
            prv_updateRegistration(contextP, targetP, true);
            break;

        case STATE_REG_FAILED:
            if (targetP->sessionH != NULL)
            {
                //EC add begin
                if (contextP->closeConnectionCallback) {
                    contextP->closeConnectionCallback(targetP->sessionH, contextP->userData);
                } else {
                    lwm2m_close_connection(targetP->sessionH, contextP->userData);
                }
                //EC add end
                targetP->sessionH = NULL;
            }
            break;

        default:
            break;
        }
        targetP = targetP->next;
    }

#endif
#ifdef LWM2M_SERVER_MODE
    lwm2m_client_t * clientP;

    LOG("Entering");
    // monitor clients lifetime
    clientP = contextP->clientList;
    while (clientP != NULL)
    {
        lwm2m_client_t * nextP = clientP->next;

        if (clientP->endOfLife <= currentTime)
        {
            contextP->clientList = (lwm2m_client_t *)LWM2M_LIST_RM(contextP->clientList, clientP->internalID, NULL);
            if (contextP->monitorCallback != NULL)
            {
                contextP->monitorCallback(clientP->internalID, NULL, COAP_202_DELETED, LWM2M_CONTENT_TEXT, NULL, 0, contextP->monitorUserData);
            }
            registration_freeClient(clientP);
        }
        else
        {
            time_t interval;

            interval = clientP->endOfLife - currentTime;

            if (*timeoutP > interval)
            {
                *timeoutP = interval;
            }
        }
        clientP = nextP;
    }
#endif

}

