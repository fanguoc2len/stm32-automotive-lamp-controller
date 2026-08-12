# Automotive Lamp Controller Test Report

Execution date: 2026-08-12

## Automated verification summary

| Verification | Result | Evidence |
|---|---|---|
| Host behavior suite | PASS | 100 checks |
| CubeMX/source integration suite | PASS | 6 tests |
| Host syntax check of main/MSP/IRQ | PASS | warnings treated as errors |
| Cppcheck application analysis | PASS | warning/performance/portability profiles |
| Host line coverage | PASS | 97.89% of application-module lines |
| Full Cortex-M3 compile and link | PASS | GNU Arm Embedded 13.2.1 |
| Firmware size | PASS | 6,276 B flash image, 1,808 B static RAM |
| Target electrical/CAN/HIL tests | NOT RUN | hardware not available in this environment |

Commands used:

```bash
make test
make static-analysis
make firmware
git diff --check
```

## Traceability

| Test area | Requirements | Host result | Target result |
|---|---|---|---|
| Boot and fail-safe OFF | REQ-LAMP-001, REQ-LAMP-007 | PASS | NOT RUN |
| Exhaustive arbitration combinations | REQ-LAMP-002..005 | PASS | NOT RUN |
| Immediate ON and 500 ms blink | REQ-LAMP-006 | PASS | NOT RUN |
| Delayed update and tick wrap-around | REQ-LAMP-006 | PASS | NOT RUN |
| Timeout at 99/100 ms and wrap-around | REQ-LAMP-007 | PASS | NOT RUN |
| CAN DLC/null/boundary decoding | REQ-CAN-001, REQ-CAN-002 | PASS | NOT RUN |
| Queue FIFO, wrap, overflow, null handling | REQ-CAN-003 | PASS | NOT RUN |
| CAN filter, ISR, bus-off configuration | REQ-CAN-001, REQ-CAN-004 | PASS by source/config inspection | NOT RUN |
| PA5/PA6 mapping and boot low | REQ-HW-001 | PASS by source/config inspection | NOT RUN |
| SWD preservation | REQ-DBG-001 | PASS by source/config inspection | NOT RUN |

## Remaining target tests

1. Verify CAN reception at 500 kbit/s using a transceiver and repeated ID
   `0x321` frames with a period below 100 ms.
2. Measure PA5/PA6 first-response latency and 500 ms half-period with a logic
   analyzer, including CPU/interrupt load.
3. Stop CAN traffic and verify both outputs become low at the 100 ms boundary.
4. Force malformed frames, RX overload, error-passive, and bus-off conditions
   and inspect diagnostic state/recovery.
5. Test protected output drivers with representative lamp loads, shorts,
   reverse supply, temperature, and supply transients.
6. Validate HSI tolerance on the actual board or migrate CAN timing to a
   qualified external clock source.
