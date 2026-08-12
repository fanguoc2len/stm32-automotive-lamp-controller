CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Werror -pedantic
PYTHON ?= python3

HOST_BUILD_DIR := build-host
HOST_TEST_BIN := $(HOST_BUILD_DIR)/test_application_logic
HOST_TEST_SOURCES := \
	tests/test_application_logic.c \
	Core/Src/can_signals.c \
	Core/Src/lamp_logic.c \
	Core/Src/vehicle_status.c
STM32_INCLUDE_FLAGS := \
	-ICore/Inc \
	-IDrivers/STM32F1xx_HAL_Driver/Inc \
	-IDrivers/STM32F1xx_HAL_Driver/Inc/Legacy \
	-IDrivers/CMSIS/Device/ST/STM32F1xx/Include \
	-IDrivers/CMSIS/Include

.PHONY: test firmware-syntax clean

test: $(HOST_TEST_BIN) firmware-syntax
	./$(HOST_TEST_BIN)
	$(PYTHON) tests/test_gpio_configuration.py

firmware-syntax:
	$(CC) $(CFLAGS) -Wno-int-to-pointer-cast \
		-DSTM32F103xB -DUSE_HAL_DRIVER $(STM32_INCLUDE_FLAGS) \
		-fsyntax-only Core/Src/main.c

$(HOST_TEST_BIN): $(HOST_TEST_SOURCES)
	mkdir -p $(HOST_BUILD_DIR)
	$(CC) $(CFLAGS) -ICore/Inc $(HOST_TEST_SOURCES) -o $(HOST_TEST_BIN)

clean:
	rm -rf $(HOST_BUILD_DIR)
