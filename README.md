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

## System Architecture

```mermaid
flowchart LR
    Payload["8-byte vehicle payload"] --> Decoder["CAN signal decoder"]
    Decoder --> Status["Vehicle status bitmask"]
    Payload --> Freshness["Message freshness monitor"]
    Tick["HAL tick"] --> Freshness
    Freshness -->|"timeout: clear status"| Status
    Status --> Arbitration["Lamp command arbitration"]
    Arbitration --> Timing["Non-blocking blink timing"]
    Timing --> Left["Left lamp<br/>GPIO PA5"]
    Timing --> Right["Right lamp<br/>logical output"]
    Tests["Host unit tests"] -.-> Decoder
    Tests -.-> Arbitration
```

The right lamp is represented in the application logic. Only the left lamp is
currently mapped to a physical GPIO output.

## Target

- MCU: STM32F103RBT6 (Cortex-M3)
- Toolchain: STM32CubeIDE / GNU Arm Embedded
- STM32Cube firmware: STM32Cube FW_F1 V1.8.7
- Clock source: 8 MHz HSI
- Configured output: PA5, push-pull, active high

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

The command arbitration, CAN signal decoder, and vehicle-status APIs are
independent from the STM32 HAL and can be checked on a development machine:

```bash
make test
```

GitHub Actions runs the same command for every push and pull request.

## Current scope

The repository includes CAN signal decoding and message freshness handling,
but the STM32 CAN peripheral and receive callback are not configured yet. A
sample payload is processed during initialization to exercise the application
path. Hardware-dependent tests remain marked `NOT RUN` until a target board or
test harness is available.
