#ifdef BLE_TLINK_ENABLE

#pragma pack(1)

#define BLE_NAME_DEFAULT "SLM160ET"


#define BLE_UART2_COMMON_EVENT 1
#define BLE_UART2_MASK_EVENT 2
#define BLE_FOTA_EVENT 3

typedef uint32_t u32;
typedef uint16_t u16;
typedef uint8_t  u8;

#define MAX_MSG_LEN 247  //cjh add 0707
#define MAX_ADVD_LEN 247
#define BLE_NAME_MAX_LEN	24
#define BLE_MAC_LEN			6
#define BLE_ADVD_MAX_LEN	31
#define BLE_ADVPARA_LEN 	6


typedef struct {
	int8_t enable;		//使能蓝牙广播
	int8_t visibility;	
	int16_t advt;		
	int16_t rfpower;	
	unsigned char mac[BLE_MAC_LEN];			//mac地址
	char name[BLE_NAME_MAX_LEN];		//蓝牙名称
	char name_hex[20];	//16进制的蓝牙名称

	unsigned char advd[BLE_ADVD_MAX_LEN];		//广播内容
	unsigned char advpara[6];			//广播参数
	int8_t advd_len;					//数据长度
	int16_t interval_min;	//长度 2 字节，取值范围[8,4000]，最小连接间隔，最小单位毫秒；
	int16_t interval_max;	//长度 2 字节，取值范围[8,4000]，最大连接间隔，最小单位毫秒；
	int16_t slave_latency;	//长度2 字节，从机可以在connection interval忽略的包个数，最大值30；
	int16_t timeout;		//长度 2 字节，连接超时时间，最小单位毫秒。 
	int32_t	magic_id;
}BLE_INFO, * PBLE_INFO;

// ---------------------
#define UART_BLE_INFO_TAG	0x3A
#define UART_BLE_INFO_ADDR	0x00

//异常通知
#define UART_BLE_INFO_CMD_ERROR_CODE	0x7FFE
typedef struct {
	uint8_t err_code;
}UART_BLE_ERROR_CODE, * PUART_BLE_ERROR_CODE;


//蓝牙外设链接断开通知
#define UART_BLE_INFO_CMD_CONNECT		0x7FFD
#define UART_BLE_INFO_CONNECTED		0x0783
#define UART_BLE_INFO_DISCONNECT	0x0784
typedef struct {
	uint16_t status;
}UART_BLE_CONNECT, * PUART_BLE_CONNECT;


//数据透传
#define UART_BLE_DATA_CMD_TRX	0x7FFF
#define MAX_BLE_DATA_TRX_LEN	250
typedef struct {
	uint8_t data[MAX_BLE_DATA_TRX_LEN];
}UART_BLE_DATA_TRX, * PUART_BLE_DATA_TRX;

//name
#define SET_UART_BLE_INFO_CMD_NAME 0x0001
#define GET_UART_BLE_INFO_CMD_NAME 0x0002
typedef struct {
	uint8_t name[BLE_NAME_MAX_LEN];
}UART_BLE_INFO_NAME, * PUART_BLE_INFO_NAME;

//mac地址
#define SET_UART_BLE_INFO_CMD_MAC 0x0003
#define GET_UART_BLE_INFO_CMD_MAC 0x0004

//广播使能
#define SET_UART_BLE_INFO_CMD_BDENABLE  0x0005	
#define GET_UART_BLE_INFO_CMD_BDENABLE  0x0006

//广播各项参数 广播时间间隔
#define SET_UART_BLE_INFO_CMD_BDPARTMER  0x0007
#define GET_UART_BLE_INFO_CMD_BDPARTMER  0x0008

//设置当前功率
#define SET_UART_BLE_INFO_CMD_TXPWR 0x0009	
#define GET_UART_BLE_INFO_CMD_TXPWR 0x000A

//广播内容
#define SET_UART_BLE_INFO_CMD_ADVD  0x000B	
#define GET_UART_BLE_INFO_CMD_ADVD  0x000C

//查询当前状态
#define GET_UART_BLE_INFO_CMD_STATUS  0x000D	

//断开连接
#define SET_UART_BLE_INFO_CMD_DISCONN  0x000E	

//复位
#define SET_UART_BLE_INFO_CMD_RESET  0x0010

//DEEPSLEEP
#define SET_UART_BLE_INFO_CMD_DEEPSLEEP  0x0011

//version
#define SET_UART_BLE_INFO_CMD_VER  0x0013


typedef struct {
	uint8_t mac[6];
}UART_BLE_INFO_MAC, *PUART_BLE_INFO_MAC;

typedef struct {
	uint8_t  tag;
	uint8_t  addr;
	uint16_t cmd;
	uint16_t len;
} UART_BLE_INFO_HEAD, * PUART_BLE_INFO_HEAD;

typedef struct {
	UART_BLE_INFO_HEAD head;
	union {
		uint8_t status;
		UART_BLE_INFO_NAME name;
		UART_BLE_INFO_MAC mac;
		UART_BLE_DATA_TRX trx;
	}payload;

} UART_BLE_INFO, * PUART_BLE_INFO;

//-------------------------


u8* getDeviceInfoData(u8* len);
void ble_task_init(void);
int get_cmd(char* type, char* res_buf);
int set_mac(char* macaddr, char* res_buf);
int set_txpwr(char* ptxpwr, char* res_buf);
int set_name(char* pname, char* res_buf);
int set_advd(char* padvd, char* res_buf);
int set_advpara( char* padvpara, char* res_buf);
int set_disconn(void);
int set_broadcast(char* setv);
int set_advt(char* itval, char* res_buf);
int set_reset(void);
int ble_status(void);
void ble_standby(void);
void ble_resume(void);
int set_deepsleep(void);

int get_ble_standyby(void);

void atFotaRespCallback(const CHAR* pStr, UINT32 strLen, void* pArg);
void atFotaResp(const CHAR* pStr, UINT32 strLen);


int call_bleuart(UART_BLE_INFO* preq, int reqlen, UART_BLE_INFO* pres, uint16_t cmdmask);
int send_bleuart(UART_BLE_INFO* preq, int reqlen);

void ble_wakeup_ctl(char on_flag);
void ascii_str_to_hex(unsigned char *ascii_str, int len, unsigned char *output) ;

void Broadcast_Enable(int broadcast_enable);//cjh add 0707

int call_at(char *patcmd);

void N23_BLENAME(char* res_buf);
void BLESTATUS(char* res_buf);



#endif
