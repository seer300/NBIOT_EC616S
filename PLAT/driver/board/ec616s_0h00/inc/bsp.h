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
#if 0
    #define CHIP_NAME       "EC616S"
#else
    #define CHIP_NAME       "EC616L"
#endif
#define VENDOR_NAME             "MeiG"
#define MODULE_NAME             "SLM130F"
#define MODULE_NAME_EX          "HX1000"
#define MODULE_DEV_TYPE         "M013"

#define VERSION_INFO_NEW        "04"
#define RELEASE_DATE            "0827"

#define BOARD_NAME      CHIP_NAME"_EVK"

#define SDK_VERSION     CHIP_NAME"_SW_V"SDK_MAJOR_VERSION"."SDK_MINOR_VERSION"."SDK_PATCH_VERSION
#define EVB_VERSION     CHIP_NAME"_HW_V"EVB_MAJOR_VERSION"."EVB_MINOR_VERSION
#define VERSION_INFO    "-- SDK Version: "SDK_VERSION" -- "STRING_EOL"-- EVB Version: "EVB_VERSION" -- "STRING_EOL


#define BSP_HEADER       STRING_EOL"-- Board: "BOARD_NAME " -- "STRING_EOL \
                         VERSION_INFO \
                        "-- Compiled: "__DATE__" "__TIME__" -- "STRING_EOL
/*****MG 0726 add******/
#define BOARD_PATCH       "1.39.1.3"  //SDK patch version or Versions with breaking changes

#define VERSION_DEV_TYPE     MODULE_DEV_TYPE"_"CHIP_NAME    //(Get_Enable_M001() == 0) ? "M013_EC616" : "M001_EC616"
                           //(Get_Enable_M001() == 0) ? M013_VERSION : M001_VERSION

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
/*****MG 0726 add******/
//uint8_t* getNewBuildInfo(void);
/*****MG 0726 end******/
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
uint8_t* getBuildInfoFull(void);
uint8_t getChipIdInfuse(void);
bool isNeedModifyFlhFreq(void);

#ifdef __cplusplus
}
#endif

#endif /* BSP_H */
