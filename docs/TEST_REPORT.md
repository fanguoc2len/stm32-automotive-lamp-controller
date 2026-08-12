# Automotive Lamp Controller Test Report

Platform-independent application logic is executed by
`tests/test_application_logic.c` on the host and in GitHub Actions.
GPIO timing and target-hardware behavior remain `NOT RUN`.

## Automated verification summary

- 26 host checks passed
- 4 source-configuration checks passed
- Command arbitration: PASS
- CAN payload decoding: PASS
- Vehicle-status API and null-pointer handling: PASS
- CubeMX and firmware left/right GPIO mapping: PASS (source inspection)
- `Core/Src/main.c` host syntax check with HAL/CMSIS headers: PASS
- GPIO blink timing on STM32 hardware: NOT RUN

## TC-LAMP-001

Requirement: REQ-LAMP-001

Test level: Unit

Input: `vehicle_status = 0`

Expected: `LAMP_COMMAND_OFF`

Actual: `LampLogic_GetCommand(0U)` returned `LAMP_COMMAND_OFF`

Result: PASS

## TC-LAMP-002

Requirement: REQ-LAMP-002

Test level: Unit

Input:

- Ignition = 1
- Left = 1
- Right = 0
- Hazard = 1

Expected:
- Command = `LAMP_COMMAND_HAZARD`
- Left output equals right output

Actual:

- Command arbitration returned `LAMP_COMMAND_HAZARD`
- Physical left/right output synchronization was not executed

Result: PARTIAL

## TC-LAMP-GPIO-001

Requirement: REQ-LAMP-008

Test level: Host source-configuration regression

Expected:

- PA5 is configured as the left active-high push-pull output.
- PA6 is configured as the right active-high push-pull output.
- Both outputs are initialized OFF and written from their matching logical
  lamp states.

Actual:

- `AutomotiveLampController.ioc` configures PA5 and PA6 as GPIO outputs.
- `main.h` maps distinct left/right pin constants to PA5/PA6.
- `main.c` initializes both pins low and writes both logical lamp states.
- `tests/test_gpio_configuration.py` passed all four checks.

Result: PASS (source configuration; target electrical test remains NOT RUN)

## TC-CAN-LAMP-001

Requirements:
- REQ-LAMP-002
- REQ-LAMP-005

Test level: Integration

Input CAN frame:
- ID = 0x321
- DLC = 4
- Data = 40 1F 64 09

Expected:
- RPM = 2000
- Temperature = 60 degrees Celsius
- Ignition = ON
- Hazard = ON
- Command = `LAMP_COMMAND_HAZARD`
- Both lamp outputs blink synchronously

Actual:

- RPM decoded as 2000
- Temperature decoded as 60 degrees Celsius
- Ignition and hazard status flags decoded correctly
- Command arbitration returned `LAMP_COMMAND_HAZARD`
- Physical blink output was not executed

Result: PARTIAL

## TC-LAMP-003

Requirements:

- REQ-LAMP-006
- REQ-LAMP-007

Test level: Unit / integration

Inputs:

- Left and right requests active simultaneously
- Vehicle message age transitions from 99 ms to 100 ms

Expected:

- Both outputs use the same blink phase before timeout
- Both outputs are OFF at and after the timeout threshold
- Input status remains unchanged during command arbitration

Actual:

- Simultaneous requests returned `LAMP_COMMAND_HAZARD`
- Input status remained unchanged
- The 100 ms target-loop timeout boundary was not executed on hardware

Result: PARTIAL
