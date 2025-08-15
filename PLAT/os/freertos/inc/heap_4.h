
#ifndef HEAP_4_H
#define HEAP_4_H

/********MG 0823 add -SBT************/
#include "debug_log.h"
#include "plat_config.h"
#include "debug_trace.h"
/********MG 0823 add -SBT************/

void *pvPortMallocEC( size_t xWantedSize, unsigned int funcPtr );
void vPortFree( void *pv );
void *pvPortRealloc( void *pv, size_t xWantedSize );

/********MG 0823 add -SBT************/
//#define pvPortMalloc(xWantedSize)     pvPortMallocEC((xWantedSize), 0)
extern UINT32 gTotalHeapSize;
static __inline
void * pvPortMalloc(size_t xWantedSize)
{
	void * p = pvPortMallocEC((xWantedSize), 0);

	if (p == NULL)
	{
		ECOMM_TRACE(UNILOG_PLA_APP, pvPortMalloc_0, P_ERROR,3, "File:%s, Func:%s, Line:%d", __FILE__, __func__,__LINE__);
	}

	return p;
}
/********MG 0823 end -SBT************/

#endif

