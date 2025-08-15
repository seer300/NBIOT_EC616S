
#ifdef WITH_FOTA
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <errno.h>
//#include "rng_ec616.h"

#include "ctiot_fota.h"
#include "ctiot_NV_data.h"
#include <netdb.h>
#include "sockets.h"

#if defined CHIP_EC616 || defined CHIP_EC616_Z0
#include "flash_ec616_rt.h"
#elif defined CHIP_EC616S
#include "flash_ec616s_rt.h"
#endif

#include "lfs.h"
#include "timers.h"
#include "ps_lib_api.h"
#define MAX_PACKET_SIZE_1 1024

extern ctiotFotaManage fotaStateManagement;

CTIOT_URI fotaUrl;

static int fota_message_id;
static int fota_sockfd;
static struct sockaddr_storage fota_addr;

char* fota_uri_path;
char* fota_uri_query;


/******************************************************************/
#if defined(CTIOT_ABUP_FOTA_ENABLE)
#include "mem_map.h"
#define ABUP_BLOCK_SIZE             (32*1024)
#define ABUP_FLAG_BLOCK_SIZE        (4*1024)

static uint8_t abup_update_result = 2;

uint32_t ct_abup_get_block_size(void)
{
    return ABUP_BLOCK_SIZE;
}

uint32_t ct_abup_get_delta_base(void)
{
    return FLASH_FOTA_REGION_START;
}

uint32_t ct_abup_get_delta_len(void)
{
    return (FLASH_FOTA_REGION_END - FLASH_FOTA_REGION_START - ct_abup_get_block_size());
}

uint32_t ct_abup_get_backup_base(void)
{
    return (FLASH_FOTA_REGION_END - ct_abup_get_block_size());
}

uint32_t ct_abup_get_data_base(void)
{
    return (FLASH_FOTA_REGION_END - 2*ct_abup_get_block_size());
}

void ct_abup_check_upgrade_result(void)
{
    uint8_t backup_data[4] = {0};

    ct_abup_read_backup(0, backup_data, 4);
    if (strncmp((char *)backup_data, "OK", 2) == 0)
    {
        abup_update_result=1;
        ECOMM_TRACE(UNILOG_CTLWM2M, UNILOG_ABUP_FLASH_LOG_2, P_INFO, 0, "update success");
    }
    else if (strncmp((char *)backup_data, "NO", 2) == 0)
    {
        abup_update_result=99;
        ECOMM_TRACE(UNILOG_CTLWM2M, UNILOG_ABUP_FLASH_LOG_3, P_INFO, 0, "update fail");
    }
    else
    {
        abup_update_result=0;
        ECOMM_TRACE(UNILOG_CTLWM2M, UNILOG_ABUP_FLASH_LOG_4, P_INFO, 0, "no update result");
    }
}

uint8_t ct_abup_get_upgrade_result(void)
{
    return abup_update_result;
}


uint32_t ct_abup_write_flash(uint32_t addr, uint8_t* data_ptr, uint32_t len)
{
    uint8_t retValue;
    if (len == 0) return LFS_ERR_OK;
    uint32_t address = ct_abup_get_delta_base() + addr;

    retValue = BSP_QSPI_Write_Safe((uint8_t *)data_ptr, address, len);

    ECOMM_TRACE(UNILOG_CTLWM2M, UNILOG_ABUP_FLASH_LOG_5, P_INFO, 3, "abup_write_flash-->address;%x,len:%x,ret:%d",address,len,retValue);
    return (retValue == QSPI_OK) ? LFS_ERR_OK: LFS_ERR_IO;
}

uint32_t ct_abup_read_backup(uint32_t addr,uint8_t* data_ptr, uint32_t len)
{
    uint8_t retValue;
    uint32_t address = ct_abup_get_backup_base() + addr;

    retValue = BSP_QSPI_Read_Safe((uint8_t *)data_ptr, address, len);

    ECOMM_TRACE(UNILOG_CTLWM2M, UNILOG_ABUP_FLASH_LOG_6, P_INFO, 3, "abup_read_backup-->address;%x,len:%x,ret:%d",address,len,retValue);
    return (retValue == QSPI_OK) ? LFS_ERR_OK: LFS_ERR_IO;
}

uint32_t ct_abup_erase_backup(void)
{
    uint8_t retValue;
    uint32_t address = ct_abup_get_backup_base();
    uint8_t DldStatStart[5] = {'A','D', 'U', 'P', 'S'};

    retValue = BSP_QSPI_Erase_Safe(address, ABUP_BLOCK_SIZE);
    ECOMM_TRACE(UNILOG_CTLWM2M, UNILOG_ABUP_FLASH_LOG_7, P_INFO, 2, "abup_erase_backup-->address;%x,ret:%d",address,retValue);
    if(retValue != QSPI_OK)
        return QSPI_ERROR;
    
    retValue=BSP_QSPI_Write_Safe(&DldStatStart[0],address,  sizeof(DldStatStart));
    ECOMM_TRACE(UNILOG_CTLWM2M, UNILOG_ABUP_FLASH_LOG_71, P_INFO, 2, "abup_write_start_flag szie;%d,ret:%d",sizeof(DldStatStart),retValue);
    return (retValue == QSPI_OK) ? LFS_ERR_OK: LFS_ERR_IO;
}

int8_t ct_abup_erase_delata(void)
{
    uint8_t retValue;
    uint32_t address = ct_abup_get_delta_base();
    uint32_t len=ct_abup_get_delta_len();
    uint32_t real_erase_size = len;
    uint32_t real_address = address;

    while(real_erase_size > 0)
    {
        retValue = BSP_QSPI_Erase_Safe(real_address,ABUP_BLOCK_SIZE);
        if (retValue != QSPI_OK)
        {                
            ECOMM_TRACE(UNILOG_CTLWM2M, UNILOG_ABUP_FLASH_LOG_8, P_INFO, 2, "abup_erase_delata error:real_address:%x,ret:%d",real_address,retValue);
            return LFS_ERR_IO;      
        }

        real_address += ABUP_BLOCK_SIZE;
        real_erase_size -= ABUP_BLOCK_SIZE;

        ECOMM_TRACE(UNILOG_CTLWM2M, UNILOG_ABUP_FLASH_ERASE_9, P_INFO, 2, "abup_erase_delata-->real_address:%x,ret:%d",real_address,retValue);
        vTaskDelay(300 / portTICK_RATE_MS);
    }

    return LFS_ERR_OK;
}

int32_t ct_abup_init_flash(void)
{
    uint16_t ret1,ret2;

    ret1 = ct_abup_erase_delata();
    ret2 = ct_abup_erase_backup();
    if(ret1 == 0 && ret2 == 0)
    {
        ECOMM_TRACE(UNILOG_CTLWM2M, UNILOG_ABUP_FLASH_LOG_10, P_INFO, 0, "abup_init_flash-->sucess");
        return 0;
    }
    else
    {
        ECOMM_TRACE(UNILOG_CTLWM2M, UNILOG_ABUP_FLASH_LOG_11, P_INFO, 0, "abup_init_flash-->fail");
        return -1;
    }
}

void ct_abup_system_reboot()
{   
    ECOMM_TRACE(UNILOG_CTLWM2M, UNILOG_ABUP_FLASH_LOG_13, P_INFO, 0, "abup_system_reboot-->");
    __disable_irq();

    #if defined CHIP_EC616S
    extern void PmuAonPorEn(void);
    PmuAonPorEn();
    #endif
    
    NVIC_SystemReset();
}

#endif
/******************************************************************/

void ctiot_funcv1_fota_state_changed(void)
{
    ctiot_funcv1_context_t* pContext;

    pContext = ctiot_funcv1_get_context();
    lwm2m_uri_t uri;
    lwm2m_stringToUri("/5/0", 4, &uri);
    osMutexAcquire(pContext->lwm2mContext->observe_mutex, osWaitForever);
    lwm2m_resource_value_changed(pContext->lwm2mContext,&uri);
    osMutexRelease(pContext->lwm2mContext->observe_mutex);
    return;
}

bool ctiot_parse_url(char* url,CTIOT_URI* uri)
{
    char scheme[6] = {0};
    if(url==NULL || strlen(url)<15)
    {
        return false;
    }
    if(uri==NULL)
    {
        return false;
    }
    char* schemePtr = url;
    char* hostPtr = (char*) strstr(url, "://");
    if (hostPtr == NULL) {
        return false; //URL is invalid
    }

    if ( 6 < hostPtr - schemePtr + 1 ) { //including NULL-terminating char
        return false;
    }
    memcpy(scheme, schemePtr, hostPtr - schemePtr);
    scheme[hostPtr - schemePtr] = '\0';
    ECOMM_STRING(UNILOG_CTLWM2M, ctiot_parse_url_1, P_SIG, "fota url scheme:%s", (uint8_t*)scheme);
    strcpy(uri->protocol,scheme);
    if(strncasecmp(scheme,"https",5)==0)
    {
        uri->port=443;
    }
    else if(strncasecmp(scheme,"coaps",5)==0)
    {
        uri->port=5684;
    }
    else if(strncasecmp(scheme,"http",4)==0)
    {
        uri->port=80;
    }
    else if(strncasecmp(scheme,"coap",4)==0)
    {
        uri->port=5683;
    }
    else{
        return false;
    }

    hostPtr += 3;

    INT32 hostLen = 0;
    char* portPtr = NULL;
    if(*hostPtr != '['){
        ECOMM_TRACE(UNILOG_CTLWM2M, ctiot_parse_url_2_1, P_SIG, 0, "not ipv6 address");
        portPtr = strchr(hostPtr, ':');
        if( portPtr != NULL ) {
            hostLen = portPtr - hostPtr;
            portPtr++;
            if( sscanf(portPtr, "%u", &uri->port) != 1) {
                return false;
            }
            ECOMM_TRACE(UNILOG_CTLWM2M, ctiot_parse_url_2_2, P_SIG, 2, "has port=%d, hostLen= %d", uri->port,hostLen);
        } else {
            hostLen = strlen(hostPtr);
            ECOMM_TRACE(UNILOG_CTLWM2M, ctiot_parse_url_2_3, P_SIG, 2, "url no port, port=%d hostLen=%d", uri->port, hostLen);
        }
    }else{
        ECOMM_TRACE(UNILOG_CTLWM2M, ctiot_parse_url_3_1, P_SIG, 0, "it's ipv6 address");
        hostPtr++;
        portPtr = strstr(hostPtr, "]:");
        if( portPtr != NULL ) {
            hostLen = portPtr - hostPtr;
            portPtr += 2;
            if( sscanf(portPtr, "%u", &uri->port) != 1) {
                return false;
            }
            ECOMM_TRACE(UNILOG_CTLWM2M, ctiot_parse_url_3_2, P_SIG, 2, "has port=%d, hostLen= %d", uri->port,hostLen);
        } else {
            hostLen = strlen(hostPtr);
            ECOMM_TRACE(UNILOG_CTLWM2M, ctiot_parse_url_3_3, P_SIG, 2, "url no port, port=%d hostLen=%d", uri->port, hostLen);
        }
    }
    char* pathPtr = strchr(hostPtr, '/');
    if( pathPtr != 0 && portPtr == 0) {
        hostLen = pathPtr - hostPtr;
        ECOMM_TRACE(UNILOG_CTLWM2M, ctiot_parse_url_4, P_SIG, 1, "has path, hostLen=%d", hostLen);
    }
    if( 51 < hostLen + 1 ) { //including NULL-terminating char
        ECOMM_TRACE(UNILOG_CTLWM2M, ctiot_parse_url_5, P_SIG, 0, "address buf too small");
        return false;
    }
    memcpy(uri->address, hostPtr, hostLen);
    uri->address[hostLen] = '\0';
    ECOMM_STRING(UNILOG_CTLWM2M, ctiot_parse_url_6, P_SIG, "host=%s", (uint8_t*)uri->address);
    
    int32_t pathLen;
    char* fragmentPtr = strchr(hostPtr, '#');
    if(fragmentPtr != NULL) {
        pathLen = fragmentPtr - pathPtr;
    } else {
        if(pathPtr != NULL){
            pathLen = strlen(pathPtr);
        } else {
            pathLen = 0;
        }
    }

    if( 201 < pathLen + 1 ) { //including NULL-terminating char
        ECOMM_TRACE(UNILOG_CTLWM2M, ctiot_parse_url_7, P_SIG, 1, "pathLen=%d too long", pathLen);
        return false;
    }
    if (pathPtr!= NULL && pathLen > 0) {
        memcpy(uri->uri, pathPtr, pathLen);
        uri->uri[pathLen] = '\0';
        ECOMM_STRING(UNILOG_CTLWM2M, ctiot_parse_url_8, P_SIG, "path=%s", (uint8_t*)uri->uri);
    }

    return true;
}

void setUrl(void)
{
    char* queryTemp = NULL;
    fota_uri_path = strtok(fotaUrl.uri,"?");
    queryTemp = strtok(NULL,"?");
    if(queryTemp != NULL)
    {
        fota_uri_query = (char*)ct_lwm2m_malloc(strlen(queryTemp) + 2);
        memset(fota_uri_query,0,strlen(queryTemp) + 2);
        strcpy(fota_uri_query,"?");
        strcat(fota_uri_query,queryTemp);

        ECOMM_STRING(UNILOG_CTLWM2M, setUrl_0, P_SIG, "setUrl:%s", (const uint8_t *)fota_uri_query);

    }
}

int send_resquest(uint32_t num, uint8_t more, uint16_t size)
{
    int result = 0;
    uint8_t * pktBuffer;
    size_t pktBufferLen = 0;
    size_t allocLen;
    static coap_packet_t message[1];

    ECOMM_TRACE(UNILOG_CTLWM2M, send_resquest_0, P_SIG, 1, "send_resquest message ID is %d", fota_message_id);
    coap_init_message(message, COAP_TYPE_CON, COAP_GET, fota_message_id);
    coap_set_header_uri_path(message, fota_uri_path);

    if(fota_uri_query != NULL)
        coap_set_header_uri_query(message, fota_uri_query);

    coap_set_header_block2(message,num,more,size);
    allocLen = coap_serialize_get_size(message);
    if (allocLen == 0)
        return COAP_500_INTERNAL_SERVER_ERROR;

    pktBuffer = (uint8_t *)ct_lwm2m_malloc(allocLen);
    if (pktBuffer != NULL)
    {
        pktBufferLen = coap_serialize_message(message, pktBuffer);
        if (0 != pktBufferLen)
        {
            result = ps_sendto(fota_sockfd, (const char*)pktBuffer, pktBufferLen, 0,
                                (struct sockaddr *)&fota_addr, sizeof(fota_addr), 0, false);
            ECOMM_TRACE(UNILOG_CTLWM2M, send_resquest_1, P_SIG, 1, "sendto result %d",result);
        }
        coap_free_header(message);
        ct_lwm2m_free(pktBuffer);
    }

    return result;
}

uint32_t ctiot_rand()
{
    uint32_t random=0;
    uint32_t a=0;
    uint32_t b=0;
    uint8_t i=0;
    uint8_t Rand[24];
    
    extern int32_t RngGenRandom(uint8_t Rand[24]);
    
    RngGenRandom(Rand);
    for(i=0; i<24; i++){
        a += Rand[i];
        b ^= Rand[i];
    }
    random = (a<<8) + b;
    ECOMM_TRACE(UNILOG_CTLWM2M, ctiot_rand_1, P_SIG, 1, "ctiot_rand:%d",random);
    return random;
}

void firmware_fota(void* arg)
{
    uint32_t firmwareSize = 0;
    uint32_t address;
    bool runThread = true;
    uint32_t blockNumber = 0;
    uint8_t resendCount;
    ECOMM_TRACE(UNILOG_CTLWM2M, firmware_fota_0_0, P_SIG, 2, "thread start...fotastate(%d)",fotaStateManagement.fotaState);

    if(ct_abup_init_flash() != 0)
    {
        ECOMM_TRACE(UNILOG_CTLWM2M, firmware_fota_0_2, P_ERROR, 0, "init flash failed");
        thread_exit(NULL);
        return;
    }

    fota_message_id = ctiot_rand();
    setUrl();
    firmwareSize = blockNumber * BLOCK_SIZE;
    send_resquest(blockNumber,START_MORE,BLOCK_SIZE);

    while(runThread)
    {
        struct timeval tv;
        int result;
        tv.tv_sec = 10;//读socket时间
        tv.tv_usec = 0;
        uint8_t buffer[MAX_PACKET_SIZE_1];
        int numBytes;
        fd_set readfds;
        FD_ZERO(&readfds);
        FD_SET(fota_sockfd, &readfds);
        result = select(FD_SETSIZE, &readfds, NULL, NULL, &tv);
        if(result > 0)
        {
            if (FD_ISSET(fota_sockfd, &readfds))
            {
                struct sockaddr_storage addr;
                socklen_t addrLen;
                addrLen = sizeof(addr);
                numBytes = recvfrom(fota_sockfd, buffer, MAX_PACKET_SIZE_1, 0, (struct sockaddr *)&addr, &addrLen);

                if (0 > numBytes)
                {
                    ECOMM_TRACE(UNILOG_CTLWM2M, firmware_fota_0_3, P_SIG, 0, "Error in recvfrom(): %d", errno);
                }
                else if (0 < numBytes)
                {
                    uint8_t coap_error_code = COAP_NO_ERROR;
                    static coap_packet_t message[1];
                    coap_error_code = coap_parse_message(message, buffer, numBytes);
                    if (coap_error_code == COAP_NO_ERROR)
                    {
                        switch (message->type)
                        {
                            case COAP_TYPE_NON:
                            case COAP_TYPE_CON:
                            case COAP_TYPE_RST:
                                ECOMM_TRACE(UNILOG_CTLWM2M, firmware_fota_0, P_INFO, 0, "fota no ack");
                                break;

                            case COAP_TYPE_ACK:
                            {
                                ECOMM_TRACE(UNILOG_CTLWM2M, firmware_fota_1_0, P_INFO, 2, "message->block2_num:%d,blockNumber:%d ",message->block2_num,blockNumber);
                                if(blockNumber != message->block2_num)
                                {
                                    ECOMM_TRACE(UNILOG_CTLWM2M, firmware_fota_1_1, P_INFO, 0, "not the block which current request, abandon it");
                                }
                                else
                                {
                                    int32_t ret = -1;
                                    ECOMM_TRACE(UNILOG_CTLWM2M, firmware_fota_1_2, P_INFO, 2, "get the right ack, address:%x,block2_num:%d",firmwareSize,message->block2_num);
                                    ret=ct_abup_write_flash(firmwareSize, message->payload, message->payload_len);
                                    if(ret != 0)
                                    { 
                                        ECOMM_TRACE(UNILOG_CTLWM2M, firmware_fota_1_3, P_INFO, 0, "write_flash error!");
                                        EC_ASSERT(FALSE,message->payload_len,0,0);
                                    }
                                    firmwareSize += message->payload_len;
                                    if(firmwareSize > FLASH_FOTA_REGION_END-FLASH_FOTA_REGION_START-ABUP_BLOCK_SIZE - BLOCK_SIZE)//diff package over size, stop downloading
                                    {
                                        ECOMM_TRACE(UNILOG_CTLWM2M, firmware_fota_1_5, P_INFO, 0, "diff package over size,stop downloading notify server fail");
                                        fotaStateManagement.fotaState = FOTA_STATE_IDIL;
                                        fotaStateManagement.fotaResult = FOTA_RESULT_NOFREE;
                                        ctiot_funcv1_fota_state_changed();
                                        ctiot_funcv1_status_t wakeStatus[1]={0};
                                        wakeStatus->baseInfo=ct_lwm2m_strdup(FOTA1);
if(Get_Enable_M001() == 1){	
#ifndef FEATURE_REF_AT_ENABLE
                                        ctiot_funcv1_notify_nb_info(CTIOT_NB_SUCCESS, AT_TO_MCU_STATUS, wakeStatus, 0);
                                        ct_lwm2m_free(wakeStatus->baseInfo);
#else       
                                        ctiot_funcv1_notify_nb_info(CTIOT_NB_SUCCESS, AT_TO_MCU_HSSTATUS, wakeStatus, 0);
#endif
}									
else{										
#ifndef DAHUA_BAIPAI//FEATURE_REF_AT_ENABLE
                                        //ctiot_funcv1_notify_nb_info(CTIOT_NB_SUCCESS, AT_TO_MCU_STATUS, wakeStatus, 0);
                                        ct_lwm2m_free(wakeStatus->baseInfo);
#else       
                                        //ctiot_funcv1_notify_nb_info(CTIOT_NB_SUCCESS, AT_TO_MCU_HSSTATUS, wakeStatus, 0);
#endif
}
                                        ctiot_funcv1_notify_event(MODULE_LWM2M, FOTA_DOWNLOAD_FAIL, NULL, 0);
                                        blockNumber = 0;//clear fota range
#ifdef WITH_FOTA_RESUME
                                        c2f_encode_fotarange_params();
#endif
                                        ctiot_funcv1_set_boot_flag(NULL, BOOT_LOCAL_BOOTUP);
                                        slpManFlushUsrNVMem();
                                        runThread=0;
                                        break;
                                    }
#ifdef WITH_FOTA_RESUME
                                    c2f_encode_fotarange_params();
#endif
                                    if(message->block2_more != 0)
                                    {
                                        ECOMM_TRACE(UNILOG_CTLWM2M, firmware_fota_1_4, P_INFO, 0, "has more data continue request");
                                        resendCount = 5;
                                        blockNumber = message->block2_num+1;
                                        fota_message_id++;
                                        send_resquest(message->block2_num+1, START_MORE, message->block2_size);
                                    }
                                    else
                                    {
                                        fotaStateManagement.fotaState = FOTA_STATE_DOWNLOADED;
                                        fotaStateManagement.fotaResult = FOTA_RESULT_INIT;
                                        ctiot_funcv1_fota_state_changed();
                                        ctiot_funcv1_status_t wakeStatus[1]={0};
										
//#ifndef DAHUA_BAIPAI//FEATURE_REF_AT_ENABLE
if(Get_Enable_M001() == 1)
{
                                        wakeStatus->baseInfo=ct_lwm2m_strdup(FOTA2);
                                        ctiot_funcv1_notify_nb_info(CTIOT_NB_SUCCESS, AT_TO_MCU_STATUS, wakeStatus, 0);
                                        ct_lwm2m_free(wakeStatus->baseInfo);
}
else  
{     
                                        wakeStatus->baseInfo=ct_lwm2m_strdup(FOTA2_BC28);
										//kt add
										ctiot_funcv1_notify_nb_info(CTIOT_NB_SUCCESS, AT_TO_MCU_QLWEVTIND, NULL, 7);

                                        //ctiot_funcv1_notify_nb_info(CTIOT_NB_SUCCESS, AT_TO_MCU_HSSTATUS, wakeStatus, 0);
}
//#endif

                                        ctiot_funcv1_notify_event(MODULE_LWM2M, FOTA_DOWNLOAD_SUCCESS, NULL, 0);
                                        ECOMM_TRACE(UNILOG_CTLWM2M, firmware_fota_5, P_INFO, 0, "firmware download end with success. (SET fotaState->2)");

                                        //download sucess, erase start flag
                                        address = ct_abup_get_backup_base();
                                        ECOMM_TRACE(UNILOG_CTLWM2M, firmware_fota_51, P_INFO, 1, "erase start flag addr %x",address);
                                        ret = BSP_QSPI_Erase_Safe(address, ABUP_FLAG_BLOCK_SIZE);
                                        if (ret != 0)
                                        {
                                            ECOMM_TRACE(UNILOG_CTLWM2M, firmware_fota_52, P_INFO, 0, "erase start flag failed");
                                        }
                                        blockNumber = 0;//download finish clear fota range
#ifdef WITH_FOTA_RESUME
                                        c2f_encode_fotarange_params();
#endif
                                        runThread=0;
                                    }
                                }

                                break;
                            }

                            default:
                                break;
                        }
                    } /* Request or Response */
                }
            }

        }
        else
        {
            if(resendCount == 0)
            {
                ECOMM_TRACE(UNILOG_CTLWM2M, firmware_fota_8, P_INFO, 0, "runThread ended");
                
                if(fotaStateManagement.fotaState == FOTA_STATE_DOWNLOADING){
                    ECOMM_TRACE(UNILOG_CTLWM2M, firmware_fota_8_2, P_INFO, 0, "no recv platform's ACK, download fail.");
#ifdef WITH_FOTA_RESUME
                    ctiot_funcv1_set_boot_flag(NULL, BOOT_FOTA_BREAK_RESUME);
                    slpManFlushUsrNVMem();
                    ctiot_funcv1_context_t* pContext = ctiot_funcv1_get_context();
                    pContext->inBreakFOTA = 0;
#else
                    fotaStateManagement.fotaResult = FOTA_RESULT_DISCONNECT;
                    ctiot_funcv1_fota_state_changed();
#endif                        
                    ctiot_funcv1_status_t wakeStatus[1]={0};
                    wakeStatus->baseInfo=ct_lwm2m_strdup(FOTA1);
//#ifndef DAHUA_BAIPAI//FEATURE_REF_AT_ENABLE
if(Get_Enable_M001() == 1){
                    ctiot_funcv1_notify_nb_info(CTIOT_NB_SUCCESS, AT_TO_MCU_STATUS, wakeStatus, 0);
                    ct_lwm2m_free(wakeStatus->baseInfo);
}
else     
{  
                    //ctiot_funcv1_notify_nb_info(CTIOT_NB_SUCCESS, AT_TO_MCU_HSSTATUS, wakeStatus, 0);
}//#endif
#ifndef WITH_FOTA_RESUME
                    ctiot_funcv1_notify_event(MODULE_LWM2M, FOTA_DOWNLOAD_FAIL, NULL, 0);
#endif
                }
                runThread=0;
            }
            else
            {
                if(fotaStateManagement.fotaState == FOTA_STATE_DOWNLOADING){
                    send_resquest(blockNumber,START_MORE,BLOCK_SIZE);
                    ECOMM_TRACE(UNILOG_CTLWM2M, firmware_fota_9, P_INFO, 1, "!!!!!!!!!!!!!!!resend packet!!!!!!!!!!!!!!!!resendCount=%d",resendCount);
                    resendCount--;
                }else if(fotaStateManagement.fotaState == FOTA_STATE_UPDATING){
                    runThread=0;
                }
            }
        }
    }

    /*
        if(fotaStateManagement.fotaState = FOTA_STATE_DOWNLOADING && (fotaStateManagement.fotaResult == FOTA_RESULT_DISCONNECT || fotaStateManagement.fotaResult == FOTA_RESULT_CHECKFAIL))
        {
            ReDownloadtimes++;
            if(ReDownloadtimes <= MAX_DOWNLOAD_TIMES)
                goto ReDownload;
        }
    */
    if(fota_uri_query != NULL){
        ct_lwm2m_free(fota_uri_query);
    }
    
    close(fota_sockfd);
    fota_sockfd = -1;
    thread_exit(NULL);
}

bool fota_create_socket(char * host,int port)
{
    uint32_t hwwdr = 1;
    int addressFamily = 0;
    char portStr[7] = {0};
    struct addrinfo hints;
    struct addrinfo *res = NULL;
    struct addrinfo *p;
    struct sockaddr *sa = NULL;
    int s = -1;
    socklen_t sl = 0;
    NmAtiSyncRet netInfo;
    if(appGetNetInfoSync(0, &netInfo) != CMS_RET_SUCC)
    {
        return false;
    }
    ip_addr_t hostIp;
    memset(&hostIp, 0x00, sizeof(ip_addr_t));
    if (ipaddr_aton(host, &hostIp))//ipv4 or ipv6 type
    {
        if(IP_IS_V6_VAL(hostIp) && (!ip_addr_isany_val(hostIp)))//ipv6
        {
            if((netInfo.body.netInfoRet.netifInfo.netStatus == NM_NETIF_ACTIVATED || netInfo.body.netInfoRet.netifInfo.netStatus == NM_NETIF_ACTIVATED_INFO_CHNAGED)
               && (netInfo.body.netInfoRet.netifInfo.ipType == NM_NET_TYPE_IPV6 || netInfo.body.netInfoRet.netifInfo.ipType == NM_NET_TYPE_IPV4V6))
            {
                addressFamily = AF_INET6;
            }
            else
            {
                return false;
            }
        }
        else if(IP_IS_V4_VAL(hostIp) && (!ip_addr_isany_val(hostIp)))//ipv4
        {
            if((netInfo.body.netInfoRet.netifInfo.netStatus == NM_NETIF_ACTIVATED || netInfo.body.netInfoRet.netifInfo.netStatus == NM_NETIF_ACTIVATED_INFO_CHNAGED)
               && (netInfo.body.netInfoRet.netifInfo.ipType == NM_NET_TYPE_IPV4 || netInfo.body.netInfoRet.netifInfo.ipType == NM_NET_TYPE_IPV4V6 || netInfo.body.netInfoRet.netifInfo.ipType == NM_NET_TYPE_IPV4_IPV6preparing))
            {
                addressFamily = AF_INET;
            }
            else
            {
                return false;
            }
        }
        else //invalid ip
        {
            return false;
        }
    }
    else//need dns
    {
        if(netInfo.body.netInfoRet.netifInfo.netStatus == NM_NETIF_ACTIVATED || netInfo.body.netInfoRet.netifInfo.netStatus == NM_NETIF_ACTIVATED_INFO_CHNAGED)
        {
            memset(&hints, 0, sizeof(hints));
            if(netInfo.body.netInfoRet.netifInfo.ipType == NM_NET_TYPE_IPV4 || netInfo.body.netInfoRet.netifInfo.ipType == NM_NET_TYPE_IPV4_IPV6preparing)
            {
                hints.ai_family = AF_INET;
            }
            else if(netInfo.body.netInfoRet.netifInfo.ipType == NM_NET_TYPE_IPV6)
            {
                hints.ai_family = AF_INET6;
            }
            else if(netInfo.body.netInfoRet.netifInfo.ipType == NM_NET_TYPE_IPV4V6)
            {
                hints.ai_family = AF_UNSPEC;
            }
            else
            {
                return false;
            }
        }
        else
        {
            return false;
        }
        addressFamily = hints.ai_family;
    }
    ECOMM_TRACE(UNILOG_CTLWM2M, fota_create_socket_0, P_SIG, 1, "family=%x", addressFamily);
    memset(&hints, 0, sizeof hints);
    hints.ai_family = addressFamily;
    hints.ai_socktype = SOCK_DGRAM;
    hints.ai_flags = AI_PASSIVE;
    snprintf(portStr, 7, "%d", port*10);
    if (0 != getaddrinfo(NULL, portStr, &hints, &res))
    {
        return -1;
    }
    for(p = res ; p != NULL && s == -1 ; p = p->ai_next)
    {
        s = socket(p->ai_family, p->ai_socktype, p->ai_protocol);
        if (s >= 0)
        {
            if (-1 == bind(s, p->ai_addr, p->ai_addrlen))
            {
                close(s);
                s = -1;
            }
        }
    }
    freeaddrinfo(res);
    fota_sockfd = s;
    ECOMM_TRACE(UNILOG_CTLWM2M, fota_create_socket_1, P_INFO, 1, "create socket=%d", fota_sockfd);
    osDelay(500);
    s = -1;
    memset( &hints, 0, sizeof( hints ) );
    hints.ai_family = addressFamily;
    hints.ai_socktype = SOCK_DGRAM;
    hints.ai_protocol = IPPROTO_UDP;
    snprintf(portStr, 7, "%d", port);
    if (0 != getaddrinfo(host, portStr, &hints, &res) || res == NULL)
    {
        return false;
    }
    memset(&hostIp, 0x00, sizeof(ip_addr_t));
    if (res->ai_family == AF_INET) 
    {
        ECOMM_TRACE(UNILOG_CTLWM2M, fota_create_socket_2, P_SIG, 0, "it is ipv4 type");
        struct sockaddr_in *to = (struct sockaddr_in *)res->ai_addr;
        IP_SET_TYPE(&hostIp, IPADDR_TYPE_V4);
        inet_addr_to_ip4addr(ip_2_ip4(&hostIp), &to->sin_addr);
    }
    else if (res->ai_family == AF_INET6) 
    {
        ECOMM_TRACE(UNILOG_CTLWM2M, fota_create_socket_3, P_SIG, 0, "it is ipv6 type");
        struct sockaddr_in6 *to = (struct sockaddr_in6 *)res->ai_addr;
        IP_SET_TYPE(&hostIp, IPADDR_TYPE_V6);
        inet6_addr_to_ip6addr(ip_2_ip6(&hostIp),&to->sin6_addr);
    } 
    else
    {
        ECOMM_TRACE(UNILOG_CTLWM2M, fota_create_socket_4, P_SIG, 1, "res->ai_family=%d", res->ai_family);
    }
    char tempStr[40]={0};
    strcpy(tempStr,ipaddr_ntoa(&hostIp));
    ECOMM_STRING(UNILOG_CTLWM2M, fota_create_socket_5, P_SIG, "IP:%s", (uint8_t*)tempStr);
    for( p = res; p != NULL && s == -1; p = p->ai_next )
    {
        s = socket( p->ai_family, p->ai_socktype,p->ai_protocol );
        if( s >= 0 )
        {
            sa = p->ai_addr;
            sl = p->ai_addrlen;
            ECOMM_TRACE(UNILOG_CTLWM2M, fota_create_socket_6, P_SIG, 1, "s=%d", s);
            if( connect(s, p->ai_addr, (int)p->ai_addrlen ) == -1 )
            {
                ECOMM_TRACE(UNILOG_CTLWM2M, fota_create_socket_6_1, P_SIG, 0, "connect fail");
                close( s );
                s = -1;
            }
        }
    }
    if (s >= 0){
        memcpy(&(fota_addr), sa, sl);
        if (sa->sa_family == AF_INET) 
        {
            ECOMM_TRACE(UNILOG_CTLWM2M, fota_create_socket_7, P_SIG, 0, "it is ipv4 type");
            struct sockaddr_in *to = (struct sockaddr_in *)sa;
            IP_SET_TYPE(&hostIp, IPADDR_TYPE_V4);
            inet_addr_to_ip4addr(ip_2_ip4(&hostIp), &to->sin_addr);
        }
        else if (sa->sa_family == AF_INET6) 
        {
            ECOMM_TRACE(UNILOG_CTLWM2M, fota_create_socket_8, P_SIG, 0, "it is ipv6 type");
            struct sockaddr_in6 *to = (struct sockaddr_in6 *)sa;
            IP_SET_TYPE(&hostIp, IPADDR_TYPE_V6);
            inet6_addr_to_ip6addr(ip_2_ip6(&hostIp),&to->sin6_addr);
        } 
        else
        {
            ECOMM_TRACE(UNILOG_CTLWM2M, fota_create_socket_9, P_SIG, 1, "sa->ai_family=%d", sa->sa_family);
        }
        strcpy(tempStr,ipaddr_ntoa(&hostIp));
        ECOMM_STRING(UNILOG_CTLWM2M, fota_create_socket_a, P_SIG, "IP:%s", (uint8_t*)tempStr);
        close(s);
    }

    freeaddrinfo(res);
    // Disable UDP high level delay feature
    ioctl(fota_sockfd, FIOHWODR, &hwwdr);
    return true;
}

int fota_start(char* url)
{
    int err = 0;
    bool result = true;
    thread_handle_t tid;

    memset(&fotaUrl,0,sizeof(fotaUrl));
    result = ctiot_parse_url(url,&fotaUrl);
    if(result == false)
    {
        fotaStateManagement.fotaState = FOTA_STATE_IDIL;
        fotaStateManagement.fotaResult = FOTA_RESULT_URIINVALID;
        ctiot_funcv1_fota_state_changed();
        ctiot_funcv1_status_t wakeStatus[1]={0};
        wakeStatus->baseInfo=ct_lwm2m_strdup(FOTA1);
//#ifndef DAHUA_BAIPAI//FEATURE_REF_AT_ENABLE
if(Get_Enable_M001() == 1)
{
        ctiot_funcv1_notify_nb_info(CTIOT_NB_SUCCESS, AT_TO_MCU_STATUS, wakeStatus, 0);
        ct_lwm2m_free(wakeStatus->baseInfo);
}
else       
{       //ctiot_funcv1_notify_nb_info(CTIOT_NB_SUCCESS, AT_TO_MCU_HSSTATUS, wakeStatus, 0);
}
//#endif
        ctiot_funcv1_notify_event(MODULE_LWM2M, FOTA_DOWNLOAD_FAIL, NULL, 0);
        goto exit;
    }
	else//kt add
	{	if(Get_Enable_M001() == 0)
			ctiot_funcv1_notify_nb_info(CTIOT_NB_SUCCESS, AT_TO_MCU_QLWEVTIND, NULL, 6);
	}

    if(strncasecmp(fotaUrl.protocol,"coap",4) != 0)
    {
        ECOMM_TRACE(UNILOG_CTLWM2M, fota_start_0, P_INFO, 0, "fota_start protocol is not coap");
        fotaStateManagement.fotaState = FOTA_STATE_IDIL;
        fotaStateManagement.fotaResult = FOTA_RESULT_PROTOCOLFAIL;
        ctiot_funcv1_fota_state_changed();
        ctiot_funcv1_status_t wakeStatus[1]={0};
        wakeStatus->baseInfo=ct_lwm2m_strdup(FOTA1);
//#ifndef DAHUA_BAIPAI//FEATURE_REF_AT_ENABLE
if(Get_Enable_M001() == 1)
{
        ctiot_funcv1_notify_nb_info(CTIOT_NB_SUCCESS, AT_TO_MCU_STATUS, wakeStatus, 0);
        ct_lwm2m_free(wakeStatus->baseInfo);
//#else
}
else
{       
        //ctiot_funcv1_notify_nb_info(CTIOT_NB_SUCCESS, AT_TO_MCU_HSSTATUS, wakeStatus, 0);
}
//#endif
        ctiot_funcv1_notify_event(MODULE_LWM2M, FOTA_DOWNLOAD_FAIL, NULL, 0);
        goto exit;
    }
    
#ifdef WITH_FOTA_RESUME
    //save download url to nv
    c2f_encode_fotaurl_params();
    c2f_encode_fotarange_params();
#endif
    //create socket
    if(fota_create_socket(fotaUrl.address,fotaUrl.port) == false)
    {
        ECOMM_TRACE(UNILOG_CTLWM2M, fota_start_1, P_ERROR, 0, "failed to create socket");
        result = false;
        goto exit;
    }

    //create thread
    err = thread_create(&tid, NULL, firmware_fota, NULL, LWM2M_FOTA_DOWNLOAD_TASK);
    if (err != 0)
    {
        ECOMM_TRACE(UNILOG_CTLWM2M, fota_start_3, P_INFO, 0, "can't create thread");
        result = false;
        goto exit;
    }

exit:
    return result;
}

int fota_resume()
{
    int err = 0;
    bool result = true;
    thread_handle_t tid;

    //create socket
    if(fota_create_socket(fotaUrl.address,fotaUrl.port) == false)
    {
        ECOMM_TRACE(UNILOG_CTLWM2M, fota_resume_0, P_ERROR, 0, "failed to create socket");
        result = false;
        goto exit;
    }

    ECOMM_TRACE(UNILOG_CTLWM2M, fota_resume_1, P_INFO, 0, "to start thread: firmware_fota");
    //create thread
    err = thread_create(&tid, NULL, firmware_fota, NULL, LWM2M_FOTA_DOWNLOAD_TASK);
    if (err != 0)
    {
        ECOMM_TRACE(UNILOG_CTLWM2M, fota_resume_2, P_INFO, 0, "can't create thread");
        result = false;
        goto exit;
    }

exit:
    return result;
}

void notify_fotastate_con(lwm2m_transaction_t* transacP, void * message)
{
    coap_packet_t * packet = (coap_packet_t *)message;
    ctiot_funcv1_context_t* pTmpContext=ctiot_funcv1_get_context();
    //coap_free_payload(transacP->message);
    if(packet == NULL)
    {
        ECOMM_TRACE(UNILOG_CTLWM2M, notify_fotastate_con_1, P_INFO, 0, "msg has no recv ack");
        return;
    }
    if(packet->type==COAP_TYPE_ACK)
    {
        ECOMM_TRACE(UNILOG_CTLWM2M, notify_fotastate_con_2, P_INFO, 0, "con msg has recv ack wait server's update cmd");
    }
    else if(packet->type==COAP_TYPE_RST)
    {
        ECOMM_TRACE(UNILOG_CTLWM2M, notify_fotastate_con_3, P_INFO, 0, "recv rst cmd!");
    }
}

#endif

