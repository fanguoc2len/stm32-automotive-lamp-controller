CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Werror -pedantic

HOST_BUILD_DIR := build-host
HOST_TEST_BIN := $(HOST_BUILD_DIR)/test_application_logic
HOST_TEST_SOURCES := \
	tests/test_application_logic.c \
	Core/Src/can_signals.c \
	Core/Src/lamp_logic.c \
	Core/Src/vehicle_status.c

.PHONY: test clean

test: $(HOST_TEST_BIN)
	./$(HOST_TEST_BIN)

$(HOST_TEST_BIN): $(HOST_TEST_SOURCES)
	mkdir -p $(HOST_BUILD_DIR)
	$(CC) $(CFLAGS) -ICore/Inc $(HOST_TEST_SOURCES) -o $(HOST_TEST_BIN)

clean:
	rm -rf $(HOST_BUILD_DIR)
