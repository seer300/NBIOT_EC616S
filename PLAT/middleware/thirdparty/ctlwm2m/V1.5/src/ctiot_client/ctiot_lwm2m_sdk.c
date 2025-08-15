#include "objects/lwm2mclient.h"
#include "liblwm2m.h"
#include "internals.h"
#include "ctiot_lwm2m_sdk.h"
#include <errno.h>
#include "ctiot_lwm2m_internals.h"
#include "ctiot_NV_data.h"
#include "ctiot_aep.h"

//static uint8_t gCtiotCoapAckTimeout = COAP_RESPONSE_TIMEOUT;
extern uint8_t gCtiotCoapAckTimeout; 

static ctlwm2m_event_handler_t ctevent_handler = NULL;
static ctlwm2m_at_handler_t at_handler = NULL;


int resource_value_changed(char* uri)
{
    int result = 0;
    lwm2m_uri_t uriT;
    size_t uri_len;
    ctiot_funcv1_context_t* pContext;

    pContext = ctiot_funcv1_get_context();

    uri_len = strlen(uri);
    result = lwm2m_stringToUri(uri,uri_len,&uriT);

    lwm2m_resource_value_changed(pContext->lwm2mContext,&uriT);
    return result;
}


void ctiot_funcv1_update_bootflag(ctiot_funcv1_context_t* pContext,int bootFlag)
{
    pContext->bootFlag = (ctiot_funcv1_boot_flag_e)bootFlag;
    lwm2m_printf("boot_flag:%d\r\n",bootFlag);
}

int prv_extend_query_len(void)
{
    int length =0;
    ctiot_funcv1_context_t* pContext;

    pContext = ctiot_funcv1_get_context();
    if( pContext == NULL )
        return 0;

    length += strlen("&imsi=");
    length += strlen(pContext->chipInfo->cImsi);
    length += strlen("&iccid=");
    length += strlen(pContext->chipInfo->cIccid);
    length += strlen("&sv=");
    length += strlen(pContext->chipInfo->cSoftVersion);
    length += strlen("&chip=");
    length += strlen(pContext->chipInfo->cChipType);
    length += strlen("&module=");
    length += strlen(pContext->chipInfo->cModule);
    length += strlen("&rsrp=");
    length += 3;
    length += strlen("&sinr=");
    length += 3;
    length += strlen("&txpower=");
    length += 4;
    length += strlen("&cellid=");
    length += 9;

    if(pContext->chipInfo->cApn[0] )
    {
        length += strlen("&apn=");
        length += strlen(pContext->chipInfo->cApn);
    }
    return length;
}


char* prv_extend_query(int querylen)
{
    ctiot_funcv1_context_t* pContext;
    char* extend_query;

    extend_query=ct_lwm2m_malloc(querylen+1);
    if(extend_query == NULL)
        return NULL;

    pContext = ctiot_funcv1_get_context();

    memset(extend_query,0,querylen+1);
    sprintf(extend_query,"&apn=%s&imsi=%s&iccid=%s&sv=%s&chip=%s&module=%s&rsrp=%d&sinr=%d&txpower=%d&cellid=%d",pContext->chipInfo->cApn,
        pContext->chipInfo->cImsi, pContext->chipInfo->cIccid, pContext->chipInfo->cSoftVersion, pContext->chipInfo->cChipType, 
        pContext->chipInfo->cModule, pContext->chipInfo->cRsrp, pContext->chipInfo->cSinr, pContext->chipInfo->cTxpower, pContext->chipInfo->cCellID);
    return extend_query;
}


static ctiot_funcv1_send_format_e pre_get_send_format_type(lwm2m_media_type_t format)
{
    ctiot_funcv1_send_format_e result = DATA_FORMAT_TEXT;
    switch (format)
    {
        case LWM2M_CONTENT_OPAQUE:
        {
            result = DATA_FORMAT_OPAQUE;
            break;
        }
        case LWM2M_CONTENT_TLV:
        {
            result = DATA_FORMAT_TLV;
            break;
        }
        case LWM2M_CONTENT_JSON:
        {
            result = DATA_FORMAT_JSON;
            break;
        }
        case LWM2M_CONTENT_LINK:
        {
            result = DATA_FORMAT_LINK;
            break;
        }
        default:
        {
            break;
        }
    }
    return result;
}




char* prv_at_encode(uint8_t* data,int datalen)
{
    int bufferlen=datalen*2;
    char* buffer=ct_lwm2m_malloc(bufferlen+1);
    if(buffer==NULL)
        return NULL;
    memset(buffer,0,bufferlen+1);
    int i=0;
    while(i<datalen)
    {
        uint8_t tmpValue=data[i]>>4;
        if(tmpValue<10)
        {
            buffer[2*i]=tmpValue+'0';
        }
        else
        {
            buffer[2*i]=tmpValue+'A'-10;
        }
        tmpValue=data[i] & 0x0f;
        if(tmpValue<10)
        {
            buffer[2*i+1]=tmpValue+'0';
        }
        else
        {
            buffer[2*i+1]=tmpValue+'A'-10;
        }
        i++;
    }
    return buffer;
}



ctiot_funcv1_chip_info* ctiot_funcv1_get_chip_instance()
{
    static ctiot_funcv1_chip_info instance = {0};
    instance.cChipType = AEP_CHIP_TYPE;
    instance.cSoftVersion = AEP_SOFT_VERSION;
    instance.cModule = AEP_MODULE;
    return &instance;
}

ctiot_funcv1_context_t* ctiot_funcv1_get_context()
{
    static ctiot_funcv1_context_t context_instance={0};
    if(context_instance.chipInfo == NULL){
        context_instance.chipInfo = ctiot_funcv1_get_chip_instance();
    }
    return &context_instance;
}

int ctiot_funcv1_location_path_validation(char *location)
{
   char * path= "/rd/" ;
   
   lwm2m_printf("ctiot_location_path_validation,location=%s\r\n", location );
   ECOMM_STRING(UNILOG_CTLWM2M, ctiot_funcv1_location_path_validation_0, P_INFO, "ctiot_location_path_validation,location=%s", (const uint8_t *)location);

   if(location != NULL && memcmp(location, path ,4 )== 0 && strlen (location)> 4)
     return CTIOT_NB_SUCCESS ;
   else 
     return CTIOT_EB_OTHER ;   
}

void ctiot_setCoapAckTimeout(ctiot_funcv1_signal_level_e celevel)
{
    switch (celevel)
    {
        case SIGNAL_LEVEL_0://Coverage Enhancement level 0
        {
            gCtiotCoapAckTimeout = 2;
            break;
        }
        case SIGNAL_LEVEL_1: //Coverage Enhancement level 1
        {
            gCtiotCoapAckTimeout = 6;
            break;
        }
        case SIGNAL_LEVEL_2: //Coverage Enhancement level 2
        {
            gCtiotCoapAckTimeout = 10;
            break;
        }
        default:
        {
            gCtiotCoapAckTimeout = 4;
            break;
        }
    }
    return;
}

uint16_t ctiot_funcv1_set_boot_flag(ctiot_funcv1_context_t* pTContext, uint8_t bootFlag)
{
    ctiot_funcv1_context_t* pContext=pTContext;
    uint16_t result=CTIOT_NB_SUCCESS;

    if(pContext==NULL)
    {
        pContext=ctiot_funcv1_get_context();
    }
    if(pContext == NULL)
    {
        result=CTIOT_EB_OTHER;
        goto exit;
    }

    if(bootFlag >= BOOT_FLAG_MAX_VALUE)
    {
        result = CTIOT_EB_PARAMETER_VALUE_ERROR;
        goto exit;
    }
    pContext->bootFlag = (ctiot_funcv1_boot_flag_e)bootFlag;

    if(bootFlag == BOOT_FOTA_REBOOT){
        pContext->loginStatus = UE_NOT_LOGINED;
    }

    c2f_encode_context(pContext);
exit:
    return result;

}


void prv_set_uri_option(coap_packet_t* messageP,lwm2m_uri_t* uriP)
{
    int result;
    char stringID1[LWM2M_STRING_ID_MAX_LEN];
    result=utils_intToText(uriP->objectId, (uint8_t*)stringID1, LWM2M_STRING_ID_MAX_LEN);
    stringID1[result] = 0;
    coap_set_header_uri_path_segment(messageP, stringID1);
    if (LWM2M_URI_IS_SET_INSTANCE(uriP))
    {
        result = utils_intToText(uriP->instanceId, (uint8_t*)stringID1, LWM2M_STRING_ID_MAX_LEN);
        stringID1[result] = 0;
        coap_set_header_uri_path_segment(messageP, stringID1);
    }
    else
    {
        if (LWM2M_URI_IS_SET_RESOURCE(uriP))
        {
            coap_set_header_uri_path_segment(messageP, NULL);
        }
    }
    if (LWM2M_URI_IS_SET_RESOURCE(uriP))
    {
        result = utils_intToText(uriP->resourceId, (uint8_t*)stringID1, LWM2M_STRING_ID_MAX_LEN);
        stringID1[result] = 0;
        coap_set_header_uri_path_segment(messageP, stringID1);
    }
}

void ctiot_funcv1_register_event_handler(ctlwm2m_event_handler_t callback)
{
    ctevent_handler = callback;
}

void ctiot_funcv1_notify_event(module_type_t type, int code, const char* arg, int arg_len)
{
    if(ctevent_handler != NULL)
        ctevent_handler(type, code, arg, arg_len);
}

void ctiot_funcv1_register_at_handler(ctlwm2m_at_handler_t callback)
{
    at_handler = callback;
}

void ctiot_funcv1_notify_at(uint32_t reqhandle, char* msg)
{
    if(at_handler != NULL)
        at_handler(reqhandle,msg);
}

void ctiot_recvlist_slp_set(bool slp_enable)
{
    static uint8_t recvlist_slp = 0xff;
    uint8_t count;
    slpManSlpState_t state;
    slpManRet_t ret = RET_UNKNOW_FALSE;

    if(recvlist_slp == 0xff)
    {
        ret = slpManApplyPlatVoteHandle("CT_RECV", &recvlist_slp);
    
        OsaCheck(ret == RET_TRUE, ret, recvlist_slp, 0);
    }

    if(slp_enable)          
    {
        if(RET_TRUE == slpManCheckVoteState(recvlist_slp, &state, &count))
        {
            for(;count > 0; count -- )
            {
                slpManPlatVoteEnableSleep(recvlist_slp, SLP_SLP2_STATE);
            }
        }
    }
    else
    {
        if(RET_TRUE == slpManCheckVoteState(recvlist_slp, &state, &count))
        {
            slpManPlatVoteDisableSleep(recvlist_slp, SLP_SLP2_STATE);
        }
    }

}


//kt add
//********************************param ****************************/
//uint16_t* datalen : the all lenth of buff_data,rang: <= 2560 
//uint8_t* buff_num : the number of buff_data,rang: <= 8
//************************************************************/
void MG_get_buff_info(ctiot_funcv1_context_t* pTContext,uint16_t* datalen,uint8_t* buff_num)
{
	uint16_t bufflen = 0;
	uint8_t i = 0;
	while(i<8)
	{
		if(pTContext->data_buff[i] > 0)
		{
			bufflen += pTContext->data_buff[i];
			i++;
		}
		else
		{
			break;
		}		
	}
	*datalen = bufflen;
	*buff_num = i;
}

void ctiot_funcv1_notify_nb_info(CTIOT_NB_ERRORS errInfo,ctiot_funcv1_at_to_mcu_type_e infoType,void* params,uint16_t paramLen )
{

    uint8_t* at_str=NULL;
    uint16_t len = 0;
    ctiot_funcv1_context_t* pContext;
    pContext = ctiot_funcv1_get_context();
    switch(infoType)
    {

        case AT_TO_MCU_RECEIVE:
        {
            char* tmpbuf;
#if (defined(FEATURE_REF_AT_ENABLE)) || ( defined(FEATURE_BC260Y_AT_ENABLE))
            //pContext->recvdataList->recv_msg_num += 1;
			pContext->data_received ++;

            if (pContext->nnmiFlag == 1)
            {
                len = strlen("+NNMI: ") + paramLen*2 + 6;//6 is for len
                tmpbuf = prv_at_encode(params, paramLen);
                if(tmpbuf!=NULL)
                {
                    at_str = ct_lwm2m_malloc(len);
                    memset(at_str,0,len);
                    if(at_str!=NULL)
                    {
                        sprintf((char *)at_str,"+NNMI: %d,%s", paramLen, tmpbuf);
                    }
                    ct_lwm2m_free(tmpbuf);
                }
                //ECOMM_STRING(UNILOG_CTLWM2M, ctiot_funcv1_notify_nb_info_0_0, P_INFO, "pContext->nnmiFlag == 1,show=%s",at_str);
            }
            else if (pContext->nnmiFlag == 2 || pContext->nnmiFlag == 0)
            {
                ECOMM_TRACE(UNILOG_CTLWM2M, ctiot_funcv1_notify_nb_info_0_1, P_INFO, 0, "add data to recv list can't sleep now");
				#if (defined(FEATURE_BC260Y_AT_ENABLE) || defined(FEATURE_SLM130F_BC28F_ENABLE))	
				 ctiot_recvlist_slp_set(TRUE);
				#else
				ctiot_recvlist_slp_set(FALSE);//recv data in list can't slp2
				#endif
				
				uint8_t num = 0;
				uint16_t bufflen = 0;
				MG_get_buff_info(pContext,&bufflen,&num);
				
				/******kt change bug for bc260y 2022-9-15********start****/
				#if (defined(FEATURE_BC260Y_AT_ENABLE) || defined(FEATURE_SLM130F_BC28F_ENABLE))	
				if(num >= CTIOT_MAX_QUEUE_SIZE || (bufflen + paramLen) > 2560)			
				{
					//******kt change bug for bc260y 2022-10-8********start****/
					pContext->data_dropped ++;
					//******kt change bug for bc260y 2022-10-8********end****/
					at_str = (uint8_t*)ct_lwm2m_strdup("+NNMI: \"recv\",buff full");
				}
				else
				{		
					if(pContext->nnmiFlag == 2)
					{					
						at_str = (uint8_t*)ct_lwm2m_strdup("+NNMI");   
					}
					
					#if (!defined(FEATURE_BC260Y_AT_ENABLE) && !defined(FEATURE_SLM130F_BC28F_ENABLE))
					// add recv data to list here
					ctiot_funcv1_recvdata_list* recvDataListNode;
					recvDataListNode = ct_lwm2m_malloc(sizeof(ctiot_funcv1_recvdata_list));
					if(paramLen > 0){
						recvDataListNode->recvdata = ct_lwm2m_malloc(paramLen);
						memcpy(recvDataListNode->recvdata,params,paramLen);
					}else{
						recvDataListNode->recvdata = NULL;
					}
					recvDataListNode->recvdataLen = paramLen;
					ctiot_funcv1_recvdata_list *nodePtrDel = NULL;
					uint16_t ret = ctiot_funcv1_coap_queue_add(pContext->recvdataList, (ctiot_funcv1_list_t *)recvDataListNode, &nodePtrDel);
					if(ret != CTIOT_NB_SUCCESS){
						ECOMM_TRACE(UNILOG_CTLWM2M, ctiot_funcv1_notify_nb_info_0, P_INFO, 0, "add recvdataList sth wrong drop it");
						ct_lwm2m_free(recvDataListNode->recvdata);
						ct_lwm2m_free(recvDataListNode);
					}

					if(nodePtrDel != NULL){
						ECOMM_TRACE(UNILOG_CTLWM2M, ctiot_funcv1_notify_nb_info_1, P_INFO, 0, "recvdataList overflow drop the earliest node");
						ct_lwm2m_free(nodePtrDel->recvdata);
						ct_lwm2m_free(nodePtrDel);
					}
					#endif	


					MG_file_write(MG_NVM_FILE_NAME,params, paramLen, bufflen);
					pContext->data_buff[num] = paramLen;					
		
			   }
#else
				if(pContext->nnmiFlag == 2)
				{					
					at_str = (uint8_t*)ct_lwm2m_strdup("+NNMI");   
				}
				
				// add recv data to list here
				ctiot_funcv1_recvdata_list* recvDataListNode;
				recvDataListNode = ct_lwm2m_malloc(sizeof(ctiot_funcv1_recvdata_list));
				if(paramLen > 0){
					recvDataListNode->recvdata = ct_lwm2m_malloc(paramLen);
					memcpy(recvDataListNode->recvdata,params,paramLen);
				}else{
					recvDataListNode->recvdata = NULL;
				}
				recvDataListNode->recvdataLen = paramLen;
				ctiot_funcv1_recvdata_list *nodePtrDel = NULL;
				uint16_t ret = ctiot_funcv1_coap_queue_add(pContext->recvdataList, (ctiot_funcv1_list_t *)recvDataListNode, &nodePtrDel);
				if(ret != CTIOT_NB_SUCCESS){
					ECOMM_TRACE(UNILOG_CTLWM2M, ctiot_funcv1_notify_nb_info_0, P_INFO, 0, "add recvdataList sth wrong drop it");
					ct_lwm2m_free(recvDataListNode->recvdata);
					ct_lwm2m_free(recvDataListNode);
				}
				
				if(nodePtrDel != NULL){
					ECOMM_TRACE(UNILOG_CTLWM2M, ctiot_funcv1_notify_nb_info_1, P_INFO, 0, "recvdataList overflow drop the earliest node");
					ct_lwm2m_free(nodePtrDel->recvdata);
					ct_lwm2m_free(nodePtrDel);
				}
	#endif	
/******kt change bug for bc260y 2022-9-15********end****/
	
            }
    		//**********kongtao add for bc28-f at 2022-11-22 *****start*******
			#if (defined(FEATURE_BC260Y_AT_ENABLE) || defined(FEATURE_SLM130F_BC28F_ENABLE)	)			
			if(pContext->data_received > 65530)
			{
				pContext->data_received = 1;
			}
			if(pContext->data_dropped > 65530)
			{
				pContext->data_dropped = 1;
			}
			c2f_encode_params(pContext);
			#endif
			//**********kongtao add for bc28-f at 2022-11-22 *****send*******
#else
            // just display EC indicaton recv msg here
            pContext->recvdataList->recv_msg_num += 1;
            if (pContext->nnmiFlag == 1)
            {
#ifdef FEATURE_BC26_AT_ENABLE
                
                len = strlen("+QLWDATARECV: 19,1,0,")+paramLen*2+6;
                tmpbuf=prv_at_encode(params, paramLen);
                lwm2m_printf("at:%s\r\n",tmpbuf);
                if(tmpbuf!=NULL)
                {
                    at_str=ct_lwm2m_malloc(len);
                    memset(at_str,0,len);
                    if(at_str!=NULL)
                    {
                        sprintf((char *)at_str,"+QLWDATARECV: 19,1,0,%d,%s",paramLen,tmpbuf);
                    }
                    ct_lwm2m_free(tmpbuf);
                }

#else
                len = strlen("+CTM2MRECV: ")+paramLen*2+6;
                tmpbuf=prv_at_encode(params, paramLen);
                lwm2m_printf("at:%s\r\n",tmpbuf);
                if(tmpbuf!=NULL)
                {
                    at_str=ct_lwm2m_malloc(len);
                    memset(at_str,0,len);
                    if(at_str!=NULL)
                    {
                        sprintf((char *)at_str,"+CTM2MRECV: %s",tmpbuf);
                    }
                    ct_lwm2m_free(tmpbuf);
                }
#endif                
            }
            else if (pContext->nnmiFlag == 2 || pContext->nnmiFlag == 0)
            {
                ECOMM_TRACE(UNILOG_CTLWM2M, ctiot_funcv1_notify_nb_info_2_1, P_INFO, 0, "add data to recv list can't sleep now");
                ctiot_recvlist_slp_set(FALSE);//recv data in list can't slp2
                if(pContext->nnmiFlag == 2){
                    at_str = (uint8_t*)ct_lwm2m_strdup("+CTM2MRECV");
                }
                // add recv data to list here
                ctiot_funcv1_recvdata_list* recvDataListNode;
                recvDataListNode = ct_lwm2m_malloc(sizeof(ctiot_funcv1_recvdata_list));
                if(paramLen > 0){
                    recvDataListNode->recvdata = ct_lwm2m_malloc(paramLen);
                    memcpy(recvDataListNode->recvdata,params,paramLen);
                }else{
                    recvDataListNode->recvdata = NULL;
                }
                recvDataListNode->recvdataLen = paramLen;
                ctiot_funcv1_recvdata_list *nodePtrDel = NULL;
                uint16_t ret = ctiot_funcv1_coap_queue_add(pContext->recvdataList, (ctiot_funcv1_list_t *)recvDataListNode, &nodePtrDel);
                if(ret != CTIOT_NB_SUCCESS){
                    ECOMM_TRACE(UNILOG_CTLWM2M, ctiot_funcv1_notify_nb_info_2_2, P_INFO, 0, "add recvdataList sth wrong drop it");
                    ct_lwm2m_free(recvDataListNode->recvdata);
                    ct_lwm2m_free(recvDataListNode);
                }
                if(nodePtrDel != NULL){
                    ECOMM_TRACE(UNILOG_CTLWM2M, ctiot_funcv1_notify_nb_info_2_3, P_INFO, 0, "recvdataList overflow drop the earliest node");
                    ct_lwm2m_free(nodePtrDel->recvdata);
                    ct_lwm2m_free(nodePtrDel);
                }
            }
             
#endif
            ctiot_funcv1_notify_event(MODULE_COMM, RECV_DATA_MSG, (const void*)at_str, len);
            break;
        }

        case AT_TO_MCU_STATUS:
        {
// modify by hefuyou 20220923 for ack status
#ifdef  FEATURE_REF_AT_ENABLE
	//**********kongtao add for bc28-f at 2022-11-22 *****start*******
	#ifdef FEATURE_SLM130F_BC28F_ENABLE
			ctiot_funcv1_status_t* pTmpStatus=(ctiot_funcv1_status_t*)params;
			uint16_t len=40;
			if(pTmpStatus->extraInfo != NULL)
			{
				if(pTmpStatus->extraInfoLen==0)
					len += pTmpStatus->extraInfoLen+1;
				else
					len += 6;//uint16_t msgid 最大值65536
			}
			at_str=ct_lwm2m_malloc(len);
			memset(at_str,0,len);
			if(at_str!=NULL)
			{
				if(pTmpStatus->extraInfo != NULL)
				{
					if(strncasecmp((const CHAR*)pTmpStatus->baseInfo, "send,32",strlen(pTmpStatus->baseInfo)) == 0)
					{
						memcpy(at_str,"+QLWULDATASTATUS:2",strlen("+QLWULDATASTATUS:2"));
					}
					else if(strncasecmp((const CHAR*)pTmpStatus->baseInfo, "send,0",strlen(pTmpStatus->baseInfo)) == 0)
					{
						memcpy(at_str,"+QLWULDATASTATUS:4",strlen("+QLWULDATASTATUS:4"));
					}
					else if(strncasecmp((const CHAR*)pTmpStatus->baseInfo, "send,1",strlen(pTmpStatus->baseInfo)) == 0)
					{
						memcpy(at_str,"+QLWULDATASTATUS:3",strlen("+QLWULDATASTATUS:3"));
					}
				}
			}

	#else
			ctiot_funcv1_status_t* pTmpStatus=(ctiot_funcv1_status_t*)params;
			uint16_t len=40;
			if(pTmpStatus->extraInfo != NULL)
			{
				if(pTmpStatus->extraInfoLen==0)
					len += pTmpStatus->extraInfoLen+1;
				else
					len += 6;//uint16_t msgid 最大值65536
			}
			at_str=ct_lwm2m_malloc(len);
			memset(at_str,0,len);
			if(at_str!=NULL)
			{	
				if(pTmpStatus->extraInfo==NULL)
				{
					sprintf((char *)at_str,"+NSMI: %s",pTmpStatus->baseInfo);
				}
				else
				{
					if(pTmpStatus->extraInfoLen!=0)
					{
						sprintf((char *)at_str,"+NSMI: %s,%s",pTmpStatus->baseInfo,(char*)pTmpStatus->extraInfo);
					}
					else
					{
						uint16_t* tmpvalue=(uint16_t*)(pTmpStatus->extraInfo);
						sprintf((char *)at_str,"+NSMI: %s,%u",pTmpStatus->baseInfo,*tmpvalue);
					}
				}
			}
	#endif
	//**********kongtao add for bc28-f at 2022-11-22 *****send*******
			
#else
// modify end
            ctiot_funcv1_status_t* pTmpStatus=(ctiot_funcv1_status_t*)params;
            uint16_t len=40;
            if(pTmpStatus->extraInfo != NULL)
            {
                if(pTmpStatus->extraInfoLen==0)
                    len += pTmpStatus->extraInfoLen+1;
                else
                    len += 6;//uint16_t msgid 最大值65536
            }
            at_str=ct_lwm2m_malloc(len);
            memset(at_str,0,len);
#ifdef FEATURE_BC26_AT_ENABLE
            if(at_str!=NULL)
            {
                if(pTmpStatus->extraInfo==NULL)
                {
                  //  sprintf((char *)at_str,"+CTM2M3: %s",pTmpStatus->baseInfo);

                    if(strncasecmp((const CHAR*)pTmpStatus->baseInfo, "reg", 3) == 0)
                        {
//******kt change bug for bc260y 2022-10-26********start****/							
#ifdef FEATURE_BC260Y_AT_ENABLE
							if(strncasecmp((const CHAR*)pTmpStatus->baseInfo, "reg,0", strlen(pTmpStatus->baseInfo)) == 0)
                            { 
                                memcpy(at_str,"+QLWEVTIND: 0",strlen("+QLWEVTIND: 0"));                              
                             }
                            else if(strcmp((const CHAR*)pTmpStatus->baseInfo, "reg,13") == 0)
                           {
								memcpy(at_str,"+QLWEVTIND: 1",strlen("+QLWEVTIND: 1"));
                            }							
							else if(strcmp((const CHAR*)pTmpStatus->baseInfo, "reg,1") == 0)
							{
								memcpy(at_str,"+QLWEVTIND: 1",strlen("+QLWEVTIND: 1"));
							}
#else
                             if(strncasecmp((const CHAR*)pTmpStatus->baseInfo, "reg,0", strlen(pTmpStatus->baseInfo)) == 0)
                            { 
                                memcpy(at_str,"CONNECT OK",strlen("CONNECT OK"));                               
                             }
                            else if(strcmp((const CHAR*)pTmpStatus->baseInfo, "reg,13") == 0)
                           {
                                memcpy(at_str,"CONNECT FAIL",strlen("CONNECT FAIL"));
                            }
#endif
//******kt change bug for bc260y 2022-10-8********end****/							
                        }
                       else if(strncasecmp((const CHAR*)pTmpStatus->baseInfo, "dereg", 5) == 0)
                        {
                            if(strncasecmp((const CHAR*)pTmpStatus->baseInfo, "dereg,0", strlen(pTmpStatus->baseInfo)) == 0)
                            {                                
                                memcpy(at_str,"CLOSE OK",strlen("CLOSE OK"));
                             }
                            else
                           {
                                memcpy(at_str,"CLOSE FAIL",strlen("CLOSE FAIL"));
                            }
                        }
//******kt change bug for bc260y 2022-10-26********start****/                           
#ifdef FEATURE_BC260Y_AT_ENABLE
						/*else if(strncasecmp((const CHAR*)pTmpStatus->baseInfo, "update", 6) == 0)
                        {    
                            if(strncasecmp((const CHAR*)pTmpStatus->baseInfo, "update,0", strlen(pTmpStatus->baseInfo)) == 0)
                            {                          
                                memcpy(at_str,"+QLWEVTIND: 2",strlen("+QLWEVTIND: 2"));
                             }
                            else
                           {
                                memcpy(at_str,"+QLWEVTIND: 1",strlen("+QLWEVTIND: 1"));
                            }					
                        }*/
						else if(strncasecmp((const CHAR*)pTmpStatus->baseInfo, "obsrv", 5) == 0)
						{
							if(strncasecmp((const CHAR*)pTmpStatus->baseInfo, "obsrv,0", strlen(pTmpStatus->baseInfo)) == 0)
							{								            
								memcpy(at_str,"+QLWEVTIND: 3\r\n\nOK",strlen("+QLWEVTIND: 3\r\n\nOK"));
							
							}
							else if(strncasecmp((const CHAR*)pTmpStatus->baseInfo, "obsrv,2", strlen(pTmpStatus->baseInfo)) == 0)
						   {          
								//memcpy(at_str,"+QLWEVTIND: 0\n\r+QLWEVTIND: 3\n\r",strlen("+QLWEVTIND: 0\n\r+QLWEVTIND: 3\n\r"));							
							}
							else if(strncasecmp((const CHAR*)pTmpStatus->baseInfo, "obsrv,5" , strlen(pTmpStatus->baseInfo)) == 0)
							{
								memcpy(at_str,"+QLWEVTIND: 8",strlen("+QLWEVTIND: 8"));
							}
						}
						else if(strncasecmp((const CHAR*)pTmpStatus->baseInfo, "lwstatus", 8) == 0)
                        {    
                            if(strncasecmp((const CHAR*)pTmpStatus->baseInfo, "lwstatus,29", strlen(pTmpStatus->baseInfo)) == 0)
                            {                          
                                memcpy(at_str,"+QLWEVTIND: 6",strlen("+QLWEVTIND: 6"));
                             }					
                        }
#else
                       else if(strncasecmp((const CHAR*)pTmpStatus->baseInfo, "update", 6) == 0)
                        {
                            if(strncasecmp((const CHAR*)pTmpStatus->baseInfo, "update,0", strlen(pTmpStatus->baseInfo)) == 0)
                            {                                
                                memcpy(at_str,"UPDATE OK",strlen("UPDATE OK"));
                             }
                            else
                           {
                                memcpy(at_str,"UPDATE FAIL",strlen("UPDATE FAIL"));
                            }
                        }                            
                        else if(strncasecmp((const CHAR*)pTmpStatus->baseInfo, "obsrv", 5) == 0)
                        {
                            if(strncasecmp((const CHAR*)pTmpStatus->baseInfo, "obsrv,0", strlen(pTmpStatus->baseInfo)) == 0)
                            {                                
								memcpy(at_str,"+QLWOBSERVE:0,19,1,0",strlen("+QLWOBSERVE:0,19,1,0"));							
							}
							else if(strncasecmp((const CHAR*)pTmpStatus->baseInfo, "obsrv,2", strlen(pTmpStatus->baseInfo)) == 0)
						   {
								memcpy(at_str,"+QLWOBSERVE:0,19,1,0",strlen("+QLWOBSERVE:0,19,1,0"));														
							}
                        }
#endif						
// ******************************  MeiG KT add for BC260Y 2022.10.22  start ******************************						
                }
                else
                {
                    if(pTmpStatus->extraInfoLen!=0)
                    {
                        sprintf((char *)at_str,"+CTM2M: %s,%s",pTmpStatus->baseInfo,(char*)pTmpStatus->extraInfo);
                    }
                    else
                    {

                        // uint16_t* tmpvalue=(uint16_t*)(pTmpStatus->extraInfo);
						// char buf[50] = {0};
						// sprintf(buf,"data:%s\n",(CHAR*)pTmpStatus->baseInfo);
						// user_printf(buf);
                       // sprintf((char *)at_str,"+CTM2M: %s,%u",pTmpStatus->baseInfo,*tmpvalue);
                        if(strncasecmp((const CHAR*)pTmpStatus->baseInfo, "send", 4) == 0)
                        {
                            if(strncasecmp((const CHAR*)pTmpStatus->baseInfo, "send,0", strlen("send,0")) == 0)
                            {  
								memcpy(at_str,"+QLWEVTIND: 4",strlen("+QLWEVTIND: 4"));
                            }
							else if(strncasecmp((const CHAR*)pTmpStatus->baseInfo, "send,32", strlen("send,32")) == 0)
							{
								memcpy(at_str,"+QLWEVTIND: 10",strlen("+QLWEVTIND: 10"));
							}
							else
							{
								memcpy(at_str,"+QLWEVTIND: 5",strlen("+QLWEVTIND: 5"));
							}
                        }
// ******************************  MeiG KT add for BC260Y 2022.10.22  start ******************************
#ifdef FEATURE_BC260Y_AT_ENABLE
						else if(strncasecmp((const CHAR*)pTmpStatus->baseInfo, "update", 6) == 0)
                        {
                            if(strncasecmp((const CHAR*)pTmpStatus->baseInfo, "update,0", strlen(pTmpStatus->baseInfo)) == 0)
                            {                          
                                memcpy(at_str,"+QLWEVTIND: 2",strlen("+QLWEVTIND: 2"));
                             }
                            else
                           {
                                memcpy(at_str,"+QLWEVTIND: 1",strlen("+QLWEVTIND: 1"));
                            }
                        }
#endif						
// ******************************  MeiG KT add for BC260Y 2022.10.22  start ******************************
					
                    }
                }
            }
#else            
            if(at_str!=NULL)
            {
                if(pTmpStatus->extraInfo==NULL)
                {
                    sprintf((char *)at_str,"+CTM2M: %s",pTmpStatus->baseInfo);
                }
                else
                {
                    if(pTmpStatus->extraInfoLen!=0)
                    {
                        sprintf((char *)at_str,"+CTM2M: %s,%s",pTmpStatus->baseInfo,(char*)pTmpStatus->extraInfo);
                    }
                    else
                    {
                        uint16_t* tmpvalue=(uint16_t*)(pTmpStatus->extraInfo);
                        sprintf((char *)at_str,"+CTM2M: %s,%u",pTmpStatus->baseInfo,*tmpvalue);
                    }
                }
            }
#endif
#endif
            break;
        }
        case AT_TO_MCU_COMMAND:
        {
            ctiot_funcv1_object_operation_t* pTmpCommand = (ctiot_funcv1_object_operation_t*) params;
            uint16_t len = strlen("+CTM2MCMD: ") + pTmpCommand->tokenLen * 2 + strlen((const char*)(pTmpCommand->uri)) + 50;
            char* token = prv_at_encode(pTmpCommand->token, pTmpCommand->tokenLen);
            if(pTmpCommand->cmdType == CMD_TYPE_OBSERVE)
            {
                len += 2;
                at_str=ct_lwm2m_malloc(len);
                memset(at_str,0,len);
                sprintf((char *)at_str,"+CTM2MCMD: %d,%d,%s,%s,%d",pTmpCommand->msgId,pTmpCommand->cmdType,token,pTmpCommand->uri,pTmpCommand->observe);
            }
            else if(pTmpCommand->cmdType == CMD_TYPE_READ || pTmpCommand->cmdType == CMD_TYPE_DISCOVER || pTmpCommand->cmdType == CMD_TYPE_DELETE)
            {
                at_str=ct_lwm2m_malloc(len);
                memset(at_str,0,len);
                sprintf((char *)at_str,"+CTM2MCMD: %d,%d,%s,%s",pTmpCommand->msgId,pTmpCommand->cmdType,token,pTmpCommand->uri);
            }
            else if(pTmpCommand->cmdType == CMD_TYPE_WRITE || pTmpCommand->cmdType == CMD_TYPE_WRITE_PARTIAL
                ||pTmpCommand->cmdType == CMD_TYPE_WRITE_ATTRIBUTE ||  pTmpCommand->cmdType ==  CMD_TYPE_EXECUTE
                ||pTmpCommand->cmdType == CMD_TYPE_CREATE)
            {
                ctiot_funcv1_send_format_e dataFormat = pre_get_send_format_type(pTmpCommand->dataFormat );
                if(pTmpCommand->dataLen == 0)
                {
                    len += 4;
                    at_str = ct_lwm2m_malloc(len);
                    sprintf((char *)at_str,"+CTM2MCMD: %d,%d,%s,%s,,",pTmpCommand->msgId,pTmpCommand->cmdType,token,pTmpCommand->uri);
                }
                else
                {
                    len += pTmpCommand->dataLen * 2 + 4;
                    at_str = ct_lwm2m_malloc(len);
                    memset(at_str, 0, len);
                    if(dataFormat == DATA_FORMAT_TLV || dataFormat == DATA_FORMAT_OPAQUE)
                    {
                        char* payload = prv_at_encode(pTmpCommand->data, pTmpCommand->dataLen);
                        sprintf((char *)at_str,"+CTM2MCMD: %d,%d,%s,%s,%d,%s",pTmpCommand->msgId,pTmpCommand->cmdType,token,pTmpCommand->uri,dataFormat,payload);
                        ct_lwm2m_free(payload);
                    }
                    else
                    {
                        char* payload = ct_lwm2m_malloc(pTmpCommand->dataLen + 1);
                        memset(payload, 0x00, pTmpCommand->dataLen + 1);
                        memcpy(payload, pTmpCommand->data, pTmpCommand->dataLen);
                        sprintf((char *)at_str,"+CTM2MCMD: %d,%d,%s,%s,%d,%s",pTmpCommand->msgId,pTmpCommand->cmdType,token,pTmpCommand->uri,dataFormat,payload);
                        ct_lwm2m_free(payload);
                    }
                }
            }
            ct_lwm2m_free(token);
            break;
        }
        case AT_TO_MCU_QUERY_STATUS:
        {
            uint16_t len=strlen("+CTM2MTGETSTATUS: ")+50;
            ctiot_funcv1_query_status_t* pTmpQueryStatus=(ctiot_funcv1_query_status_t*)params;
            if(pTmpQueryStatus->queryType==STATUS_TYPE_COMINFO)//
            {
                len+=strlen((const char *)(pTmpQueryStatus->u.extraInfo.buffer));
            }
            at_str=ct_lwm2m_malloc(len);
            memset(at_str,0,len);
            if(pTmpQueryStatus->queryType==STATUS_TYPE_COMINFO)
            {
                sprintf((char *)at_str,"+CTM2MTGETSTATUS: %d,%s",pTmpQueryStatus->queryType,pTmpQueryStatus->u.extraInfo.buffer);
            }
            else if(pTmpQueryStatus->queryType==STATUS_TYPE_MSG)
            {
                sprintf((char *)at_str,"+CTM2MTGETSTATUS: %d,%d,%ld",pTmpQueryStatus->queryType,pTmpQueryStatus->queryResult,(int)(pTmpQueryStatus->u.extraInt));
            }
            else if(pTmpQueryStatus->queryType==STATUS_TYPE_CONNECT && (pTmpQueryStatus->queryResult==QUERY_STATUS_CONNECTION_AVAILABLE || pTmpQueryStatus->queryResult==QUERY_STATUS_NETWORK_TRAFFIC))
            {
                sprintf((char *)at_str,"+CTM2MTGETSTATUS: %d,%d,%ld",pTmpQueryStatus->queryType,pTmpQueryStatus->queryResult,(int)(pTmpQueryStatus->u.extraInt));
            }
            else
            {
                sprintf((char *)at_str,"+CTM2MTGETSTATUS: %d,%d",pTmpQueryStatus->queryType,pTmpQueryStatus->queryResult);
            }
            break;
        }
        case AT_TO_MCU_SENDSTATUS:
        {
#ifndef  FEATURE_REF_AT_ENABLE
            ctiot_funcv1_status_t* pTmpStatus=(ctiot_funcv1_status_t*)params;
            uint16_t len=50;
            if(pTmpStatus->extraInfo!=NULL)
            {
                if(pTmpStatus->extraInfoLen==0)
                    len += pTmpStatus->extraInfoLen+1;
                else
                    len += 6;//uint16_t msgid 最大值65536
            }
            at_str=ct_lwm2m_malloc(len);
            memset(at_str,0,len);
            if(at_str!=NULL)
            {
                //printf("baseInfo:%s\r\n",pTmpStatus->baseInfo);
                if(pTmpStatus->extraInfo==NULL)
                {
                    sprintf((char *)at_str,"+CTM2MSEND:");
                }
                else
                {
                    if(pTmpStatus->extraInfoLen!=0)
                    {
                        sprintf((char *)at_str,"+CTM2MSEND: %s",(char*)pTmpStatus->extraInfo);
                    }
                    else
                    {
                        uint16_t* tmpvalue=(uint16_t*)(pTmpStatus->extraInfo);
                        #ifndef FEATURE_BC26_AT_ENABLE
                        sprintf((char *)at_str,"+CTM2MSEND: %u",*tmpvalue);
                        #endif
                    }
                }
            }
#endif
            break;
        }
        
#if ((defined(FEATURE_REF_AT_ENABLE)) || ( defined(FEATURE_BC260Y_AT_ENABLE)) )
        case AT_TO_MCU_QLWEVTIND:
        {
            uint8_t type = (uint8_t)paramLen;
            at_str = ct_lwm2m_malloc(16);
            memset(at_str,0,16);
            if(at_str!=NULL)
            {
           		//******kt change bug for bc260y 2022-10-8********start****/
            	#ifndef FEATURE_BC260Y_AT_ENABLE
                sprintf((char *)at_str,"+QLWEVTIND: %d", type);
				#endif
				//******kt change bug for bc260y 2022-10-8********end****/
            }
            break;
        }

        case AT_TO_MCU_NSMI:
        {
            if(paramLen == 1)
            {
				
				//**********kongtao add for bc28-f at 2022-11-22 *****start*******
				#ifdef FEATURE_SLM130F_BC28F_ENABLE
				uint8_t* seqnum =(uint8_t*)params;
				UINT8 status = 0, seqNum = 0;
                at_str = ct_lwm2m_malloc(96);
                memset(at_str,0,96);
				ctiot_funcv1_get_data_status(NULL, &status, &seqNum);
				if(at_str!=NULL)
            	{
                	if(*seqnum == 0){
                    	//sprintf((char *)at_str,"+NSMI: SENT\r\n\r\n+QLWULDATASTATUS:%d",status);
						sprintf((char *)at_str,"+NSMI: SENT\r\n");
                	}else{
                    	//sprintf((char *)at_str,"+NSMI: SENT_TO_AIR_INTERFACE,%d\r\n\r\n+QLWULDATASTATUS:%d",*seqnum,status);
						sprintf((char *)at_str,"+NSMI: SENT_TO_AIR_INTERFACE,%d\r\n",*seqnum);
                	}
            	}
				#endif
				//**********kongtao add for bc28-f at 2022-11-22 *****send*******
				
				//wangjiebin add 20220923: bc28 以con发送数据，要上报数据状态(仅con)，如果nsmi打开，要上报发送状态
            	/*if(pContext->nsmiFlag == 1)
            	{
            		uint8_t* seqnum =(uint8_t*)params;
					UINT8 status = 0, seqNum = 0;
                    at_str = ct_lwm2m_malloc(96);
                    memset(at_str,0,96);
					ctiot_funcv1_get_data_status(NULL, &status, &seqNum);
					if(at_str!=NULL)
                	{
                    	if(*seqnum == 0){
                        	//sprintf((char *)at_str,"+NSMI: SENT\r\n\r\n+QLWULDATASTATUS:%d",status);
							sprintf((char *)at_str,"+NSMI: SENT\r\n");
                    	}else{
                        	//sprintf((char *)at_str,"+NSMI: SENT_TO_AIR_INTERFACE,%d\r\n\r\n+QLWULDATASTATUS:%d",*seqnum,status);
							sprintf((char *)at_str,"+NSMI: SENT_TO_AIR_INTERFACE,%d\r\n",*seqnum);
                    	}
                	}
				
            	}//add end
				else
				{
                	uint8_t* seqnum =(uint8_t*)params;
					UINT8 status = 0, seqNum = 0;
                	at_str = ct_lwm2m_malloc(48);
                	memset(at_str,0,48);
					ctiot_funcv1_get_data_status(NULL, &status, &seqNum);
                	if(at_str!=NULL)
                	{
                    	if(*seqnum == 0){
                        	sprintf((char *)at_str,"+QLWULDATASTATUS:%d",status);
                    	}else{
                        	sprintf((char *)at_str,"+QLWULDATASTATUS:%d,%d",status,*seqnum);
                    	}
                	}
				}*/
            }
            else
            {
                if (pContext->nsmiFlag == 1)
                {
                    uint8_t* seqnum =(uint8_t*)params;

                    at_str = ct_lwm2m_malloc(48);
                    memset(at_str,0,48);
                    if(at_str!=NULL)
                    {
                        if(*seqnum == 0){
                            sprintf((char *)at_str,"+NSMI: SENT");
                        }else{
                            sprintf((char *)at_str,"+NSMI: SENT_TO_AIR_INTERFACE,%d",*seqnum);
                        }
                    }
                    //ECOMM_STRING(UNILOG_CTLWM2M, ctiot_funcv1_notify_nb_info_3_2, P_INFO, "show=%s",at_str);
                }
            }
            break;
        }
        case AT_TO_MCU_HSSTATUS:
        {
            ctiot_funcv1_status_t* pTmpStatus=(ctiot_funcv1_status_t*)params;
            at_str=(uint8_t*)pTmpStatus->baseInfo;
            break;
        }
 #endif       
        default:break;
    }
    //TODO:添加往设备或端口写at数据代码
    if(at_str != NULL)
    {
        //platform_notify((char *)at_str);
        ctiot_funcv1_notify_at(pContext->reqhandle,(char *)at_str);
        ct_lwm2m_free(at_str);
    }

}

