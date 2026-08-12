# STM32 Automotive Lamp Controller

[![Firmware CI](https://github.com/fanguoc2len/stm32-automotive-lamp-controller/actions/workflows/ci.yml/badge.svg)](https://github.com/fanguoc2len/stm32-automotive-lamp-controller/actions/workflows/ci.yml)

Firmware for an STM32F103RBT6 that receives vehicle status over CAN and drives
two logic-level automotive lamp control outputs.

## Quick start

```bash
git clone https://github.com/fanguoc2len/stm32-automotive-lamp-controller.git
cd stm32-automotive-lamp-controller
make test
make static-analysis
make firmware
```

`make firmware` requires `arm-none-eabi-gcc`; the host-side checks only require
a C compiler, Python 3, and GNU Make.

## Implemented behavior

- CAN1 reception at 500 kbit/s on PA11 (RX) and PA12 (TX)
- Exact 11-bit CAN filter for standard data frame ID `0x321`
- Interrupt-driven single-producer/single-consumer receive queue
- Engine speed, coolant temperature, and lamp request decoding
- Hazard priority and synchronized left/right output
- Immediate first ON phase followed by a 500 ms half-period
- 100 ms communication timeout with fail-safe outputs OFF
- CAN queue overflow, decode, timeout, and bus-off diagnostics
- SWD retained on PA13/PA14 for ST-Link debugging

## Data flow

```text
CAN transceiver
      |
PA11/PA12 - CAN1 filter 0x321 - RX ISR - SPSC queue
                                                |
                                                v
                                      signal decoder
                                                |
                                      freshness monitor
                                                |
                                      command arbitration
                                                |
                                      common blink phase
                                         |            |
                                         v            v
                                    PA5 left      PA6 right
```

## CAN frame

The controller accepts standard data frames with ID `0x321` and DLC 4.

| Byte | Signal | Encoding |
|---|---|---|
| 0..1 | Engine speed | little-endian raw value / 4 rpm |
| 2 | Coolant temperature | raw value - 40 degrees Celsius |
| 3 bit 0 | Ignition | 1 = ON |
| 3 bit 1 | Left request | 1 = active |
| 3 bit 2 | Right request | 1 = active |
| 3 bit 3 | Hazard request | 1 = active |

Hazard does not require ignition. A simultaneous left and right request is
treated as hazard. Individual left/right requests require ignition.

## Pinout and electrical boundary

| Pin | Function | Configuration |
|---|---|---|
| PA5 | Left lamp control | push-pull, active high |
| PA6 | Right lamp control | push-pull, active high |
| PA11 | CAN1 RX | input from CAN transceiver |
| PA12 | CAN1 TX | alternate-function output to CAN transceiver |
| PA13 | SWDIO | ST-Link debug |
| PA14 | SWCLK | ST-Link debug |

PA5 and PA6 are logic-control signals only. Do not connect automotive lamps
directly to the MCU. Use protected automotive-rated drivers and a CAN
transceiver, with suitable supply protection and common ground.

The current configuration derives CAN timing from the 8 MHz HSI. It builds to
500 kbit/s with 16 time quanta and an 87.5% sample point. For a real vehicle or
EMC-sensitive design, validate oscillator tolerance and normally use a suitable
external crystal/clock source.

## Build and verification

Host tests and integration checks:

```bash
make test
make static-analysis
```

Full Cortex-M3 compile/link, requiring GNU Arm Embedded Toolchain:

```bash
make firmware
```

Generated artifacts are placed in `build-firmware/`:

- `AutomotiveLampController.elf`
- `AutomotiveLampController.hex`
- `AutomotiveLampController.bin`
- `AutomotiveLampController.map`

The project can also be imported directly into STM32CubeIDE. The corresponding
CubeMX configuration is
[AutomotiveLampController.ioc](AutomotiveLampController.ioc).

## Verification status

Automated host tests cover all 16 lamp request combinations, blink boundaries,
message timeout boundaries, tick wrap-around, CAN decoding, status APIs, and
queue overflow/FIFO behavior. The current suite contains 100 host assertions and
6 project-configuration checks. CI also performs a full ARM firmware build.

Electrical levels, CAN bus interoperability, output timing under interrupt
load, driver protection, and real lamp loads still require target/HIL testing.
See the [requirements](docs/REQUIREMENTS.md) and
[test report](docs/TEST_REPORT.md).
