HOST_CC ?= cc
ARM_CC ?= arm-none-eabi-gcc
ARM_SIZE ?= arm-none-eabi-size
ARM_OBJCOPY ?= arm-none-eabi-objcopy
PYTHON ?= python3
NEWLIB_INCLUDE ?= /usr/include/newlib

HOST_CFLAGS := -std=c11 -Wall -Wextra -Werror -pedantic -ICore/Inc
HOST_BUILD_DIR := build-host
HOST_TEST_BIN := $(HOST_BUILD_DIR)/test_application
HOST_SOURCES := \
	tests/test_application.c \
	Core/Src/can_rx_queue.c \
	Core/Src/can_signals.c \
	Core/Src/lamp_logic.c \
	Core/Src/vehicle_monitor.c \
	Core/Src/vehicle_status.c

STM32_INCLUDES := \
	-ICore/Inc \
	-IDrivers/STM32F1xx_HAL_Driver/Inc \
	-IDrivers/STM32F1xx_HAL_Driver/Inc/Legacy \
	-IDrivers/CMSIS/Device/ST/STM32F1xx/Include \
	-IDrivers/CMSIS/Include

FW_BUILD_DIR := build-firmware
FW_ELF := $(FW_BUILD_DIR)/AutomotiveLampController.elf
FW_MAP := $(FW_BUILD_DIR)/AutomotiveLampController.map
FW_HEX := $(FW_BUILD_DIR)/AutomotiveLampController.hex
FW_BIN := $(FW_BUILD_DIR)/AutomotiveLampController.bin
FW_C_SOURCES := \
	Core/Src/main.c \
	Core/Src/can_rx_queue.c \
	Core/Src/can_signals.c \
	Core/Src/lamp_logic.c \
	Core/Src/vehicle_monitor.c \
	Core/Src/vehicle_status.c \
	Core/Src/stm32f1xx_hal_msp.c \
	Core/Src/stm32f1xx_it.c \
	Core/Src/system_stm32f1xx.c \
	Core/Src/syscalls.c \
	Core/Src/sysmem.c \
	Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal.c \
	Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_can.c \
	Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_cortex.c \
	Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_dma.c \
	Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_exti.c \
	Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_flash.c \
	Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_flash_ex.c \
	Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_gpio.c \
	Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_gpio_ex.c \
	Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_pwr.c \
	Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_rcc.c \
	Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_rcc_ex.c
FW_ASM_SOURCES := Core/Startup/startup_stm32f103rbtx.s
FW_OBJECTS := $(patsubst %.c,$(FW_BUILD_DIR)/%.o,$(FW_C_SOURCES)) \
	$(patsubst %.s,$(FW_BUILD_DIR)/%.o,$(FW_ASM_SOURCES))
FW_CPU_FLAGS := -mcpu=cortex-m3 -mthumb
FW_SPECS ?= --specs=nano.specs --specs=nosys.specs
FW_CFLAGS := $(FW_CPU_FLAGS) -std=gnu11 -O2 -g3 \
	-ffunction-sections -fdata-sections -Wall -Wextra -Werror \
	-DUSE_HAL_DRIVER -DSTM32F103xB $(STM32_INCLUDES)
ifneq ($(wildcard $(NEWLIB_INCLUDE)/sys/stat.h),)
FW_CFLAGS += -isystem $(NEWLIB_INCLUDE)
endif
FW_LDFLAGS := $(FW_CPU_FLAGS) -TSTM32F103RBTX_FLASH.ld \
	$(FW_SPECS) -static \
	-Wl,--gc-sections -Wl,-Map=$(FW_MAP) \
	-Wl,--start-group -lc -lm -Wl,--end-group

.PHONY: all test firmware firmware-syntax static-analysis coverage clean

all: test

test: $(HOST_TEST_BIN) firmware-syntax
	./$(HOST_TEST_BIN)
	$(PYTHON) tests/test_project_configuration.py

$(HOST_TEST_BIN): $(HOST_SOURCES)
	mkdir -p $(HOST_BUILD_DIR)
	$(HOST_CC) $(HOST_CFLAGS) $(HOST_SOURCES) -o $@

firmware-syntax:
	$(HOST_CC) -std=c11 -Wall -Wextra -Werror -Wno-int-to-pointer-cast \
		-DUSE_HAL_DRIVER -DSTM32F103xB $(STM32_INCLUDES) \
		-fsyntax-only Core/Src/main.c Core/Src/stm32f1xx_hal_msp.c \
		Core/Src/stm32f1xx_it.c

firmware: $(FW_ELF) $(FW_HEX) $(FW_BIN)
	$(ARM_SIZE) $(FW_ELF)

$(FW_HEX): $(FW_ELF)
	$(ARM_OBJCOPY) -O ihex $< $@

$(FW_BIN): $(FW_ELF)
	$(ARM_OBJCOPY) -O binary $< $@

$(FW_ELF): $(FW_OBJECTS) STM32F103RBTX_FLASH.ld
	@mkdir -p $(dir $@)
	$(ARM_CC) $(FW_OBJECTS) $(FW_LDFLAGS) -o $@

$(FW_BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(ARM_CC) $(FW_CFLAGS) -MMD -MP -c $< -o $@

$(FW_BUILD_DIR)/%.o: %.s
	@mkdir -p $(dir $@)
	$(ARM_CC) $(FW_CPU_FLAGS) -c $< -o $@

static-analysis:
	cppcheck --error-exitcode=1 --enable=warning,performance,portability \
		--std=c11 --suppress=missingIncludeSystem -ICore/Inc \
		Core/Src/can_rx_queue.c Core/Src/can_signals.c \
		Core/Src/lamp_logic.c Core/Src/vehicle_monitor.c \
		Core/Src/vehicle_status.c

coverage:
	mkdir -p build-coverage
	$(HOST_CC) $(HOST_CFLAGS) --coverage $(HOST_SOURCES) \
		-o build-coverage/test_application
	./build-coverage/test_application
	gcov build-coverage/test_application-can_rx_queue.gcno \
		build-coverage/test_application-can_signals.gcno \
		build-coverage/test_application-lamp_logic.gcno \
		build-coverage/test_application-vehicle_monitor.gcno \
		build-coverage/test_application-vehicle_status.gcno

clean:
	rm -rf $(HOST_BUILD_DIR) $(FW_BUILD_DIR) build-coverage *.gcov

-include $(FW_OBJECTS:.o=.d)
