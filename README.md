# STM32 Automotive Lamp Controller

[![Host Unit Tests](https://github.com/fanguoc2len/stm32-automotive-lamp-controller/actions/workflows/host-tests.yml/badge.svg)](https://github.com/fanguoc2len/stm32-automotive-lamp-controller/actions/workflows/host-tests.yml)

Embedded C application for an STM32F103 that converts decoded vehicle
signals into deterministic left, right, and hazard lamp commands.

## Features

- Priority-based command selection for left, right, and hazard requests
- Synchronous hazard output with a non-blocking 500 ms blink period
- CAN payload decoding for engine speed, coolant temperature, and status flags
- Message timeout handling that returns lamp outputs to a safe OFF state
- Defensive status APIs with null-pointer checks
- Boot-time self-test for the lamp command decision logic
- Host-side unit tests for platform-independent application modules
- Requirement and test documentation with traceable identifiers

## Software flow

```text
CAN payload
    |
    v
Signal decoder --> Vehicle status --> Command arbitration --> Lamp outputs
                                                               |
                                                +--------------+--------------+
                                                |                             |
                                                v                             v
                                          GPIO PA5 (left)              GPIO PA6 (right)
```

Both outputs are active-high logic-level control signals. Use suitable
automotive-rated external driver stages; do not connect lamp loads directly to
the MCU pins.

## Target

- MCU: STM32F103RBT6 (Cortex-M3)
- Toolchain: STM32CubeIDE / GNU Arm Embedded
- STM32Cube firmware: STM32Cube FW_F1 V1.8.7
- Clock source: 8 MHz HSI
- Left output: PA5, push-pull, active high
- Right output: PA6, push-pull, active high

## Repository layout

```text
Core/Inc/                    Application and generated headers
Core/Src/                    Application and generated sources
Drivers/                     STM32 HAL and CMSIS
tests/                       Host-side application unit tests
docs/REQUIREMENTS.md         Functional requirements
docs/TEST_REPORT.md          Test cases and current execution status
AutomotiveLampController.ioc STM32CubeMX configuration
```

## Build

1. Import the repository into STM32CubeIDE as an existing project.
2. Open `AutomotiveLampController.ioc` if pin or clock configuration must be
   regenerated.
3. Select the `Debug` or `Release` configuration.
4. Run **Project > Build Project**.

## Host-side tests

The command arbitration, CAN signal decoder, vehicle-status APIs, and source
configuration for both GPIO channels can be checked on a development machine:

```bash
make test
```

GitHub Actions runs the same command for every push and pull request.

## Current scope

The repository includes CAN signal decoding and message freshness handling,
but the STM32 CAN peripheral and receive callback are not configured yet. A
sample payload is processed during initialization to exercise the application
path. PA5 and PA6 are configured in firmware, while electrical and timing tests
remain marked `NOT RUN` until a target board, protected output drivers, and lamp
loads or a test harness are available.
