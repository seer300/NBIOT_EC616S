#ifdef BLE_TLINK_ENABLE
#include <stdlib.h>
#include <string.h>
#include "cmsis_os2.h"
#include "at_util.h"
#include "atc_decoder.h"
#include "at_ble_cmd_table.h"
#include "at_ble.h"

static AtValueAttr attrBLE[] = { AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_MUST_VAL),
                                   AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                   AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                   AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                   AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                   AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                   AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL)
                                };
static AtValueAttr attrBLENAME[] = { AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_MUST_VAL),
                                   AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                   AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                   AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                   AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                   AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                   AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL)
                                };
static AtValueAttr attrBLERECVMODE[] = { AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),
                                   AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                   AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                   AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                   AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                   AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                   AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL)
                                };
static AtValueAttr attrBLEOPEN[] = { AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),
                                   AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                   AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                   AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                   AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                   AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                   AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL)
                                };
static AtValueAttr attrBLESEND[] = { AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),
                                   AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL)
                                };
static AtValueAttr attrBLESTATUS[] = { AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_MUST_VAL),
                                   AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                   AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                   AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                   AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                   AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                   AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL)
                                };


const AtCmdPreDefInfo  bleAtCmdTable[] =
{
    AT_CMD_PRE_DEFINE("+BLE",       bleAtCmd,        attrBLE,    AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC),
	AT_CMD_PRE_DEFINE("+BLENAME",       BLENAMEAtCmd,        attrBLENAME,    AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC),
	AT_CMD_PRE_DEFINE("+BLERECVMODE",       BLERECVMODEAtCmd,        attrBLERECVMODE,    AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC),
	AT_CMD_PRE_DEFINE("+BLEOPEN",       BLEOPENAtCmd,        attrBLEOPEN,    AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC),
	AT_CMD_PRE_DEFINE("+BLESEND",       BLESENDAtCmd,        attrBLESEND,    AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC*12),
	AT_CMD_PRE_DEFINE("+BLESTATUS",		BLESTATUSAtCmd,		 attrBLESTATUS,	 AT_EXT_PARAM_CMD,	 AT_DEFAULT_TIMEOUT_SEC),
	AT_CMD_PRE_DEFINE("+BLECLOSE",		BLECLOSEAtCmd,		 NULL,	 AT_EXT_ACT_CMD,	 AT_DEFAULT_TIMEOUT_SEC),	
};

AtCmdPreDefInfoC* atcGetATBleCommandsSeqPointer(void)
{
    return  bleAtCmdTable;
}

UINT32 atcGetATBleCommandsSeqNumb(void)
{
    return AT_NUM_OF_ARRAY(bleAtCmdTable);
}

#endif
