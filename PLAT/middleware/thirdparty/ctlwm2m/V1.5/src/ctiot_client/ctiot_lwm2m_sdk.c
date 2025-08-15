#include "objects/lwm2mclient.h"
#include "liblwm2m.h"
#include "internals.h"
#include "ctiot_lwm2m_sdk.h"
#include <errno.h>
#include "ctiot_lwm2m_internals.h"
#include "ctiot_NV_data.h"
#include "ctiot_aep.h"
#include "ec_ctlwm2m_api.h"

#include "app_user_atcmd.h"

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
    static ctiot_funcv1_context_t context_instance={
        .data_buff = {0},
        .data_array = {NULL}
    };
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

    // 从文件中获取最新的数组情况
    read_array_from_file(pTContext->data_buff);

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

uint8_t back_type = 0xff;//kt add

extern uint8_t MG_file_append_write(uint8_t *writeData,uint16_t len,uint16_t postion);
extern uint8_t MG_file_read_msg_discard(uint8_t *readData,uint16_t len);

void ctiot_funcv1_notify_nb_info(CTIOT_NB_ERRORS errInfo,ctiot_funcv1_at_to_mcu_type_e infoType,void* params,uint16_t paramLen )
{

    uint8_t* at_str=NULL;
    // uint8_t* debug_str=NULL;
    uint8_t* tmp_p=NULL;
    uint16_t len = 0;
    ctiot_funcv1_context_t* pContext;
    pContext = ctiot_funcv1_get_context();
    switch(infoType)
    {

        case AT_TO_MCU_RECEIVE:
        {
            char* tmpbuf;

            //  pContext->recvdataList->recv_msg_num += 1;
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
				ctiot_recvlist_slp_set(TRUE);
				// ctiot_recvlist_slp_set(FALSE);//recv data in list can't slp2

                uint8_t num = 0;
				uint16_t bufflen = 0;
                // num: 缓存区消息总条数  bufflen: 缓存区字节总长度 paramLen:当前平台下发的数据长度
				MG_get_buff_info(pContext,&bufflen,&num);
				
                // debug_str = ct_lwm2m_malloc(2048);
                // sprintf((char *)debug_str,"\n\r+NNMI: paramLen:%d, num:%d, bufflen:%d\n\r", paramLen, num, bufflen);
                // atCmdDirectSendStr((uint8_t *)debug_str, strlen(debug_str));

                // 如果缓存区域未满: 消息条数小于8 并且 消息叠加后总长度小于2560字节
				if((num < 8) && ((bufflen + paramLen) <= 2560))
				{
                    // 可以正常缓存消息
					MG_file_append_write(params, paramLen, bufflen);
                    
                    // 设置消息大小
					pContext->data_buff[num] = paramLen;
                    // 数组持久化写入文件
                    write_array_to_file(pContext->data_buff);

                    if(pContext->nnmiFlag == 2){
                        // NNMI类型为2 需要通知消息抵达
                        at_str = (uint8_t*)ct_lwm2m_strdup("+NNMI");
                    }
				}else{
                    // 缓存区域不足: 消息条数达到8条 或 字节空间不足
                    
                    int i = 0;
                    do
                    {
                        // 开始释放消息
                        // 丢弃消息条数+1
                        pContext->data_dropped++;
                        MG_file_read_msg_discard(NULL, pContext->data_buff[0]);
                        shift_and_fill_zero(pContext->data_buff);
                        // 数组持久化写入文件
                        write_array_to_file(pContext->data_buff);
                        
                        // 释放完成, 再统计一次缓存消息情况
                        MG_get_buff_info(pContext,&bufflen,&num);

                        // sprintf((char *)debug_str,"\r\n+NNMI: do-while: num:%d, bufflen:%d\r\n", num, bufflen);
                        // atCmdDirectSendStr((uint8_t *)debug_str, strlen(debug_str));

                        // 判断一下是否已经有足够空间
                        if (num < 8)
                        {
                            if ((bufflen + paramLen) <= 2560)
                            {
                                // 均已满足
                                break;
                            }
                            // 条数已经满足，但是空间依然不足, 需要继续清理
                            // sprintf((char *)debug_str,"\r\n+NNMI: bufflen + paramLen:%d\r\n", (bufflen + paramLen));
                            // atCmdDirectSendStr((uint8_t *)debug_str, strlen(debug_str));
                        }
                        i++;
                    } while (i < 8);
                    // 缓存空间清理足够
                    MG_file_append_write(params, paramLen, bufflen);
                    // 设置消息大小
					pContext->data_buff[num] = paramLen;
                    // 数组持久化写入文件
                    write_array_to_file(pContext->data_buff);

                    if(pContext->nnmiFlag == 2 || pContext->nnmiFlag == 0){
                        // NNMI类型为2 需要通知消息丢弃抵达
                        at_str = (uint8_t*)ct_lwm2m_strdup("+NNMI: \"recv\",buff full");
                    }
				}

                // sprintf((char *)debug_str,"\n\r+NNMI: MG_file_size:%d\n\r", MG_file_size());
                // atCmdDirectSendStr((uint8_t *)debug_str, strlen(debug_str));
				
				// add recv data to list here
				// ctiot_funcv1_recvdata_list* recvDataListNode;
				// recvDataListNode = ct_lwm2m_malloc(sizeof(ctiot_funcv1_recvdata_list));
				// if(paramLen > 0){
				// 	recvDataListNode->recvdata = ct_lwm2m_malloc(paramLen);
				// 	memcpy(recvDataListNode->recvdata,params,paramLen);
				// }else{
				// 	recvDataListNode->recvdata = NULL;
				// }
				// recvDataListNode->recvdataLen = paramLen;
				// ctiot_funcv1_recvdata_list *nodePtrDel = NULL;
				// uint16_t ret = ctiot_funcv1_coap_queue_add(pContext->recvdataList, (ctiot_funcv1_list_t *)recvDataListNode, &nodePtrDel);
				// if(ret != CTIOT_NB_SUCCESS){
				// 	ECOMM_TRACE(UNILOG_CTLWM2M, ctiot_funcv1_notify_nb_info_0, P_INFO, 0, "add recvdataList sth wrong drop it");
				// 	ct_lwm2m_free(recvDataListNode->recvdata);
				// 	ct_lwm2m_free(recvDataListNode);
				// }
				
				// if(nodePtrDel != NULL){
				// 	ECOMM_TRACE(UNILOG_CTLWM2M, ctiot_funcv1_notify_nb_info_1, P_INFO, 0, "recvdataList overflow drop the earliest node");
				// 	ct_lwm2m_free(nodePtrDel->recvdata);
				// 	ct_lwm2m_free(nodePtrDel);
				// }
            }

                // 极限条件下防止数据类型溢出
				if(pContext->data_received >= 65530)
				{
					pContext->data_received = 1;
				}
				if(pContext->data_dropped >= 65530)
				{
					pContext->data_dropped = 1;
				}
				c2f_encode_params(pContext);

            // ctiot_funcv1_notify_event(MODULE_COMM, RECV_DATA_MSG, (const void*)at_str, len);
            break;
        }

        case AT_TO_MCU_STATUS:
        {

//#ifndef  DAHUA_BAIPAI
if(Get_Enable_M001() == 1){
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
}
//#endif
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
//#ifndef  DAHUA_BAIPAI
if(Get_Enable_M001() == 1){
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
                        sprintf((char *)at_str,"+CTM2MSEND: %u",*tmpvalue);
                    }
                }
            }
}
//#endif
            break;
        }
        
#ifdef  DAHUA_BAIPAI
        case AT_TO_MCU_QLWEVTIND:
        {
        	if(Get_Enable_M001() ==  0)
			{
	            uint8_t type = (uint8_t)paramLen;

				if(back_type == type && type != 2 && type != 10)
				{
					break;
				}
				back_type = type;
				
	            at_str = ct_lwm2m_malloc(16);
	            memset(at_str,0,16);
	            if(at_str!=NULL)
	            {
	                sprintf((char *)at_str,"+QLWEVTIND: %d", type);
	            }
        	}
            break;
        }

        case AT_TO_MCU_NSMI:
        {
        	if(Get_Enable_M001() ==  0)
			{
	            if(paramLen == 1)
	            {
	                uint8_t* seqnum =(uint8_t*)params;
	                at_str = ct_lwm2m_malloc(48);
	                memset(at_str,0,48);
	                if(at_str!=NULL)
	                {
	                    if(*seqnum == 0){
	                        sprintf((char *)at_str,"+QLWULDATASTATUS: 4");
	                    }else{
	                        sprintf((char *)at_str,"+QLWULDATASTATUS: 4,%d", *seqnum);
	                    }
	                }
	                //ECOMM_STRING(UNILOG_CTLWM2M, ctiot_funcv1_notify_nb_info_3_1, P_INFO, "show=%s",at_str);
	            }
	            else
	            { 
	                if (pContext->nsmiFlag == 1)
	                {
						UINT8 status=0,seqNum1 = 0;
					
						ctiot_funcv1_get_data_status(NULL, &status, &seqNum1);
					
	                    //uint8_t* seqnum =(uint8_t*)params;
	                    at_str = ct_lwm2m_malloc(48);
	                    memset(at_str,0,48);
	                    if(at_str!=NULL)
	                    {
							if(status == SEND_SUC )
							{
		                        sprintf((char *)at_str,"+NSMI: SENT");
							}
							else
							{
								sprintf((char *)at_str,"+NSMI: DISCARDED");
							}
							

	                    }
	                    //ECOMM_STRING(UNILOG_CTLWM2M, ctiot_funcv1_notify_nb_info_3_2, P_INFO, "show=%s",at_str);
	                }
	            }

            }
            break;
        }
        case AT_TO_MCU_HSSTATUS:
        {
        	if(Get_Enable_M001() ==  0)
			{
	            ctiot_funcv1_status_t* pTmpStatus=(ctiot_funcv1_status_t*)params;
	            at_str=(uint8_t*)pTmpStatus->baseInfo;
        	}
            break;
        }

#endif       
        default:break;
    }
    ECOMM_TRACE(UNILOG_CTLWM2M, ctiot_funcv1_notify_nb_info_17, P_ERROR, 0, "PPP-ctiot_funcv1_notify_nb_info 3");
    //TODO:添加往设备或端口写at数据代码
    if(at_str != NULL)
    {
        ECOMM_TRACE(UNILOG_CTLWM2M, ctiot_funcv1_notify_nb_info_16, P_ERROR, 0, "PPP-ctiot_funcv1_notify_nb_info 4");
        //platform_notify((char *)at_str);
        ctiot_funcv1_notify_at(pContext->reqhandle,(char *)at_str);
        ct_lwm2m_free(at_str);
    }

}

