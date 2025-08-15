#ifdef BLE_TLINK_ENABLE

#pragma pack(1)

/*
	定义一次最大传输包长度
*/
#define BLE_MAX_PKG_SIZE 512

#define BLE_MAX_FOTA_AT_SIZE 1024

#define BLE_MAX_FOTA_SW_SIZE (512*1024)
/*
00	开始升级，接收fota分片保卫
01	全部报文接收正确，fota校验ok，开始升级
02	报文起始位错误
03	CRC错误
04	fota文件超过200k
05	fota升级失败，需要重新开始
*/
typedef enum {
	FOTA_CMD_ERRCODE_OK = 0,
	FOTA_CMD_ERRCODE_SUCCESS,
	FOTA_CMD_ERRCODE_TAG,
	FOTA_CMD_ERRCODE_CRC,
	FOTA_CMD_ERRCODE_SIZE,
	FOTA_CMD_ERRCODE_FAILED
}FOTA_CMD_ERRORCODE;

/*
00	报文接收正确
01	报文crc错误，需要重发
02	报文起始位错误
03	报文接收超时，需要重发
04	报文写入到flash错误
*/
typedef enum {
	FOTA_PKG_ERRCODE_OK = 0,
	FOTA_PKG_ERRCODE_CRC,
	FOTA_PKG_ERRCODE_TAG,
	FOTA_PKG_ERRCODE_TIMEOUT,
	FOTA_PKG_ERRCODE_FLASH,
}FOTA_PKG_ERRORCODE;

/*
	fota升级步骤状态标志
*/
typedef enum {
	FOTA_STEP_CMD = 0,
	FOTA_STEP_PKG,
	FOTA_STEP_DOWNLOADED_FOTA,
	FOTA_STEP_CHECK_FOTA,
	FOTA_STEP_FOTA_UPGRADE
}FOTA_STEP;

/*

AABE
10
00
0000
00000000 00032000
812B
*/
#define BLE_FOTA_TAG_CMD_REQ 0xAABE
typedef struct {
	uint16_t tag;
	uint8_t size;
	uint8_t forward;
	uint16_t cmd;
	uint32_t data_z;
	uint32_t data_size;
	uint16_t crc;
}BLE_FOTA_CMD_REQ, * PBLE_FOTA_CMD_REQ;

/*
BBBE
0C
00
0000
00000000
7F07
*/
#define BLE_FOTA_TAG_CMD_RESP 0xBBBE
typedef struct {
	uint16_t tag;
	uint8_t size;
	uint8_t forward;
	uint16_t cmd;
	uint32_t err_code;
	uint16_t crc;
}BLE_FOTA_CMD_RES, * PBLE_FOTA_CMD_RES;

//--------------------

#define BLE_FOTA_TAG_PKG_REQ 0xAAAE
typedef struct {
	uint16_t tag;
	uint16_t pkg_size;
	uint8_t forward;
	uint16_t total_packet_count;
	uint16_t packet_id;
}BLE_FOTA_PKG_REQ,*PBLE_FOTA_PKG_REQ;


#define BLE_FOTA_TAG_PKG_RESP 0xBBAE
typedef struct {
	uint16_t tag;
	uint16_t pkg_size;
	uint8_t forward;
	uint16_t total_packet_count;
	uint16_t packet_id;
	uint32_t err_code;
	uint16_t crc;
}BLE_FOTA_PKG_RES,*PBLE_FOTA_PKG_RES;

/*
* 根据类型，执行特殊命令查询:tag 为：0xAACE
* 版本查询命令
* type：0x0000
* data_size: 为data的长度
* 无crc
*/
#define BLE_FOTA_TAG_TYPE_REQ 0xAACE
typedef struct {
	uint16_t tag;
	uint16_t type;
	uint16_t data_size;
}BLE_FOTA_TYPE_REQ, * PBLE_FOTA_TYPE_REQ;


void bfota_init(void);
void bfota_recv_handle(u8* msg, u8 msglen);
void fotaTimer(void);
void setBleFotaEvent(void);
uint16_t blecrc(unsigned char* data, int len);

void bfota_start(void);
void bfota_stop(void);
int  get_fota(void);
int get_fota_step(void);

#endif
