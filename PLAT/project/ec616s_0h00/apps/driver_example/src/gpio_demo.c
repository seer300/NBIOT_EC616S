/****************************************************************************
 *
 * Copy right:   2017-, Copyrigths of EigenComm Ltd.
 * File name:    gpio_demo.c
 * Description:  EC616S GPIO driver example entry source file
 * History:      Rev1.0   2018-07-17
 *
 ****************************************************************************/
#include <stdio.h>
#include "pad_ec616s.h"
#include "gpio_ec616s.h"
#include "ic_ec616s.h"

/*
   This project demotrates the usage of GPIO, in this example, we'll toggle a LED on each button's press
 */

/*
   There's gap between GPIO names in pinmux table given in datasheet and actual paramters used in GPIO API.

   The pinmux table turns out to be like this:

   Pad name            Pad off            AltFunc0          AltFunc1          AltFunc2          ...     AltFunc7
    GPIO0                 11                GPIO0          SPI0_SSn1          UART2_RXD         ...
    GPIO1                 12                GPIO2                             UART2_TXD         ...
    ...                   ...                ...             ...                ...             ...       ...
    GPIO16                21                GPIO16         UART1_RTSn         SPI0_SSn0
    GPIO17                27                GPIO17         I2C1_SCL

   You can see GPIO is indexed sequentially from 0 to max GPIO numbers in pinmux table, however one GPIO instance can only control max 16 GPIOs.

   Suppose the prototype of GPIO API is:
   void GPIO_PinConfig(uint32_t port, uint16_t pin, const gpio_pin_config_t *config);

   The fomula to deduce GPIO API parameters from GPIO index is:

   port = Index / 16
   pin  = Index % 16

   Example:
   To configure GPIO0, index is 0, port = 0 / 16 = 0, pin = 0 % 16 = 0;
   To configure GPIO17, index is 17, port = 17 / 16 = 1, pin = 17 % 16 = 1;
 */

/** \brief Button location */
#define BUTTON_GPIO_INSTANCE     (0)
#define BUTTON_GPIO_PIN          (1)
#define BUTTON_PAD_INDEX         (12)
#define BUTTON_PAD_ALT_FUNC      (PAD_MuxAlt0)

/** \brief LED location */
#define LED_GPIO_INSTANCE        (0)
#define LED_GPIO_PIN             (5)
#define LED_PAD_INDEX            (16)
#define LED_PAD_ALT_FUNC         (PAD_MuxAlt0)

/** \brief BUTTON press count, LED is toggled on each button's press */
static volatile int gpioInterruptCount = 0;

/**
  \fn          void GPIO_ISR()
  \brief       GPIO interrupt service routine
  \return
*/
void GPIO_ISR()
{
    //Save current irq mask and diable whole port interrupts to get rid of interrupt overflow
    uint16_t portIrqMask = GPIO_SaveAndSetIRQMask(BUTTON_GPIO_INSTANCE);

    if (GPIO_GetInterruptFlags(BUTTON_GPIO_INSTANCE) & (1 << BUTTON_GPIO_PIN))
    {
        gpioInterruptCount++;
        GPIO_ClearInterruptFlags(BUTTON_GPIO_INSTANCE, 1 << BUTTON_GPIO_PIN);
    }

    GPIO_RestoreIRQMask(BUTTON_GPIO_INSTANCE, portIrqMask);
}

void GPIO_ExampleEntry(void)
{
    printf("GPIO Example Start\r\n");

    // GPIO function select
    pad_config_t padConfig;
    PAD_GetDefaultConfig(&padConfig);

    padConfig.pullSelect = PAD_PullInternal;
    padConfig.pullUpEnable = PAD_PullUpEnable;
    padConfig.mux = BUTTON_PAD_ALT_FUNC;
    PAD_SetPinConfig(BUTTON_PAD_INDEX, &padConfig);

    padConfig.mux = LED_PAD_ALT_FUNC;
    PAD_SetPinConfig(LED_PAD_INDEX, &padConfig);

    // LED pin config
    gpio_pin_config_t config;
    config.pinDirection = GPIO_DirectionOutput;
    config.misc.initOutput = 1;

    GPIO_PinConfig(LED_GPIO_INSTANCE, LED_GPIO_PIN, &config);

    // Button pin config
    config.pinDirection = GPIO_DirectionInput;
    config.misc.interruptConfig = GPIO_InterruptRisingEdge;

    GPIO_PinConfig(BUTTON_GPIO_INSTANCE, BUTTON_GPIO_PIN, &config);

    // Enable IRQ
    XIC_SetVector(PXIC_Gpio_IRQn, GPIO_ISR);
    XIC_EnableIRQ(PXIC_Gpio_IRQn);

    while(1)
    {
        if (gpioInterruptCount & 0x1)
        {
            GPIO_PinWrite(LED_GPIO_INSTANCE, 1 << LED_GPIO_PIN, 1 << LED_GPIO_PIN);
        }
        else
        {
            GPIO_PinWrite(LED_GPIO_INSTANCE, 1 << LED_GPIO_PIN, 0);
        }
    }
}

