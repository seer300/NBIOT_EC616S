/*******************************************************************************
 *
 * Copyright (c) 2015 Intel Corporation and others.
 * All rights reserved. This program and the accompanying materials
 * are made available under the terms of the Eclipse Public License v1.0
 * and Eclipse Distribution License v1.0 which accompany this distribution.
 *
 * The Eclipse Public License is available at
 *    http://www.eclipse.org/legal/epl-v10.html
 * The Eclipse Distribution License is available at
 *    http://www.eclipse.org/org/documents/edl-v10.php.
 *
 * Contributors:
 *    Simon Bernard - initial API and implementation
 *    Christian Renz - Please refer to git log
 *
 *******************************************************************************/

#ifndef CT_PLATFORM_H_
#define CT_PLATFORM_H_
#include "debug_log.h"
#include "osasys.h"
//#include "ps_event_callback.h"
#include "ps_lib_api.h"
#include "liblwm2m.h"
//#include "ctiot_fota.h"

#define lwm2m_printf(...)
#define DATA_REPORT_OBJECT                  19

typedef enum
{
    MODULE_LWM2M,
    MODULE_COMM,
    MODULE_URI,
} module_type_t;
    
typedef enum
{
    LWM2M_SEND_TASK,
    LWM2M_RECV_TASK,
    LWM2M_FOTA_DOWNLOAD_TASK,
    LWM2M_FOTA_EXECUTE_TASK,
    LWM2M_COAP_LOOP_TASK,
    LWM2M_TEMP_INIT_TASK
} lwm2m_task_type;

typedef enum
{
    SYSTEM_STATUS_FREE,
    SYSTEM_STATUS_BUSY
}system_status_e;

typedef enum
{
    REG_SUCCESS,
    REG_FAILED_TIMEOUT,
    REG_FAILED_AUTHORIZE_FAIL,
    REG_FAILED_ERROR_ENDPOINTNAME,
    REG_FAILED_PROTOCOL_NOT_SUPPORT,
    REG_FAILED_OTHER,
    OBSERVE_UNSUBSCRIBE,
    OBSERVE_SUBSCRIBE,
    OBSERVE_ACK_ERROR,
    SEND_NON_DONE,
    SEND_CON_DONE,
    SEND_UPDATE_DONE,
    SEND_FAILED,
    RECV_DATA_MSG,
    DEREG_SUCCESS,
    DEREG_FAILED_TIMEOUT,
    DEREG_FAILED_SEND,
    DEREG_FAILED_SERVER_FORBIDDEN,
    DEREG_FAILED_URI_NOT_FOUND,
    DEREG_FAILED_UNKNOWN_CAUSE,
    UPDATE_SUCCESS,
    UPDATE_FAILED_TIMEOUT,
    UPDATE_FAILED_SEND,
    UPDATE_FAILED_SERVER_FORBIDDEN,
    UPDATE_FAILED_WRONG_PARAM,
    UPDATE_FAILED_UE_OFFLINE,
    PING_SUCCESS,
    PING_FAILED_TIMEOUT,
    PING_FAILED_SEND,
    PING_FAILED_SERVER_FORBIDDEN,
    PING_FAILED_WRONG_PARAM,
    PING_FAILED_UE_OFFLINE,
    RECV_RST_CMD,
    FOTA_BEGIN,
    FOTA_DOWNLOAD_SUCCESS,
    FOTA_DOWNLOAD_FAIL,
    FOTA_UPDATE_FAIL,
    FOTA_OVER,
    OBSV_CMD
} action_type_t;

void * ct_lwm2m_malloc(size_t s);
void ct_lwm2m_free(void * p);
char * ct_lwm2m_strdup(const char * str);

void * ct_lwm2m_connect_server(uint16_t secObjInstID, void * userData);
void ct_lwm2m_close_connection(void * sessionH, void * userData);
//uint8_t ct_lwm2m_buffer_send(void * sessionH, uint8_t * buffer, size_t length, void * userData,uint8_t sendOption);
bool ct_lwm2m_session_is_equal(void * session1, void * session2, void * userData);

//wakaama not declair these function
void prv_deleteServerList(lwm2m_context_t * context);
void prv_deleteServerList(lwm2m_context_t * context);
void prv_deleteBootstrapServerList(lwm2m_context_t * context);
void ct_lwm2m_deregister(lwm2m_context_t * context);

void ct_reboot_timer(void);

typedef osThreadId_t thread_handle_t;
typedef osThreadAttr_t thread_attr_t;
typedef osMutexId_t  thread_mutex_t;
void usleep(uint32_t usec);
int thread_create(thread_handle_t *thread, const thread_attr_t *attr, void(*start_routine)(void *), void* arg, lwm2m_task_type type);
int thread_exit(void *retval);
int thread_cancel(thread_handle_t thread_id);
int thread_join(thread_handle_t thread_id ,void **retval);

int thread_mutex_init(thread_mutex_t *mutex, const char *name);
int thread_mutex_lock(thread_mutex_t *mutex);
int thread_mutex_unlock(thread_mutex_t *mutex);
int thread_mutex_destory(thread_mutex_t *mutex);
uint32_t ct_conn_radiosignalstrength(void);
uint32_t ct_conn_cellid(void);
void ct_conn_localIP(char* localIP);
void ct_conn_aep(int8_t* txPower, INT8* snr, INT8* rsrp);

#endif //PLATFORM_H_
