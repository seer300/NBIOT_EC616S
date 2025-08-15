#ifndef APP_USER_ATCMD_H
#define APP_USER_ATCMD_H

typedef unsigned char 	uint8_t;
typedef unsigned short 	uint16_t;
typedef unsigned int 	uint32_t;


#define MCU_EC616 	0
#define MCU_EC616S	1
#define USE_MCU		MCU_EC616

#define ATCMD_NCONFIG_READ 	1
#define ATCMD_NBAND_TEST	2
#define ATCMD_NBAND_READ	3
#define ATCMD_NCCID_READ	4
#define ATCMD_NUESTATS_SET	5
#define ATCMD_TEST_SET		6
#define ATCMD_CFUN_SET		7

#define USER_NVM_FILE_NAME	"user_cfg.nvm"

#define MG_NVM_FILE_NAME	"mg_ctiot.nvm" //kt add
#define MG_NVM_ARRAY_FILE	"mg_ctiot_array.nvm" //kt add
#define SPI0_CS_SET()		GPIO_PinWrite(0, 1 << 3, 1 << 3);	
#define SPI0_CS_CLEAR()		GPIO_PinWrite(0, 1 << 3, 0);


#define at_reply(fmt,...)	atUartPrint(fmt,##__VA_ARGS__)

#define user_printf(fmt,...)				\
	do										\
	{										\
		if(is_enable_debug())				\
		{									\
			atUartPrint(fmt,##__VA_ARGS__);	\
		}									\
	}while(0)								\

uint8_t is_enable_debug(void);
void enable_debug_set(uint8_t value);
void userAtCmdSemRelease(uint32_t cmd,void *pdata,uint16_t length);
void app_user_atcmd_init(void);
void file_test_write(void);
uint8_t file_test_read(void);
uint8_t file_read(uint8_t *readData,uint8_t len,uint8_t postion);
uint8_t file_write(uint8_t *writeData,uint8_t len,uint8_t postion);
void gpio_singleOut_init(int gpioNum);

// add by MG-PZQ in 2024年7月24日
void manipulateArray(char *array[8], char* addr, uint16_t paramLen);
void shift_and_fill_zero(uint16_t data_buff[8]);

#endif


