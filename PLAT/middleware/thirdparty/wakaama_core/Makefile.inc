WAKAAMA_CORE_DIR  := $(TOP)/PLAT/middleware/thirdparty/wakaama_core

CFLAGS_INC  +=  -I $(TOP)/PLAT/middleware/thirdparty/wakaama_core

WAKAAMA_CORE_SRC_DIRS += $(WAKAAMA_CORE_DIR)
WAKAAMA_CORE_EXCLUDE_FILES :=
WAKAAMA_CORE_CSRC = $(foreach dir, $(WAKAAMA_CORE_SRC_DIRS), $(wildcard $(dir)/*.c))
WAKAAMA_CORE_CFILES = $(filter-out $(WAKAAMA_CORE_EXCLUDE_FILES), $(WAKAAMA_CORE_CSRC))
WAKAAMA_CORE_COBJSTEMP := $(patsubst %.c, %.o, $(WAKAAMA_CORE_CFILES))
WAKAAMA_CORE_COBJSTEMP :=$(subst $(WAKAAMA_CORE_DIR),PLAT/middleware/thirdparty/wakaama_core,$(WAKAAMA_CORE_COBJSTEMP))
WAKAAMA_CORE_COBJS := $(addprefix $(BUILDDIR)/, $(WAKAAMA_CORE_COBJSTEMP))

-include $(WAKAAMA_CORE_COBJS:.o=.d)


ifeq ($(TOOLCHAIN),GCC)

lib-y += libwakaamacore.a

$(BUILDDIR)/lib/libwakaamacore.a: $(WAKAAMA_CORE_COBJS)
	@mkdir -p $(dir $@)
	$(ECHO) AR $@
	$(Q)$(AR) -cr $@ $^

endif

ifeq ($(TOOLCHAIN),ARMCC)

lib-y += libwakaamacore.lib

$(BUILDDIR)/lib/libwakaamacore.lib: $(WAKAAMA_CORE_COBJS)
	@mkdir -p $(dir $@)
	$(ECHO) AR $@
	$(Q)$(AR) $(ARFLAGS) $@ $^

endif
