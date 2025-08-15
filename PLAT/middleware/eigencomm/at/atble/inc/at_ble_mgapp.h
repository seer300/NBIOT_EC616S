
#ifdef BLE_TLINK_ENABLE

char GetConnectedStatus(UART_BLE_INFO* pres);
int ble_send(unsigned char* sendmsg, int len);
int ble_send_msg(char* sendmsg, char *respmsg);
void disp_recv_msg(unsigned char* msg, int msglen);
void init_ble_app(void);
char SetConnectedStatus(unsigned char val);
char GetConnectedStatus_1();
void init_bsp_load(void);
void ble_enable(void);
int get_bsp_load(void);
void dis_hex(char* msg, unsigned char* pbuf, int len);

void ble_open(int n);


#endif
