
AVAILABLE_TARGETS = ec616_0h00
TOOLCHAIN         = ARMCC
BINNAME           = multi-at-demo-flash
TOP               := ../../../../../..


THIRDPARTY_CTWING1_5_ENABLE   = y
THIRDPARTY_WAKAAMA_ENABLE   = n
THIRDPARTY_ERCOAP_ENABLE   = y
THIRDPARTY_CISONENET_ENABLE = y
THIRDPARTY_LIBCOAP_NO_DTLS_ENABLE  = y
THIRDPARTY_MQTT_ENABLE     = y
THIRDPARTY_HTTPC_ENABLE    = y
THIRDPARTY_MBEDTLS_ENABLE  = y
THIRDPARTY_TINYDTLS_ENABLE = y
THIRDPARTY_CJSON_ENABLE = n
THIRDPARTY_ABUP_FOTA_ENABLE = n
THIRDPARTY_CTCC_DM_ENABLE = y
THIRDPARTY_CUCC_DM_ENABLE = y
THIRDPARTY_CMCC_DM_ENABLE = y
AT_EXAMPLE_ENABLE = n
BUILD_AT_REF   = n

CFLAGS_INC        +=  -I ../inc
obj-y             += PLAT/project/$(TARGET)/apps/multi_at_command/src/app.o \
                     PLAT/project/$(TARGET)/apps/multi_at_command/src/bsp_custom.o \
                     PLAT/project/$(TARGET)/apps/multi_at_command/src/hal_uart_multi_atcmd.o

#CONFIG_PROJ_APP_SECURITY_BOOT  = y

include $(TOP)/PLAT/project/$(TARGET)/apps/$(PROJECT)/armcc/MakeProj.rules
include $(TOP)/PLAT/tools/scripts/Makefile.rules

#enable wdt
CFLAGS += -DWDT_FEATURE_ENABLE=1
CFLAGS += -DFEATURE_MULTI_AT_ENABLE

ifneq ($(BUILD_AT),y)
$(error This example needs to modify "BUILD_AT" to "y" in device\eigencomm\board\$(TARGET)\ec616_0h00.mk)
endif

