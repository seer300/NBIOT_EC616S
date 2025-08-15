/****************************************************************************
	
 *
 ****************************************************************************/
#if defined CHIP_EC616 || defined CHIP_EC616_Z0
#include "slpman_ec616.h"
#elif defined CHIP_EC616S
#include "slpman_ec616s.h"
#endif

#define CTCC_AUTO_REG_TASK_STACK_SIZE   2300 
#define CTCC_COAP_LOCAL_PORT   5188

#define CTCCEx_AUTO_REG_RETRY_TIMEOUT_ID  DEEPSLP_TIMER_ID7

#define CTCC_AUTO_REG_RETRY_TIMEOUT_ID2  DEEPSLP_TIMER_ID6

#define CTCC_AUTO_REG_RETRY  0


typedef enum
{
    SYSTEM_STATUS_FREE,
    SYSTEM_STATUS_BUSY
}system_ctcc_status_e;


void ctccExDeepSlpTimerExpFunc(uint8_t id);


void ecAutoRegisterCtccExTask(void *argument);

void ctccExReg_funcv1_sleep_vote(system_ctcc_status_e status);



void ctccExTimeRegInit(void);

