#ifdef BLE_TLINK_ENABLE

//#define BLE_SOFTWARE_INFO "SV3.1.5"
//#define MAX_BLE_LEN 128

CmsRetId  bleAtCmd(const AtCmdInputContext* pAtCmdReq);
CmsRetId  BLENAMEAtCmd(const AtCmdInputContext* pAtCmdReq);
CmsRetId  BLEOPENAtCmd(const AtCmdInputContext* pAtCmdReq);
CmsRetId  BLERECVMODEAtCmd(const AtCmdInputContext* pAtCmdReq);
CmsRetId  BLESENDAtCmd(const AtCmdInputContext* pAtCmdReq);
CmsRetId  BLESTATUSAtCmd(const AtCmdInputContext* pAtCmdReq)
;
CmsRetId  BLECLOSEAtCmd(const AtCmdInputContext* pAtCmdReq)
;

void BleSendCancel(void);
CmsRetId BleInputData(UINT8 chanId, UINT8 *pInput, UINT16 length);

#endif
