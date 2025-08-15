/****************************************************************************
 *
 * Copy right:   2017-, Copyrigths of EigenComm Ltd.
 * File name:    cms_comm.h
 * Description:  Communication Modem Service layer/task common header file
 * History:      Rev1.0   2018-08-06
 *
 ****************************************************************************/
#ifndef __CMS_COMM_H__
#define __CMS_COMM_H__
#include "osasys.h"
#include "ostask.h"
#include "cms_util.h"



NBStatus_t appCallbackWithNoBlock(app_callback_fn function, void *ctx);
void cmsWakeupPs(void *arg);

#endif

