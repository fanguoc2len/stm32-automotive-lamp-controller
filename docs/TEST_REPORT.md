# Automotive Lamp Controller Test Report

Hardware-dependent test cases are intentionally marked `NOT RUN` until a
target board or automated host test harness is available.

## TC-LAMP-001

Requirement: REQ-LAMP-001

Test level: Unit

Input: `vehicle_status = 0`

Expected: `LAMP_COMMAND_OFF`

Actual: Not executed

Result: NOT RUN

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

Actual: Not executed

Result: NOT RUN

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

Actual: Not executed

Result: NOT RUN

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

Actual: Not executed

Result: NOT RUN
