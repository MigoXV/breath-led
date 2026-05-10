MSPM0_SDK_INSTALL_DIR ?= ../tools/mspm0-sdk
GCC_ARMCOMPILER ?= ../tools/arm
SYSCONFIG_TOOL ?= ../tools/ti/sysconfig/sysconfig_cli.sh

-include $(MSPM0_SDK_INSTALL_DIR)/imports.mak

RM ?= rm -f
RMDIR ?= rm -rf
MKDIR ?= mkdir -p
DEVNULL ?= /dev/null

CC = "$(GCC_ARMCOMPILER)/bin/arm-none-eabi-gcc"
LNK = "$(GCC_ARMCOMPILER)/bin/arm-none-eabi-gcc"

ifeq ($(DEBUG), 1)
  BUILD_CONFIG = debug
  OPT_FLAGS = -O0 -g3 -DDEBUG
else
  BUILD_CONFIG = release
  OPT_FLAGS = -O2 -g
endif

BUILD_DIR = build/$(BUILD_CONFIG)
SYSCFG_DIR = $(BUILD_DIR)/syscfg

SYSCONFIG_GUI_TOOL = $(dir $(SYSCONFIG_TOOL))sysconfig_gui$(suffix $(SYSCONFIG_TOOL))
SYSCFG_CMD_STUB = $(SYSCONFIG_TOOL) --compiler gcc --product $(MSPM0_SDK_INSTALL_DIR)/.metadata/product.json
SYSCFG_GUI_CMD_STUB = $(SYSCONFIG_GUI_TOOL) --compiler gcc --product $(MSPM0_SDK_INSTALL_DIR)/.metadata/product.json
SYSCFG_FILES := $(shell $(SYSCFG_CMD_STUB) --listGeneratedFiles --listReferencedFiles --output $(SYSCFG_DIR) ../breath_led.syscfg)

SYSCFG_C_FILES = $(filter %.c,$(SYSCFG_FILES))
SYSCFG_H_FILES = $(filter %.h,$(SYSCFG_FILES))
SYSCFG_OPT_FILES = $(filter %.opt,$(SYSCFG_FILES))

# Enable verbose output by setting VERBOSE=1
V := @
ifeq ($(VERBOSE), 1)
  V :=
endif

NAME = breath_led
OUT_FILE = $(BUILD_DIR)/$(NAME).out
MAP_FILE = $(BUILD_DIR)/$(NAME).map
OBJECTS = $(BUILD_DIR)/breath_led.obj $(patsubst %.c,$(BUILD_DIR)/%.obj,$(notdir $(SYSCFG_C_FILES)))


CFLAGS += -I.. \
    -I$(SYSCFG_DIR) \
    $(addprefix @,$(SYSCFG_OPT_FILES)) \
    $(OPT_FLAGS) \
    "-I$(MSPM0_SDK_INSTALL_DIR)/source/third_party/CMSIS/Core/Include" \
    "-I$(MSPM0_SDK_INSTALL_DIR)/source" \
    -mcpu=cortex-m0plus \
    -march=armv6-m \
    -mthumb \
    -std=c99 \
    -mfloat-abi=soft \
    -ffunction-sections \
    -fdata-sections \
    -gstrict-dwarf \
    -Wall \
    "-I$(GCC_ARMCOMPILER)/arm-none-eabi/include/newlib-nano" \
    "-I$(GCC_ARMCOMPILER)/arm-none-eabi/include"

LFLAGS += "-L$(MSPM0_SDK_INSTALL_DIR)/source/ti/driverlib/lib/gcc/m0p/mspm0g1x0x_g3x0x" \
    -nostartfiles \
    -T$(SYSCFG_DIR)/device.lds.genlibs \
    -l:driverlib.a \
    -Wl,-T,../gcc/device_linker.lds \
    "-Wl,-Map,$(MAP_FILE)" \
    "-L$(MSPM0_SDK_INSTALL_DIR)/source" \
    -L.. \
    -march=armv6-m \
    -mthumb \
    -static \
    -Wl,--gc-sections \
    "-L$(GCC_ARMCOMPILER)/arm-none-eabi/lib/thumb/v6-m/nofp" \
    -lgcc \
    -lc \
    -lm \
    --specs=nano.specs \
    --specs=nosys.specs

all: $(OUT_FILE)

.INTERMEDIATE: syscfg
$(SYSCFG_FILES): syscfg
	@ echo generation complete

syscfg: ../breath_led.syscfg
	@ echo Generating configuration files...
	$(V) $(MKDIR) $(SYSCFG_DIR)
	$(V) $(SYSCFG_CMD_STUB) --output $(SYSCFG_DIR) $<


# Helpful hint that the user needs to use a standalone SysConfig installation
$(SYSCONFIG_GUI_TOOL):
	$(error $(dir $(SYSCONFIG_TOOL)) does not contain the GUI framework \
        necessary to launch the SysConfig GUI.  Please set SYSCONFIG_TOOL \
        (in your SDK's imports.mak) to a standalone SysConfig installation \
        rather than one inside CCS)

syscfg-gui: ../breath_led.syscfg $(SYSCONFIG_GUI_TOOL)
	@ echo Opening SysConfig GUI
	$(V) $(SYSCFG_GUI_CMD_STUB) $<


define C_RULE
$(BUILD_DIR)/$(basename $(notdir $(1))).obj: $(1) $(SYSCFG_H_FILES)
	@ echo Building $$@
	$(V) $(MKDIR) $$(@D)
	$(V) $(CC) $(CFLAGS) $$< -c -o $$@
endef

$(foreach c_file,$(SYSCFG_C_FILES),$(eval $(call C_RULE,$(c_file))))

$(BUILD_DIR)/breath_led.obj: ../breath_led.c $(SYSCFG_H_FILES)
	@ echo Building $@
	$(V) $(MKDIR) $(@D)
	$(V) $(CC) $(CFLAGS) $< -c -o $@

$(OUT_FILE): $(OBJECTS)
	@ echo linking $@
	$(V) $(MKDIR) $(@D)
	$(V) $(LNK)  $(OBJECTS)  $(LFLAGS) -o $(OUT_FILE)

clean:
	@ echo Cleaning...
	$(V) $(RMDIR) $(BUILD_DIR) > $(DEVNULL) 2>&1
