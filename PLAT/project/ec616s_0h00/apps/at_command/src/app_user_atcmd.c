#include "app.h"

#include "string.h"
#include "bsp.h"
#include "bsp_custom.h"
#include "ostask.h"
#include "debug_log.h"
#include "plat_config.h"
#include "FreeRTOS.h"
#include "at_def.h"
#include "at_api.h"
#include "mw_config.h"
#include "hal_uart_atcmd.h"

#include "ps_lib_api.h"

#include "app_user_atcmd.h" 

#if defined(FEATURE_CTCC_DM_ENABLE) || defined(FEATURE_CUCC_DM_ENABLE) || defined(FEATURE_CMCC_DM_ENABLE)
#include "autoreg_common.h"
#endif

#if (USE_MCU == MCU_EC616S)
#include "slpman_ec616s.h"
#include "timer_ec616s.h"
#include "adc_ec616s.h"
#else 
#include "slpman_ec616s.h"
#include "timer_ec616s.h"
#include "adc_ec616s.h"
#include "pad_ec616s.h"
#endif

#include "osasys.h"
#include "hal_adc.h"

/** \brief TEST location */
#define TEST_GPIO_INSTANCE        (0)
#define TEST_GPIO_PIN             (12)
#define TEST_PAD_INDEX            (11+TEST_GPIO_PIN)
#define TEST_PAD_ALT_FUNC         (PAD_MuxAlt0)

/** \brief INPUT location */
#define INPUT_GPIO_INSTANCE        (0)
#define INPUT_GPIO_PIN             (13)
#define INPUT_PAD_INDEX            (11+INPUT_GPIO_PIN)
#define INPUT_PAD_ALT_FUNC         (PAD_MuxAlt0)

#define AT24C02_ADDR	(0xA0>>1)

#define RetCheck(cond, v1)                  \
do{                                         \
    if (cond == ARM_DRIVER_OK)              \
    {                                       \
        user_printf("%s OK\n", (v1));            \
    } else {                                \
        user_printf("%s Failed !!!\n", (v1));    \
    }                                       \
}while(FALSE)

/** \brief PWM1 initial duty cycle percent */
#define PWM1_INIT_DUTY_CYCLE_PERCENT      (25)
/** \brief TIMER/PWM Alt function select */
#define PWM1_OUT_ALT_SEL                  (PAD_MuxAlt5)
/** \brief TIMER/PWM out pin */
#define PWM1_OUT_PIN                      (0)
/** \brief PWM1 clock id for clock configuration */
#define PWM1_CLOCK_ID                     (GPR_TIMER1FuncClk)
/** \brief PWM1 clock source select */
#define PWM1_CLOCK_SOURCE                 (GPR_TIMER1ClkSel_26M)
/** \brief TIMER instance for PWM1 output */
#define PWM1_INSTANCE                     (1)

/** \brief PWM1 initial duty cycle percent */
#define PWM4_INIT_DUTY_CYCLE_PERCENT      (75)
/** \brief TIMER/PWM Alt function select */
#define PWM4_OUT_ALT_SEL                  (PAD_MuxAlt5)
/** \brief TIMER/PWM out pin */
#define PWM4_OUT_PIN                      (9)
/** \brief PWM1 clock id for clock configuration */
#define PWM4_CLOCK_ID                     (GPR_TIMER4FuncClk)
/** \brief PWM1 clock source select */
#define PWM4_CLOCK_SOURCE                 (GPR_TIMER4ClkSel_26M)
/** \brief TIMER instance for PWM1 output */
#define PWM4_INSTANCE                     (4)

/** \brief PWM1 initial duty cycle percent */
#define PWM5_INIT_DUTY_CYCLE_PERCENT      (25)
/** \brief TIMER/PWM Alt function select */
#define PWM5_OUT_ALT_SEL                  (PAD_MuxAlt5)
/** \brief TIMER/PWM out pin */
#define PWM5_OUT_PIN                      (10)
/** \brief PWM1 clock id for clock configuration */
#define PWM5_CLOCK_ID                     (GPR_TIMER5FuncClk)
/** \brief PWM1 clock source select */
#define PWM5_CLOCK_SOURCE                 (GPR_TIMER5ClkSel_26M)
/** \brief TIMER instance for PWM1 output */
#define PWM5_INSTANCE                     (5)

/** \brief TIMER instance for PWM duty cycle control */
#define TIMER0_INSTANCE                   (0)
/** \brief TIMER clock id for clock configuration */
#define TIMER0_CLOCK_ID                   (GPR_TIMER0FuncClk)
/** \brief TIMER clock source select */
#define TIMER0_CLOCK_SOURCE               (GPR_TIMER0ClkSel_32K)
/** \brief TIMER instance IRQ number */
#define TIMER0_INSTANCE_IRQ               (PXIC_Timer0_IRQn)

/** \brief SPI data width */
#define TRANFER_DATA_WIDTH_8_BITS        (8)
#define TRANFER_DATA_WIDTH_16_BITS       (16)
#define TRANSFER_DATA_WIDTH              TRANFER_DATA_WIDTH_8_BITS

osThreadId_t gpio_test_task_handle;
const osThreadAttr_t gpioTestTask_attributes = {
  .name = "gpioTestTask",
  .priority = (osPriority_t) osPriorityBelowNormal7,//osPriorityBelowNormal2,
  .stack_size = 2048///128 * 4
};

osThreadId_t user_atcmd_task_handle;
const osThreadAttr_t userAtCmdTask_attributes = {
  .name = "userAtCmdTask",
  .priority = (osPriority_t) osPriorityBelowNormal2,
  .stack_size = 1024///128 * 4
};

/* Definitions for userAtCmdSemHandle */
osSemaphoreId_t userAtCmdSemHandle;
const osSemaphoreAttr_t userAtCmdSem_attributes = {
  .name = "userAtCmdSem"
};

uint32_t at_cmd;
uint8_t  b_gpio_input;
uint8_t  at_param[64];
uint8_t  at_param_length;
uint8_t	 b_test_init = 0;
uint8_t  gpio_port = 0;
uint8_t  gpio_number = 0;
uint8_t  b_adc_print = 0;
uint8_t  b_gpio_toggle = 0;

static volatile uint32_t conversionDone = 0;
static volatile uint32_t aio1ChannelResult = 0;
static volatile uint32_t aio2ChannelResult = 0;
static volatile uint32_t aio3ChannelResult = 0;
static volatile uint32_t aio4ChannelResult = 0;
static volatile uint32_t *pResult;

uint8_t adc_channel;

extern ARM_DRIVER_I2C Driver_I2C0;
static ARM_DRIVER_I2C   *i2cDrvInstance = &CREATE_SYMBOL(Driver_I2C, 0);


/** \brief driver instance declare */
//extern ARM_DRIVER_SPI Driver_SPI0;
//static ARM_DRIVER_SPI   *spiMasterDrv = &CREATE_SYMBOL(Driver_SPI, 0);
//static ARM_DRIVER_SPI   *spiMasterDrv = &Driver_SPI0;
//static ARM_DRIVER_SPI   *spi0 = &Driver_SPI0;

//static __ALIGNED(4) uint8_t master_buffer_out[32];
//static __ALIGNED(4) uint8_t master_buffer_in[32];

uint8_t b_timer0_int = 0;
uint8_t b_enable_debug = 0;

uint8_t gpio4_5[] 	= "PIN38(GPIO4),PIN39(GPIO5)";
uint8_t gpio2_3[] 	= "PIN28(GPIO2),PIN29(GPIO3)";
uint8_t gpio1_rst[] = "PIN7(GPIO1) ,PIN15(RST)";
uint8_t gpio14_18[]	= "PIN3(GPIO14),PIN2(GPIO18)";
uint8_t gpio11_15[]	= "PIN4(GPIO11),PIN5(GPIO15)";
uint8_t gpio16_19[]	= "PIN6(GPIO16),PIN8(GPIO19)";
uint8_t gpio_info[200] = {0};

extern ARM_DRIVER_USART Driver_USART0;

#if (USE_MCU == MCU_EC616S)
void gpio_all_init(void)
{
//	uint8_t i;

    user_printf("MCU_EC616S gpio_all_init\r\n");

    // GPIO function select
    pad_config_t padConfig;
    PAD_GetDefaultConfig(&padConfig);

	// TEST pin pad config
    padConfig.mux = TEST_PAD_ALT_FUNC;
	PAD_SetPinConfig(0+11, &padConfig);	
	PAD_SetPinConfig(1+11, &padConfig);	
	PAD_SetPinConfig(2+11, &padConfig);	
	PAD_SetPinConfig(3+11, &padConfig);	
	PAD_SetPinConfig(4+11, &padConfig);	
	PAD_SetPinConfig(5+11, &padConfig);	
	PAD_SetPinConfig(6+11, &padConfig);	
	PAD_SetPinConfig(7+11, &padConfig);	
	PAD_SetPinConfig(8+11, &padConfig);	
	PAD_SetPinConfig(9+11, &padConfig);
	PAD_SetPinConfig(10+11, &padConfig);	
	PAD_SetPinConfig(11+11, &padConfig);	
	PAD_SetPinConfig(12+11, &padConfig);	
	PAD_SetPinConfig(13+11, &padConfig);	
//	PAD_SetPinConfig(14+11, &padConfig);	
//	PAD_SetPinConfig(15+11, &padConfig);	

    // TEST pin config
    gpio_pin_config_t config;
    config.pinDirection = GPIO_DirectionOutput;
    config.misc.initOutput = 1;

	GPIO_PinConfig(0, 0, &config);
	GPIO_PinConfig(0, 1, &config);
	GPIO_PinConfig(0, 2, &config);
	GPIO_PinConfig(0, 3, &config);
	GPIO_PinConfig(0, 4, &config);
	GPIO_PinConfig(0, 5, &config);
	GPIO_PinConfig(0, 6, &config);
	GPIO_PinConfig(0, 7, &config);
	GPIO_PinConfig(0, 8, &config);
	GPIO_PinConfig(0, 9, &config);
	GPIO_PinConfig(0, 10, &config);
	GPIO_PinConfig(0, 11, &config);
	GPIO_PinConfig(0, 12, &config);
	GPIO_PinConfig(0, 13, &config);
//	GPIO_PinConfig(0, 14, &config);
//	GPIO_PinConfig(0, 15, &config);
}
#else
void gpio_all_init_org(void)
{
//	uint8_t i;

    user_printf("MCU_EC616 gpio_all_init\r\n");

    // GPIO function select
    pad_config_t padConfig;
    PAD_GetDefaultConfig(&padConfig);

	// TEST pin pad config
    padConfig.mux = PAD_MuxAlt0;
	PAD_SetPinConfig(1+11, &padConfig);	
	PAD_SetPinConfig(2+11, &padConfig);	
	PAD_SetPinConfig(3+11, &padConfig);	
	PAD_SetPinConfig(4+11, &padConfig);	
	PAD_SetPinConfig(5+11, &padConfig);	
	PAD_SetPinConfig(7+11, &padConfig);	
	PAD_SetPinConfig(11+11, &padConfig);	
	PAD_SetPinConfig(14+11, &padConfig);	
	PAD_SetPinConfig(15+11, &padConfig);	
	PAD_SetPinConfig(16+11, &padConfig);	
	PAD_SetPinConfig(19+11, &padConfig);	

    // TEST pin config
    gpio_pin_config_t config;
    config.pinDirection = GPIO_DirectionOutput;
    config.misc.initOutput = 1;
	GPIO_PinConfig(0, 1, &config);
	GPIO_PinConfig(0, 2, &config);
	GPIO_PinConfig(0, 3, &config);
	GPIO_PinConfig(0, 4, &config);
	GPIO_PinConfig(0, 5, &config);
	GPIO_PinConfig(0, 7, &config);
	GPIO_PinConfig(0, 11, &config);
	GPIO_PinConfig(0, 14, &config);
	GPIO_PinConfig(0, 15, &config);
	GPIO_PinConfig(1, 0, &config);///16
//	GPIO_PinConfig(1, 1, &config);
//	GPIO_PinConfig(1, 2, &config);
	GPIO_PinConfig(1, 3, &config);///19

}

void gpio_all_init(void)
{
//	uint8_t i;

    user_printf("MCU_EC616 gpio_all_init\r\n");

    // GPIO function select
    pad_config_t padConfig;
    PAD_GetDefaultConfig(&padConfig);

	// output pin pad config
    padConfig.mux = PAD_MuxAlt0;
	PAD_SetPinConfig(1+11, &padConfig);//GPIO1
	PAD_SetPinConfig(3+11, &padConfig);//GPIO3
	PAD_SetPinConfig(4+11, &padConfig);//GPIO4
	PAD_SetPinConfig(11+11, &padConfig);//GPIO11

	//swclk swdio output pin pad config
    padConfig.mux = PAD_MuxAlt7;
	PAD_SetPinConfig(9, &padConfig);//GPIO18	
	PAD_SetPinConfig(10, &padConfig);//GPIO19

    // output pin config
    gpio_pin_config_t config;
    config.pinDirection = GPIO_DirectionOutput;
    config.misc.initOutput = 1;
	GPIO_PinConfig(0, 1, &config);
	GPIO_PinConfig(0, 3, &config);
	GPIO_PinConfig(0, 4, &config);
	GPIO_PinConfig(0, 11, &config);
	GPIO_PinConfig(1, 2, &config);
	GPIO_PinConfig(1, 3, &config);
	
	// INPUT pin pad config
    padConfig.pullSelect = PAD_PullInternal;
    padConfig.pullUpEnable = PAD_PullUpEnable;
    padConfig.mux = INPUT_PAD_ALT_FUNC;
    PAD_SetPinConfig(2+11, &padConfig);
    PAD_SetPinPullConfig(2+11, PAD_InternalPullUp);
    PAD_SetPinConfig(5+11, &padConfig);
    PAD_SetPinPullConfig(5+11, PAD_InternalPullUp);
    PAD_SetPinConfig(23, &padConfig);//GPIO14
    PAD_SetPinPullConfig(23, PAD_InternalPullUp);
    PAD_SetPinConfig(24, &padConfig);//GPIO15
    PAD_SetPinPullConfig(24, PAD_InternalPullUp);
    PAD_SetPinConfig(21, &padConfig);//GPIO16
    PAD_SetPinPullConfig(21, PAD_InternalPullUp);

	// INPUT pin config
    config.pinDirection = GPIO_DirectionInput;
    config.misc.interruptConfig = GPIO_InterruptRisingEdge;
    GPIO_PinConfig(0, 2, &config);
    GPIO_PinConfig(0, 5, &config);
	GPIO_PinConfig(0, 14, &config);
    GPIO_PinConfig(0, 15, &config);
	GPIO_PinConfig(1, 0, &config);
}

void gpio_singleOut_init(int gpioNum)
{
//	uint8_t i;

    user_printf("MCU_EC616 gpio_single_init\r\n");
    // GPIO function select
    pad_config_t padConfig;
    PAD_GetDefaultConfig(&padConfig);

	// output pin pad config
    padConfig.mux = PAD_MuxAlt0;
    if((gpioNum <= 7)||(gpioNum == 11))
	PAD_SetPinConfig(gpioNum+11, &padConfig);

    // output pin config
    gpio_pin_config_t config;
    config.pinDirection = GPIO_DirectionOutput;
    config.misc.initOutput = 1;
    if((gpioNum <= 7)||(gpioNum == 11))
	{
	    GPIO_PinConfig(0, gpioNum, &config);
    }
	
}




#endif

void test_wakeup_pin_init(void)
{
	// GPIO function select
    pad_config_t padConfig;
    PAD_GetDefaultConfig(&padConfig);

	// TEST pin pad config
    padConfig.mux = 0;
    PAD_SetPinConfig(2+11, &padConfig);

    // TEST pin config
    gpio_pin_config_t config;
    config.pinDirection = GPIO_DirectionOutput;
    config.misc.initOutput = 1;
    GPIO_PinConfig(0, 2, &config);
}

uint8_t is_enable_debug(void)
{
	return b_enable_debug;
}

void enable_debug_set(uint8_t value)
{
	b_enable_debug = value;
	atUartPrint("b_enable_debug = %d\r\n",b_enable_debug);
}

CmsRetId gpio_test_handle(uint32_t gpio_port_output, uint16_t gpio_number_output,uint32_t gpio_port_input, uint16_t gpio_number_input)
{
	uint32_t pin_read;

	GPIO_PinWrite(gpio_port_output, 1 << gpio_number_output, 0);
	osDelay(1);
	pin_read = GPIO_PinRead(gpio_port_input,gpio_number_input);
	user_printf("(2)pin_read = %d\r\n",pin_read);
	if(pin_read == 0)
	{
		user_printf("read low level ok.\r\n");
	}
	else
	{
		user_printf("read low level fail.\r\n");
		return 2;
	}

	GPIO_PinWrite(gpio_port_output, 1 << gpio_number_output, 1 << gpio_number_output);
	osDelay(1);
	pin_read = GPIO_PinRead(gpio_port_input,gpio_number_input);
	user_printf("(1)pin_read = %d\r\n",pin_read);
	if(pin_read == 1)
	{
		user_printf("read high level ok.\r\n");
	}
	else
	{
		user_printf("read high level fail.\r\n");
		return 1;
	}

	return 0;
}

void gpio_test_init(void)
{
    user_printf("gpio_test_init\r\n");

    // GPIO function select
    pad_config_t padConfig;
    PAD_GetDefaultConfig(&padConfig);

	// INPUT pin pad config
    padConfig.pullSelect = PAD_PullInternal;
    padConfig.pullUpEnable = PAD_PullUpEnable;
    padConfig.mux = INPUT_PAD_ALT_FUNC;
    PAD_SetPinConfig(INPUT_PAD_INDEX, &padConfig);
    PAD_SetPinPullConfig(INPUT_PAD_INDEX, PAD_InternalPullUp);

	// TEST pin pad config
    padConfig.mux = TEST_PAD_ALT_FUNC;
    PAD_SetPinConfig(TEST_PAD_INDEX, &padConfig);

    // TEST pin config
    gpio_pin_config_t config;
    config.pinDirection = GPIO_DirectionOutput;
    config.misc.initOutput = 1;
    GPIO_PinConfig(TEST_GPIO_INSTANCE, TEST_GPIO_PIN, &config);

    // INPUT pin config
    config.pinDirection = GPIO_DirectionInput;
    config.misc.interruptConfig = GPIO_InterruptRisingEdge;
    GPIO_PinConfig(INPUT_GPIO_INSTANCE, INPUT_GPIO_PIN, &config);

    // Enable IRQ
//    XIC_SetVector(PXIC_Gpio_IRQn, gpio_input_handle);
//    XIC_EnableIRQ(PXIC_Gpio_IRQn);

//    while(1)
//    {
//        if (gpioInterruptCount & 0x1)
//        {
//            GPIO_PinWrite(LED_GPIO_INSTANCE, 1 << LED_GPIO_PIN, 1 << LED_GPIO_PIN);
//        }
//        else
//        {
//            GPIO_PinWrite(LED_GPIO_INSTANCE, 1 << LED_GPIO_PIN, 0);
//        }
//    }
}

void i2c_test_init(void)
{
    int32_t ret;
//    uint16_t regVal, exponent, fraction;

    // Initialize with callback
    ret = i2cDrvInstance->Initialize(NULL);
    RetCheck(ret, "initialize");

    // Power on
    ret = i2cDrvInstance->PowerControl(ARM_POWER_FULL);
    RetCheck(ret, "Power on");

    // Configure I2C bus
    ret = i2cDrvInstance->Control(ARM_I2C_BUS_SPEED, ARM_I2C_BUS_SPEED_STANDARD);
    RetCheck(ret, "Config bus");

    ret = i2cDrvInstance->Control(ARM_I2C_BUS_CLEAR, 0);
    RetCheck(ret, "Clear bus");

    // Check device id
//    regVal = OPT3001_ReadReg(OPT3001_REG_DEVICE_ID);

//    printf("Device ID=%x\r\n", regVal);

//    OPT3001_Config(CONFIG_ENABLE_CONTINUOUS);

//    while(1)
//    {
//        // check if sensor data ready
//        while(1)
//        {
//            printf("check sensor data ready\n");
//            regVal = OPT3001_ReadReg(OPT3001_REG_CONFIGURATION);
//            if(regVal & CONFIG_CRF_Msk)
//            {
//                printf("sensor data ready\r\n");
//                break;
//            }
//            delay_us(100000);
//        }
//        // read result out
//        regVal = OPT3001_ReadReg(OPT3001_REG_RESULT);

//        // convert result to LUX
//        fraction = regVal & 0xFFF;
//        exponent = 1 << (regVal >> 12);

//        printf("=============read lux=%d/100 =================\n", fraction * exponent);

//        delay_us(3000000);
//    }

}

void pwm1_test_init(void)
{
//    unsigned int dutyCycle = PWM1_INIT_DUTY_CYCLE_PERCENT;

    user_printf("pwm1_test_init\r\n");

    // PWM1 out pin config
    pad_config_t config;

    PAD_GetDefaultConfig(&config);
    config.pullSelect = PAD_PullInternal;
    config.pullUpEnable = PAD_PullUpEnable;
    config.mux = PWM1_OUT_ALT_SEL;
    PAD_SetPinConfig(PWM1_OUT_PIN, &config);

    // Config PWM1 clock, source from 26MHz and divide by 1
    CLOCK_SetClockSrc(PWM1_CLOCK_ID, PWM1_CLOCK_SOURCE);
    CLOCK_SetClockDiv(PWM1_CLOCK_ID, 1);

    TIMER_DriverInit();

    timer_pwm_config_t pwmConfig;
    pwmConfig.pwmFreq_HZ = 2000;
    pwmConfig.srcClock_HZ = GPR_GetClockFreq(PWM1_CLOCK_ID);  // 26MHz
    pwmConfig.dutyCyclePercent = PWM1_INIT_DUTY_CYCLE_PERCENT;

    TIMER_SetupPwm(PWM1_INSTANCE, &pwmConfig);

    TIMER_Start(PWM1_INSTANCE);
}

void pwm4_test_init(void)
{
//    unsigned int dutyCycle = PWM4_INIT_DUTY_CYCLE_PERCENT;

    user_printf("pwm4_test_init\r\n");

    // PWM1 out pin config
    pad_config_t config;

    PAD_GetDefaultConfig(&config);
//    config.pullSelect = PAD_PullInternal;
//    config.pullUpEnable = PAD_PullUpEnable;
    config.mux = PWM4_OUT_ALT_SEL;
    PAD_SetPinConfig(PWM4_OUT_PIN, &config);

    // Config PWM1 clock, source from 26MHz and divide by 1
    CLOCK_SetClockSrc(PWM4_CLOCK_ID, PWM4_CLOCK_SOURCE);
    CLOCK_SetClockDiv(PWM4_CLOCK_ID, 1);

    TIMER_DriverInit();

    timer_pwm_config_t pwmConfig;
    pwmConfig.pwmFreq_HZ = 1000;
    pwmConfig.srcClock_HZ = GPR_GetClockFreq(PWM4_CLOCK_ID);  // 26MHz
    pwmConfig.dutyCyclePercent = PWM4_INIT_DUTY_CYCLE_PERCENT;

    TIMER_SetupPwm(PWM4_INSTANCE, &pwmConfig);

//    TIMER_Start(PWM4_INSTANCE);
}

void pwm5_test_init(void)
{
//    unsigned int dutyCycle = PWM5_INIT_DUTY_CYCLE_PERCENT;

    user_printf("pwm5_test_init\r\n");

    // PWM1 out pin config
    pad_config_t config;

    PAD_GetDefaultConfig(&config);
//    config.pullSelect = PAD_PullInternal;
//    config.pullUpEnable = PAD_PullUpEnable;
    config.mux = PWM5_OUT_ALT_SEL;
    PAD_SetPinConfig(PWM5_OUT_PIN, &config);

    // Config PWM1 clock, source from 26MHz and divide by 1
    CLOCK_SetClockSrc(PWM5_CLOCK_ID, PWM5_CLOCK_SOURCE);
    CLOCK_SetClockDiv(PWM5_CLOCK_ID, 1);

    TIMER_DriverInit();

    timer_pwm_config_t pwmConfig;
    pwmConfig.pwmFreq_HZ = 1000;
    pwmConfig.srcClock_HZ = GPR_GetClockFreq(PWM5_CLOCK_ID);  // 26MHz
    pwmConfig.dutyCyclePercent = PWM5_INIT_DUTY_CYCLE_PERCENT;

    TIMER_SetupPwm(PWM5_INSTANCE, &pwmConfig);

//    TIMER_Start(PWM5_INSTANCE);
}

/**
  \fn          void ADC_Aio1ChannelCallback()
  \brief       Aio1 channel callback
  \return
*/
void ADC_Aio1ChannelCallback(uint32_t result)
{
    conversionDone |= ADC_ChannelAio1;
    aio1ChannelResult = result;
}

/**
  \fn          void ADC_Aio2ChannelCallback()
  \brief       Aio2 channel callback
  \return
*/
void ADC_Aio2ChannelCallback(uint32_t result)
{
    conversionDone |= ADC_ChannelAio2;
    aio2ChannelResult = result;
}

/**
  \fn          void ADC_Aio3ChannelCallback()
  \brief       Aio3 channel callback
  \return
*/
void ADC_Aio3ChannelCallback(uint32_t result)
{
    conversionDone |= ADC_ChannelAio3;
    aio3ChannelResult = result;
}

/**
  \fn          void ADC_Aio4ChannelCallback()
  \brief       Aio4 channel callback
  \return
*/
void ADC_Aio4ChannelCallback(uint32_t result)
{
    conversionDone |= ADC_ChannelAio4;
    aio4ChannelResult = result;
}

void adc1_test_init(void)
{
    adc_config_t adcConfig;

    user_printf("adc1_test_init ******\r\n");

    ADC_GetDefaultConfig(&adcConfig);

    adcConfig.channelConfig.aioResDiv = ADC_AioResDivRatio1;
    ADC_ChannelInit(ADC_ChannelAio1, ADC_UserAPP, &adcConfig, ADC_Aio1ChannelCallback);
}

void adc2_test_init(void)
{
    adc_config_t adcConfig;

    user_printf("adc2_test_init ******\r\n");

    ADC_GetDefaultConfig(&adcConfig);

    adcConfig.channelConfig.aioResDiv = ADC_AioResDivRatio1;
    ADC_ChannelInit(ADC_ChannelAio2, ADC_UserAPP, &adcConfig, ADC_Aio2ChannelCallback);
}

void adc3_test_init(void)
{
    adc_config_t adcConfig;

    user_printf("adc3_test_init ******\r\n");

    ADC_GetDefaultConfig(&adcConfig);

    adcConfig.channelConfig.aioResDiv = ADC_AioResDivRatio1;
    ADC_ChannelInit(ADC_ChannelAio3, ADC_UserAPP, &adcConfig, ADC_Aio3ChannelCallback);
}

void adc4_test_init(void)
{
    adc_config_t adcConfig;

    user_printf("adc4_test_init\r\n");

    ADC_GetDefaultConfig(&adcConfig);

    adcConfig.channelConfig.aioResDiv = ADC_AioResDivRatio1;
    ADC_ChannelInit(ADC_ChannelAio4, ADC_UserAPP, &adcConfig, ADC_Aio4ChannelCallback);
}

void spi0_cs_init(void)
{
    user_printf("spi0_cs_init\r\n");

    // GPIO function select
    pad_config_t padConfig;
    PAD_GetDefaultConfig(&padConfig);

	// TEST pin pad config
    padConfig.mux = TEST_PAD_ALT_FUNC;
//	PAD_SetPinConfig(0+11, &padConfig);	
//	PAD_SetPinConfig(1+11, &padConfig);	
//	PAD_SetPinConfig(2+11, &padConfig);	
	PAD_SetPinConfig(3+11, &padConfig);	
//	PAD_SetPinConfig(4+11, &padConfig);	
//	PAD_SetPinConfig(5+11, &padConfig);	
//	PAD_SetPinConfig(6+11, &padConfig);	
//	PAD_SetPinConfig(7+11, &padConfig);	
//	PAD_SetPinConfig(8+11, &padConfig);	
//	PAD_SetPinConfig(9+11, &padConfig);
//	PAD_SetPinConfig(10+11, &padConfig);	
//	PAD_SetPinConfig(11+11, &padConfig);	
//	PAD_SetPinConfig(12+11, &padConfig);	
//	PAD_SetPinConfig(13+11, &padConfig);	
//	PAD_SetPinConfig(14+11, &padConfig);	
//	PAD_SetPinConfig(15+11, &padConfig);	

    // TEST pin config
    gpio_pin_config_t config;
    config.pinDirection = GPIO_DirectionOutput;
    config.misc.initOutput = 1;

//	GPIO_PinConfig(0, 0, &config);
//	GPIO_PinConfig(0, 1, &config);
//	GPIO_PinConfig(0, 2, &config);
	GPIO_PinConfig(0, 3, &config);
//	GPIO_PinConfig(0, 4, &config);
//	GPIO_PinConfig(0, 5, &config);
//	GPIO_PinConfig(0, 6, &config);
//	GPIO_PinConfig(0, 7, &config);
//	GPIO_PinConfig(0, 8, &config);
//	GPIO_PinConfig(0, 9, &config);
//	GPIO_PinConfig(0, 10, &config);
//	GPIO_PinConfig(0, 11, &config);
//	GPIO_PinConfig(0, 12, &config);
//	GPIO_PinConfig(0, 13, &config);
//	GPIO_PinConfig(0, 14, &config);
//	GPIO_PinConfig(0, 15, &config);
}

void spi0_test_init_org(void)
{
	
}
//{
//    int32_t ret;

//    memset(master_buffer_in, 0, sizeof(master_buffer_in));

//	master_buffer_out[0] = 0x90;
//	master_buffer_out[1] = 0x00;
//	master_buffer_out[2] = 0x00;
//	master_buffer_out[3] = 0x00;
//	master_buffer_out[4] = 0xFF;
//	master_buffer_out[5] = 0xFF;

//    user_printf("spi0_test_init\r\n");

//    // Initialize master spi
//    ret = spiMasterDrv->Initialize(NULL);
//    RetCheck(ret, "Initialize master");
//    // Power on
//    ret = spiMasterDrv->PowerControl(ARM_POWER_FULL);
//    RetCheck(ret, "Power on master");

//    // Configure master spi bus
//    ret = spiMasterDrv->Control(ARM_SPI_MODE_MASTER | ARM_SPI_CPOL1_CPHA1 | ARM_SPI_DATA_BITS(TRANSFER_DATA_WIDTH) |
//                                  ARM_SPI_MSB_LSB | ARM_SPI_SS_MASTER_UNUSED, 200000U);

//    RetCheck(ret, "Configure master bus");

//	spi0_cs_init();

//	//GPIO_PinWrite(0, 1 << 3, 0);
//    //spiMasterDrv->Transfer(master_buffer_out, master_buffer_in, 8);
//	//GPIO_PinWrite(0, 1 << 3, 1 << 3);	
//}

void spi0_test_init(void)
{
	
}
//{
//    int32_t ret;

//	spi0_cs_init();

//    memset(master_buffer_in, 0, sizeof(master_buffer_in));

//	master_buffer_out[0] = 0x11;
//	master_buffer_out[1] = 0x22;
//	master_buffer_out[2] = 0x33;
//	master_buffer_out[3] = 0x44;
//	master_buffer_out[4] = 0x55;
//	master_buffer_out[5] = 0x66;

//    user_printf("spi0_test_init\r\n");

//    // Initialize master spi
//    ret = spiMasterDrv->Initialize(NULL);
//    RetCheck(ret, "Initialize master");
//    // Power on
//    ret = spiMasterDrv->PowerControl(ARM_POWER_FULL);
//    RetCheck(ret, "Power on master");

//    // Configure master spi bus
//    ret = spiMasterDrv->Control(ARM_SPI_MODE_MASTER | ARM_SPI_CPOL1_CPHA1 | ARM_SPI_DATA_BITS(TRANSFER_DATA_WIDTH) |
//                                  ARM_SPI_MSB_LSB | ARM_SPI_SS_MASTER_UNUSED, 200000U);

//    RetCheck(ret, "Configure master bus");

//	//    spiMasterDrv->Transfer(master_buffer_out, master_buffer_in, TRANSFER_SIZE);
//	//    spiMasterDrv->Transfer(master_buffer_out, master_buffer_in, 1);
//	//	do
//	//    {
//	//        delay_us(1000);
//	//    }
//	//    while((isTransferDone == false) && --timeOut_ms);

//	//    if(timeOut_ms == 0)
//	//    {
//	//        printf("Transfer failed for timeout\n");
//	//    }
//	//    else
//	//    {
//	//    	printf("ok\r\n");
//	//    }
//}

void file_test_write(void)
{
	OSAFILE fp = NULL;
	UINT32 write_count;
	char *pwbuff;

	pwbuff = malloc(32);
		
	fp = OsaFopen(USER_NVM_FILE_NAME,"wb+");
//	fp = OsaFopen(USER_NVM_FILE_NAME,"rb+");

	if(fp == NULL)
	{
		user_printf("open file fail!!!\r\n");
		return;
	}
	else
	{
		user_printf("open file success!!!\r\n");
	}

	pwbuff[0] = 0xAA;	
	write_count = OsaFwrite(pwbuff, 1, 12, fp);

	user_printf("write_count = %d\r\n",write_count);

	free(pwbuff);
	OsaFclose(fp);
}

void file_test_write2(void)
{
	OSAFILE fp = NULL;
	UINT32 write_count;
	char *pwbuff;

	pwbuff = malloc(32);
		
	fp = OsaFopen(USER_NVM_FILE_NAME,"wb+");
//	fp = OsaFopen(USER_NVM_FILE_NAME,"rb+");

	if(fp == NULL)
	{
		user_printf("open file fail!!!\r\n");
		return;
	}
	else
	{
		user_printf("open file success!!!\r\n");
	}

	pwbuff[0] = 0xBB;	
	write_count = OsaFwrite(pwbuff, 1, 12, fp);

	user_printf("2write_count = %d\r\n",write_count);

	free(pwbuff);
	OsaFclose(fp);
}

uint8_t file_test_read(void)
{
	OSAFILE fp = NULL;
	UINT32 read_count;
	uint8_t *prbuff;

	prbuff = malloc(32);
		
	fp = OsaFopen(USER_NVM_FILE_NAME,"wb+");
//	fp = OsaFopen(USER_NVM_FILE_NAME,"rb+");

	if(fp == NULL)
	{
		user_printf("open file fail!!!\r\n");
		return 2;
	}
	else
	{
		user_printf("open file success!!!\r\n");
	}
	
	read_count  = OsaFread(prbuff,1,12,fp);

	user_printf("read_count = %d\r\n",read_count);
//	user_printf("prbuff = %s\r\n",prbuff);
	user_printf("prbuff[0] = %x\r\n",prbuff[0]);

	free(prbuff);
	OsaFclose(fp);

	if(prbuff[0] == 0xAA)
	{
		return 0;
	}
	else
	{
		return 1;
	}
}


uint8_t file_write(uint8_t *writeData,uint8_t len,uint8_t postion)
{
	OSAFILE *fp = NULL;
	UINT32 write_count;
	char *pwbuff;
    int ret = -1;
    int result = -1;

	pwbuff = malloc(32);
		
	fp = OsaFopen(USER_NVM_FILE_NAME,"wb+");

	if(fp == NULL)
	{
		user_printf("open file fail!!!\r\n");
		return ret;
	}
	else
	{
		user_printf("open file success!!!\r\n");
	}
    
	memcpy(pwbuff,writeData,len);	
    result = OsaFseek(fp, postion, SEEK_CUR);
    if(0==result)
	{
	    write_count = OsaFwrite(pwbuff, 1, len, fp);
	    user_printf("write_count = %d\r\n",write_count);
        if(write_count == len)
       {
            ret = 0;
        }
    }

	free(pwbuff);
	OsaFclose(fp);
    return ret;
}


uint8_t file_read(uint8_t *readData,uint8_t len,uint8_t postion)
{
	OSAFILE *fp = NULL;
	UINT32 read_count;
	char *prbuff;
    int ret = -1;
    int result = -1;

	prbuff = malloc(32);
		
	fp = OsaFopen(USER_NVM_FILE_NAME,"wb+");

	if(fp == NULL)
	{
		user_printf("open file fail!!!\r\n");
		return ret;
	}
	else
	{
		user_printf("open file success!!!\r\n");
	}	
    result = OsaFseek(fp, postion, SEEK_CUR);
    if(0==result)
	{
	    read_count = OsaFread(prbuff, 1, len, fp);
	    user_printf("write_count = %d\r\n",read_count);
        if(read_count == len)
       {
            memcpy(readData,prbuff,len);
            ret = 0;
        }
    }

	free(prbuff);
	OsaFclose(fp);
    return ret;
}

	/******kt change bug for bc260y 2023-2-18********start****/

uint8_t MG_file_append_write(uint8_t *writeData,uint16_t len,uint16_t postion)
{
	OSAFILE *fp = NULL;
	UINT32 write_count;
    int ret = -1;
    int result = -1;
		
	fp = OsaFopen(MG_NVM_FILE_NAME,"wb+");
	if(fp == NULL)
	{
		return ret;
	}
    
	result = OsaFseek(fp, postion, SEEK_SET);
	if( 0==result ){
		write_count = OsaFwrite(writeData, 1, len, fp);
		if(write_count == len){
			ret = 0;
		}
	}

	OsaFclose(fp);
    return ret;
}

uint8_t MG_file_read_msg_discard(uint8_t *readData,uint16_t len){
	OSAFILE *fp = NULL;
	int ret = -1;
	uint8_t *prbuff;
	UINT32 read_count;
	UINT32 new_buffer_size;
	UINT32 file_size;

	// 先用只读模式, 读取第一条数据
	fp = OsaFopen(MG_NVM_FILE_NAME,"rb");
	if(fp == NULL)
	{
		return ret;
	}
	// 若readData为NULL 说明本次调用只为了清理第一条消息无需读取
	if ( readData != NULL)
	{
		read_count = OsaFread(readData, len, 1, fp);
	}

	// 获取文件大小
	file_size = OsaFsize(fp);
	if (len >= file_size) {
        // 如果要移除的字节数大于或等于文件大小，那么直接清空文件
        OsaFclose(fp);
        OsaFremove(MG_NVM_FILE_NAME);
        return 0;
    }
	new_buffer_size = file_size - len;
	// 申请一个新的缓冲区 储存后面的数据
	prbuff = malloc(new_buffer_size);
	// 跳过第一条消息内容 读取后面内容到缓冲区
	ret = OsaFseek(fp, len, SEEK_SET);
	if ( ret == 0 ){
		read_count = OsaFread(prbuff, new_buffer_size, 1, fp);
		OsaFclose(fp);
	}else{
		OsaFclose(fp);
		free(prbuff);
		return ret;
	}
	// 将缓冲区内容重新写入文件
	OsaFremove(MG_NVM_FILE_NAME);
	fp = OsaFopen(MG_NVM_FILE_NAME,"wb+");
	read_count = OsaFwrite(prbuff, 1, new_buffer_size, fp);
	if (read_count==new_buffer_size)
	{
		ret = 0;
	}

	OsaFclose(fp);
	free(prbuff);
	return ret;
}

// 写入数组到文件
void write_array_to_file(uint16_t *array) {
    OSAFILE *file = OsaFopen(MG_NVM_ARRAY_FILE, "wb");
    if (file == NULL) {
        return;
    }

    // 写入数组数据
    OsaFwrite(array, sizeof(uint16_t), 8, file);

    OsaFclose(file);
}

// 从文件中读取数组
void read_array_from_file(uint16_t *array) {
    OSAFILE *file = OsaFopen(MG_NVM_ARRAY_FILE, "rb");
    if (file == NULL) {
        return;
    }

    // 读取数组数据
    OsaFread(array, sizeof(uint16_t), 8, file);

    OsaFclose(file);
}

	uint8_t MG_file_read(uint8_t *readData,uint8_t len,uint8_t postion)
	{
		OSAFILE *fp = NULL;
		//UINT32 read_count;
		uint8_t prbuff[len];
		int ret = -1;
		int result = -1;
		//int i;	
		fp = OsaFopen(MG_NVM_FILE_NAME,"rb");
		if(fp == NULL)
		{
			return ret;
		}
		result = OsaFsize(fp);
		if(result >= len)
		{  
			memset(prbuff,0,len);
			result = OsaFseek(fp, postion, SEEK_SET);
			if(0==result)
			{
				OsaFread(prbuff, len, 1, fp);					
				memcpy(readData,prbuff,len);
				ret = 0;				
			}
		}
		else
		{
			ret = 1;
		}
		OsaFclose(fp);
		return ret;
	}

	int MG_file_size(void)
	{
		OSAFILE *fp = NULL;
		int result = -1;

		fp = OsaFopen(MG_NVM_FILE_NAME,"rb");
		if(fp == NULL)
		{
			return 0;
		}
		result = OsaFsize(fp);
		OsaFclose(fp);
		return result;
	}
	
	void MG_file_clear(void)
	{
		OsaFremove(MG_NVM_FILE_NAME);
		OsaFremove(MG_NVM_ARRAY_FILE);
	}

	/**
	 * shift_and_fill_zero: 丢弃数组第一位, 后续前移并补0
	 * by MG-PZQ 2024年7月24日
	 */
	void shift_and_fill_zero(uint16_t data_buff[8]) {
		// 从第二个元素开始，依次前移
		for (int i = 1; i < 8; i++) {
			data_buff[i - 1] = data_buff[i];
		}
		// 将最后一个位置补0
		data_buff[7] = 0;
	}
	
	/******kt change for bc260y 2023-2-18********end****/



//void file_test_read_from_int(void)
//{
//	OSAFILE fp = NULL;
//		
//	fp = OsaFopen(USER_NVM_FILE_NAME,"wb+");
//	//fp = OsaFopen(USER_NVM_FILE_NAME,"rb+");

//	if(fp == NULL)
//	{
//		read_count = 0xFF;
//		return;
//	}
//	
//	read_count  = OsaFread(file_read_buff,1,12,fp);

//	OsaFclose(fp);
//}

/**
  \fn          void Timer0_ISR()
  \brief       Timer1 interrupt service routine
  \return
*/
void Timer0_ISR()
{
    if (TIMER_GetInterruptFlags(TIMER0_INSTANCE) & TIMER_Match0InterruptFlag)
    {
//        user_printf("Timer0_ISR\r\n");
		b_timer0_int = 1;
//		file_test_read_from_int();
        TIMER_ClearInterruptFlags(TIMER0_INSTANCE, TIMER_Match0InterruptFlag);
    }
}

void timer0_init(void)
{
	user_printf("timer0_init\r\n");

    TIMER_DriverInit();

	// TIMER0 config
    // Config TIMER clock, source from 32.768KHz and divide by 1
    CLOCK_SetClockSrc(TIMER0_CLOCK_ID, TIMER0_CLOCK_SOURCE);
    CLOCK_SetClockDiv(TIMER0_CLOCK_ID, 1);

    // Config TIMER0 period as 500ms, match0 value is 16384 = 0x4000
    timer_config_t timerConfig;
    TIMER_GetDefaultConfig(&timerConfig);
    timerConfig.reloadOption = TIMER_ReloadOnMatch0;
    timerConfig.match0 = 0x4000;

    TIMER_Init(TIMER0_INSTANCE, &timerConfig);

    TIMER_InterruptConfig(TIMER0_INSTANCE, TIMER_Match0Select, TIMER_InterruptLevel);
    TIMER_InterruptConfig(TIMER0_INSTANCE, TIMER_Match1Select, TIMER_InterruptDisabled);
    TIMER_InterruptConfig(TIMER0_INSTANCE, TIMER_Match2Select, TIMER_InterruptDisabled);

    // Enable TIMER0 IRQ
    XIC_SetVector(TIMER0_INSTANCE_IRQ, Timer0_ISR);
    XIC_EnableIRQ(TIMER0_INSTANCE_IRQ);

    TIMER_Start(TIMER0_INSTANCE);
}

void userAtCmdSemRelease(uint32_t cmd,void *pdata,uint16_t length)
{
	osSemaphoreRelease(userAtCmdSemHandle);
	at_cmd = cmd;
	memcpy(at_param,pdata,length);
	at_param_length = length;
}

void number2string(uint8_t *band,uint8_t *band_string,uint8_t number)
{
	uint8_t i;
	uint8_t length;
	uint8_t pos;
		
	length = 0;
	pos = 0;
	
	for(i=0;i<number;i++)
	{
		length = sprintf((char*)&band_string[pos],"%d,",band[i]);	
		pos += length;
	}
	band_string[pos-1] = '\0';
}

void atcmd_NCCID_read(void)
{
	CHAR ccid[30] = {0};

	appGetIccidNumSync(ccid);

//	user_printf("ccid = %s\r\n",ccid);

	user_printf("\r\n+NCCID:%s\r\n\r\nOK\r\n",ccid);
}

void atcmd_NUESTATS_SET(void)
{
//	BasicCellListInfo *pBcListInfo;
	CmiDevGetBasicCellListInfoCnf *pBcListInfo;
	CmsRetId ret;


    //15. get basic cell info
    pBcListInfo = (BasicCellListInfo *)OsaAllocZeroMemory(sizeof(BasicCellListInfo));
    OsaCheck(pBcListInfo != PNULL, sizeof(BasicCellListInfo), 0, 0);
    ret = appGetECBCInfoSync(GET_NEIGHBER_CELL_ID_INFO, 2, 10, pBcListInfo);

	user_printf("\r\npBcListInfo->sCellPresent = %d\r\n",pBcListInfo->sCellPresent);
	user_printf("\r\npBcListInfo->nCellNum = %d\r\n",pBcListInfo->nCellNum);

	if(ret == NBStatusFail)
	{
		user_printf("\r\n\r\nOK\r\n");
	}
	else if(ret == NBStatusSuccess)
	{
		user_printf("\r\nNUESTATS:CELL,%d,%d,%d,%d,%d,%d,%d\r\n",
					pBcListInfo->sCellInfo.earfcn,
					pBcListInfo->sCellInfo.phyCellId,
					1,
					pBcListInfo->sCellInfo.rsrp,
					pBcListInfo->sCellInfo.rsrq,
					99,
					pBcListInfo->sCellInfo.snr);

		user_printf("\r\nOK\r\n");
	}

    OsaFreeMemory(&pBcListInfo);
}

void atcmd_TEST_set(void)
{
	uint8_t i;
	static uint8_t pwm1_state = 0;
	static uint8_t pwm4_state = 0;
	static uint8_t pwm5_state = 0;
	static uint8_t gpio_port_bk = 0;
	static uint8_t gpio_number_bk = 0;
	static uint8_t adc_channel_bk = 0;
	uint8_t  gpio_port_output = 0;
	uint8_t  gpio_number_output = 0;
	uint8_t  gpio_port_input = 0;
	uint8_t  gpio_number_input = 0;
	CmsRetId result;
	CHAR *piccid;
	uint8_t b_gpio_test = 0;
	CmsRetId result2[6];	
	uint8_t length;

	user_printf("\r\natcmd_TEST_set\r\n");

	if(b_test_init == 0)
	{
		b_test_init = 1;

		Driver_USART0.PowerControl (ARM_POWER_OFF);    // Stop USART0
		Driver_USART0.Uninitialize ();
		
		gpio_all_init();
//		pwm1_test_init();
//		pwm4_test_init();
//		pwm5_test_init();
//		adc1_test_init();
//		adc2_test_init();
//		adc3_test_init();
//		adc4_test_init();
	}

	for(i=0;i<at_param_length;i++)
	{
		user_printf("at_param[%d] = %d\r\n",i,at_param[i]);
	}

	switch(at_param[0])
	{
		case 0:
			user_printf("GPIO TEST\r\n");
			if(at_param[1]<16)
			{
				gpio_port = 0;
				gpio_number = at_param[1];
			}
			else
			{
				gpio_port = 1;
				gpio_number = at_param[1]-16;
			}

			if((gpio_port_bk != gpio_port)||(gpio_number_bk != gpio_number))
			{
				b_gpio_toggle = 1;
			}
			else if((gpio_port_bk == gpio_port)&&(gpio_number_bk == gpio_number))
			{
				if(b_gpio_toggle)
				{
					b_gpio_toggle = 0;
				}
				else
				{
					b_gpio_toggle = 1;				
				}
			}
			
			gpio_port_bk = gpio_port;
			gpio_number_bk = gpio_number;
			
			user_printf("gpio_port = %d\r\n",gpio_port);
			user_printf("gpio_number = %d\r\n",gpio_number);
			break;
		case 1:
			user_printf("PWM TEST\r\n");

			switch(at_param[1])
			{
				case 1:
					if(pwm1_state == 0)
					{	
						pwm1_state = 1;
					    TIMER_Start(PWM1_INSTANCE);
					}
					else
					{
						pwm1_state = 0;
					    TIMER_Stop(PWM1_INSTANCE);
					}
					break;
			
				case 4:
					if(pwm4_state == 0)
					{	
						pwm4_state = 1;
					    TIMER_Start(PWM4_INSTANCE);
					}
					else
					{
						pwm4_state = 0;
					    TIMER_Stop(PWM4_INSTANCE);
					}
					break;
				case 5:
					if(pwm5_state == 0)
					{	
						pwm5_state = 1;
					    TIMER_Start(PWM5_INSTANCE);
					}
					else
					{
						pwm5_state = 0;
					    TIMER_Stop(PWM5_INSTANCE);
					}
					break;
			}
			
			break;
		case 2:
			user_printf("ADC TEST\r\n");
			switch(at_param[1])
			{
				case 1:
					adc_channel = ADC_ChannelAio1;
					pResult = &aio1ChannelResult;
					break;
				case 2:
					adc_channel = ADC_ChannelAio2;
					pResult = &aio2ChannelResult;
					break;
				case 3:
					adc_channel = ADC_ChannelAio3;
					pResult = &aio3ChannelResult;
					break;
				case 4:
					adc_channel = ADC_ChannelAio4;
					pResult = &aio4ChannelResult;
					break;
			}

			if(adc_channel != adc_channel_bk)
			{
				b_adc_print = 1;
			}
			else
			{
				if(b_adc_print)
				{
					b_adc_print = 0;
				}
				else
				{
					b_adc_print = 1;
				}
			}

			adc_channel_bk = adc_channel;
			break;
		case 3:
			user_printf("SETP TEST\r\n");
			switch(at_param[1])
			{
				case 0:
					piccid = malloc(32);
					
					result = appGetIccidNumSync(piccid);
					user_printf("read iccid result = %d\r\n",result);
					if(result == CMS_RET_SUCC)
					{
						user_printf("read iccid ok.\r\n");
						user_printf("piccid = %s\r\n",piccid);
						at_reply("\r\n+TEST=STEP,%d\r\n\r\nOK\r\n",at_param[1]);
					}
					else
					{
						user_printf("read iccid fail.\r\n");
						at_reply("\r\n+TEST=STEP,%d\r\n\r\nERROR\r\n",at_param[1]);
					}

					free(piccid);
					break;
				case 1:
					result = file_test_read();
					if(result == 0)
					{
						at_reply("\r\n+TEST=STEP,%d\r\nHAVE CARIBRATION\r\nOK\r\n",at_param[1]);
						return;
					}

					b_gpio_test = 1;
										
					break;
				case 2:
					GPIO_PinWrite(0, 1 << 1, 0);				
					break;
				case 3:
					GPIO_PinWrite(0, 1 << 2, 0);
					break;
				case 4:
					file_test_write2();
					break;
				case 5:
					break;
				case 6:
					break;
				case 7:
					break;
				case 8:
					break;
				case 9:
					break;
				case 10:
					break;
				case 11:
					break;
				case 12:
					break;
				case 13:
					break;
				case 14:
					break;
				case 15:
					break;
			}

			if(b_gpio_test)
			{
				gpio_info[0] = 0;
			
				gpio_port_output = 0;
				gpio_number_output = 4;
				gpio_port_input = 0;
				gpio_number_input = 5;
				result2[0] = gpio_test_handle(gpio_port_output,gpio_number_output,
										gpio_port_input,gpio_number_input);

				gpio_port_output = 0;
				gpio_number_output = 3;
				gpio_port_input = 0;
				gpio_number_input = 2;
				result2[1] = gpio_test_handle(gpio_port_output,gpio_number_output,
										gpio_port_input,gpio_number_input);

				gpio_port_output = 1;
				gpio_number_output = 2;
				gpio_port_input = 0;
				gpio_number_input = 14;
				result2[2] = gpio_test_handle(gpio_port_output,gpio_number_output,
										gpio_port_input,gpio_number_input);

				gpio_port_output = 0;
				gpio_number_output = 11;
				gpio_port_input = 0;
				gpio_number_input = 15;
				result2[3] = gpio_test_handle(gpio_port_output,gpio_number_output,
										gpio_port_input,gpio_number_input);

				gpio_port_output = 1;
				gpio_number_output = 3;
				gpio_port_input = 1;
				gpio_number_input = 0;
				result2[4] = gpio_test_handle(gpio_port_output,gpio_number_output,
										gpio_port_input,gpio_number_input);

				if(result2[0] != 0)
				{
					strcat((char *)gpio_info,(const char*)gpio4_5);
				}
				if(result2[1] != 0)
				{
					strcat((char *)gpio_info,(const char*)gpio2_3);
				}
				if(result2[2] != 0)
				{
					strcat((char *)gpio_info,(const char*)gpio14_18);
				}
				if(result2[3] != 0)
				{
					strcat((char *)gpio_info,(const char*)gpio11_15);
				}
				if(result2[4] != 0)
				{
					strcat((char *)gpio_info,(const char*)gpio16_19);
				}

				length = strlen((const char*)gpio_info);
				
				if(length == 0)
				{
					at_reply("\r\n+TEST=STEP,%d\r\n\r\nOK\r\n",at_param[1]);
					file_test_write();
				}
				else
				{
					at_reply("\r\n+TEST=STEP,%d\r\n%s\r\nERROR\r\n",at_param[1],(char *)gpio_info);	
					file_test_write2();
				}
			}
			else
			{
				at_reply("\r\n+TEST=STEP,%d\r\n\r\nOK\r\n",at_param[1]);
			}
			break;
	}
}

void user_atcmd_task(void * argument)
{
//	GetExtCfgSetting extCfgSetting;
//	UINT8 bandNum[8];
//	UINT8 orderBand[8];
//	INT8 networkMode[8];
//	UINT8 temp[32];

	//���¶���AT���ڲ�����
//    extern uint8_t* atCmdGetIPRString(void);
//    plat_config_fs_t* fsPlatConfigPtr = BSP_GetFsPlatConfig();
//    atCmdUartChangeConfig(0, 115200, fsPlatConfigPtr->atPortFrameFormat.wholeValue, 1);

//	�ƶ���ICCID: 8986 0493 2621 9021 0987

	while(1)
	{
		osSemaphoreAcquire(userAtCmdSemHandle,osWaitForever);
		user_printf("\r\n*****user_atcmd_task()*****\r\n");

		switch(at_cmd)
		{
			case ATCMD_TEST_SET:
				atcmd_TEST_set();
				break;
			
			default:
				break;
		}
	}
}

/**
  \fn          void GPIO_ISR()
  \brief       GPIO interrupt service routine
  \return
*/
void gpio_input_handle(void)
{
    //Save current irq mask and diable whole port interrupts to get rid of interrupt overflow
    uint16_t portIrqMask = GPIO_SaveAndSetIRQMask(INPUT_GPIO_INSTANCE);

    if (GPIO_GetInterruptFlags(INPUT_GPIO_INSTANCE) & (1 << INPUT_GPIO_PIN))
    {
//        gpioInterruptCount++;
//		user_printf("***input\r\n");
		b_gpio_input = 1;
        GPIO_ClearInterruptFlags(INPUT_GPIO_INSTANCE, 1 << INPUT_GPIO_PIN);
    }

    GPIO_RestoreIRQMask(INPUT_GPIO_INSTANCE, portIrqMask);
}

void at24c02_read_test(uint8_t addr)
{
    uint8_t tempBuffer[16];
	uint8_t a;
    a = addr;

    i2cDrvInstance->MasterTransmit(AT24C02_ADDR, &a, 1, true);

    i2cDrvInstance->MasterReceive(AT24C02_ADDR, tempBuffer, 1, true);

//	user_printf("tempBuffer[0] = %x\r\n",tempBuffer[0]);
}

void gpio_test_task(void * argument)
{
	uint8_t state = 0;
	uint8_t time_cnt = 0;
//	uint32_t pin_read;
	ARM_SPI_STATUS spi_state;
//	uint8_t i;

//	i2c_test_init();
//	gpio_test_init();
//	pwm1_test_init();
//	file_test_write();
	timer0_init();
//	spi0_test_init();

	user_printf("gpio_test_task\r\n");

	while(1)
	{
		time_cnt++;
		if(time_cnt >= 100)
		{
			time_cnt = 0;

//			user_printf("gpio_test_task\r\n");
//			file_test_read();

			if(b_gpio_toggle)
			{
				if(state == 0)
				{
					state = 1;
					GPIO_PinWrite(gpio_port, 1 << gpio_number, 1 << gpio_number);
				}
				else
				{
					state = 0;
					GPIO_PinWrite(gpio_port, 1 << gpio_number, 0);
				}
			}

			if(b_adc_print)
			{
			  	conversionDone = 0;
		        ADC_StartConversion((adc_channel_t)adc_channel, ADC_UserAPP);
		        // Wait for all channels conversion completes
		        while(conversionDone != adc_channel);
		        user_printf("Conversion result:\r\n");
		        user_printf("Aio%d    : raw register :%d, Voltage:%dmv\r\n",adc_channel, (int)*pResult, (int)HAL_ADC_CalibrateRawCode(*pResult));
			}

			if(b_timer0_int)
			{
				b_timer0_int = 0;
//				user_printf("b_timer0_int get\r\n");
			}
			
//			at24c02_read_test(100);

//			if(state == 0)
//			{
//				state = 1;
//				SPI0_CS_SET();
//				GPIO_PinWrite(TEST_GPIO_INSTANCE, 1 << TEST_GPIO_PIN, 1 << TEST_GPIO_PIN);
//			}
//			else
//			{
//				state = 0;
//				SPI0_CS_CLEAR();
//				GPIO_PinWrite(TEST_GPIO_INSTANCE, 1 << TEST_GPIO_PIN, 0);
//			}
//			pin_read = GPIO_PinRead(INPUT_GPIO_INSTANCE,INPUT_GPIO_PIN);
//			user_printf("pin_read = %d\r\n",pin_read);

//			user_printf("master_buffer_in[4] = %x\r\n",master_buffer_in[4]);
//			user_printf("master_buffer_in[5] = %x\r\n",master_buffer_in[5]);
//			user_printf("master_buffer_in[6] = %x\r\n",master_buffer_in[6]);
//			for(i=0;i<5;i++)
//			{
//				spiMasterDrv->Transfer(&master_buffer_out[i],master_buffer_in, 1);
//				delay_us(1000);		
//			}
		}

		if(b_gpio_input)
		{
			b_gpio_input = 0;
			user_printf("***b_gpio_input\r\n");
		}
		
		osDelay(10);
	}
}
/*
static void appBeforeSlp1(void *pdata, slpManLpState state)
{
	atUartPrint("appBeforeSlp1\r\n");
}

static void appAfterSlp1(void *pdata, slpManLpState state)
{
	atUartPrint("appAfterSlp1\r\n");
}
*/
void app_user_atcmd_init(void)
{
	user_atcmd_task_handle 	= osThreadNew(user_atcmd_task, NULL, &userAtCmdTask_attributes);
 	userAtCmdSemHandle 		= osSemaphoreNew(1, 0, &userAtCmdSem_attributes);

	gpio_test_task_handle 	= osThreadNew(gpio_test_task, NULL, &gpioTestTask_attributes);

//	file_test_read();
//	file_test_write();
	user_printf("app_user_atcmd_init\r\n");

	//slpManRegisterUsrdefinedBackupCb(appBeforeSlp1,NULL,SLPMAN_SLEEP1_STATE);
    //slpManRegisterUsrdefinedRestoreCb(appAfterSlp1,NULL,SLPMAN_SLEEP1_STATE);

}


