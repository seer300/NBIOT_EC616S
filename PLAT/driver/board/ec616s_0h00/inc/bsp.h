#ifndef  BSP_H
#define  BSP_H

#ifdef __cplusplus
extern "C" {
#endif
#include "version.h"
#include "Driver_Common.h"
#include "Driver_I2C.h"
#include "Driver_SPI.h"
#include "Driver_USART.h"
#include "RTE_Device.h"
#include "pad_ec616s.h"
#include "gpio_ec616s.h"
#include "ic_ec616s.h"
#include "dma_ec616s.h"
#include "clock_ec616s.h"

#define STRING_EOL      "\r\n"
#define BOARD_NAME      "EC616S_EVK"

#define SDK_VERSION     "EC616S_SW_V"SDK_MAJOR_VERSION"."SDK_MINOR_VERSION"."SDK_PATCH_VERSION
#define EVB_VERSION     "EC616S_HW_V"EVB_MAJOR_VERSION"."EVB_MINOR_VERSION
#define VERSION_INFO    "-- SDK Version: "SDK_VERSION" -- "STRING_EOL"-- EVB Version: "EVB_VERSION" -- "STRING_EOL


#define BSP_HEADER       STRING_EOL"-- Board: "BOARD_NAME " -- "STRING_EOL \
                         VERSION_INFO \
                        "-- Compiled: "__DATE__" "__TIME__" -- "STRING_EOL


/********MG 20220908 add *********/
#define SLM100   ( 1 )
#define SLM130F  ( 2 )
#define SLM160   ( 3 )
#define SLM190   ( 4 )

#define  BOARD_TYPE   "EC616L"  //Chip model
#define  BOARD_PATCH  "2.3"     //SDK patch version or Versions with breaking changes
#define  MODLE_NAME   SLM100
#define  SLM160CA3C   0         //l60:硬件完全兼容MN316，高电平唤醒，软复位
#define  SLM160CA3D   0         //l60:硬件完全兼容MN316，低电平唤醒，硬复位

#if( MODLE_NAME == SLM100 )
	#define MODLE_TYPE			 "SLM160ET"// "SLM100"
#elif( MODLE_NAME == SLM130F )
	#define MODLE_TYPE			 "SLM130F"
#elif( MODLE_NAME == SLM160)
	#if SLM160CA3C
	#define MODLE_TYPE			 "SLM160CA3C"
	#else
	#define MODLE_TYPE			 "SLM160"
	#endif
#elif( MODLE_NAME == SLM190 )
	#define MODLE_TYPE			 "SLM190"		
#endif


/********MG 20220908 end *********/

#ifdef FEATURE_BC26_AT_ENABLE  
    
	#ifdef FEATURE_SLM100_ENABLE   //BC260Y
		#if( MODLE_NAME == SLM100 )
			#define VERSION_DEV_TYPE     "M016_"BOARD_TYPE
			#define VERSION_INFO_NEW     "27"
		#elif( MODLE_NAME == SLM130F )
			#define VERSION_DEV_TYPE     "M003_"BOARD_TYPE
			#define VERSION_INFO_NEW     "27"
		#elif( MODLE_NAME == SLM160)
			#define VERSION_DEV_TYPE     "M003_"BOARD_TYPE
			#define VERSION_INFO_NEW     "21"				
		#elif( MODLE_NAME == SLM190 )
			#define VERSION_DEV_TYPE     "M003_"BOARD_TYPE
			#define VERSION_INFO_NEW     "15"			
		#endif
	#endif

#else
    #ifdef FEATURE_SLM130F_BC28F_ENABLE    //BC28-F
   		 	#define VERSION_DEV_TYPE	 "M010_"BOARD_TYPE
    		#define VERSION_INFO_NEW	 "02"
			
    #else      //BC95-GF
	    #ifdef FEATURE_SLM190_ENABLE
	    		#define VERSION_DEV_TYPE     "M009_"BOARD_TYPE
	    		#define VERSION_INFO_NEW     "01"
		#endif
	#endif
#endif

#define VERSION_INFO_START    STRING_EOL SDK_MAJOR_VERSION"."SDK_MINOR_VERSION"."SDK_PATCH_VERSION STRING_EOL \
                              "-- Compiled: "__DATE__" "__TIME__" -- "STRING_EOL

#define SOFTVERSION     "V"SDK_MAJOR_VERSION"."SDK_MINOR_VERSION"."SDK_PATCH_VERSION   // should be no longer than 15 byte

#define CREATE_SYMBOL(name, port) name##port


#define HIGH_TEMPR_HIB_THR 255


/** @brief UART port index
 * | UART port | Hardware Flow Control |
 * |-----------|-----------------------|
 * |  UART0    |           Y           |
 * |  UART1    |           Y           |
 * |  UART2    |           N           |
 */
typedef enum usart_port
{
    PORT_USART_0,                           /**< USART port 0. */
    PORT_USART_1,                           /**< USART port 1. */
    PORT_USART_2,                           /**< USART port 2. */
    PORT_USART_MAX,                         /**< The total number of USART ports (invalid UART port number). */
    PORT_USART_INVALID                     /**< USART invalid. */
} usart_port_t;

extern ARM_DRIVER_USART *UsartPrintHandle;
extern ARM_DRIVER_USART *UsartUnilogHandle;
extern ARM_DRIVER_USART *UsartAtCmdHandle;

/** @brief IRQ Callback functions
 */
typedef void (*IRQ_Callback_t)();

/** @brief     delay time in microseconds
 *  @param[in] us   time to delay
 *  @note      Given the maximum cpu frequency is 204.8MHz and the limit in calculation,
 *             the maximum time can be delayed is 0xFFFFFFFF / 2048 = 2097151 us = 2097 ms
 */
void delay_us(uint32_t us);

char * ec_strnstr(const char * s, const char *find, size_t slen);
uint8_t* getBuildInfo(void);
/********MG 20220831 add ****BC260Y*******/
uint8_t* getNewBuildInfo(void);
/********MG 20220831 end ****BC260Y*******/
uint8_t* getVersionInfo(void);
void FlushUnilogOutput(uint32_t flush_data);
void SetUnilogUart(usart_port_t port, uint32_t baudrate, bool startRecv);
void BSP_CommonInit(void);
void setOSState(uint8_t state);
uint8_t * getDebugDVersion(void);
void BSP_SetPrintUart(usart_port_t port);
uint8_t getHighTempThreshold(void);
uint8_t * getSdkMajorVerion(void);
uint32_t getUnilogUartPort(void);


#ifdef __cplusplus
}
#endif

#endif /* BSP_H */
