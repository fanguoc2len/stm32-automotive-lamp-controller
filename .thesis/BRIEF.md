# Project Brief

## Objective

Complete the physical two-channel output of the STM32 automotive lamp
controller. Keep the left lamp on active-high PA5 and map the existing logical
right lamp to active-high PA6.

## Scope and constraints

- Configure PA5 and PA6 as push-pull, no-pull, low-speed GPIO outputs that boot
  OFF.
- Preserve the shared 500 ms blink phase, hazard synchronization, and 100 ms
  message timeout behavior.
- Keep CubeMX, firmware, requirements, README, and automated checks consistent.
- Treat both pins as logic controls for protected external drivers; never drive
  automotive lamp loads directly from the MCU.

## Acceptance

PA5 drives only the left logical state, PA6 drives only the right logical state,
hazard drives both from the common phase, host checks pass, and unavailable
target electrical/timing evidence remains explicitly marked NOT RUN.
