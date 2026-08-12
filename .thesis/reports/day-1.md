# Day 1 Report

## Wire physical right-lamp GPIO

Goal: Map the logical right lamp to PA6 and keep all representations consistent.

### Actions

- Configured PA6 as a locked GPIO output alongside PA5.
- Added explicit PA5-left and PA6-right mappings and hardware writes.
- Initialized both outputs low and added configuration regression checks.
- Updated requirements, test report, README, and host verification.

### Evidence

- make test passed 26 application checks and 4 GPIO configuration checks.
- Core/Src/main.c passed a syntax check with HAL/CMSIS headers.
- git diff --check passed.

Result: PA5 now drives the left state and PA6 drives the right state; hazard writes the shared blink phase to both outputs.
