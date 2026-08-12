# Automotive Lamp Controller Requirements

## Requirements

### REQ-LAMP-001 — Safe initialization

After initialization, the left and right lamp outputs shall be OFF.

### REQ-LAMP-002 — Hazard priority

When `HAZARD_REQUEST` is active, both lamps shall blink synchronously.
`HAZARD_REQUEST` shall have priority over individual left and right requests.

### REQ-LAMP-003 — Left turn request

When `IGNITION_ON` is active, `HAZARD_REQUEST` is inactive, and
`LEFT_REQUEST` is active, the left lamp shall blink and the right lamp shall
remain OFF.

### REQ-LAMP-004 — Right turn request

When `IGNITION_ON` is active, `HAZARD_REQUEST` is inactive, and
`RIGHT_REQUEST` is active, the right lamp shall blink and the left lamp shall
remain OFF.

### REQ-LAMP-005 — Blink timing

A blinking lamp shall toggle its output every 500 ms.

### REQ-LAMP-006 — Simultaneous requests

When `LEFT_REQUEST` and `RIGHT_REQUEST` are active simultaneously, the
controller shall operate both lamps synchronously as hazard lamps regardless
of the `HAZARD_REQUEST` value.
The original input status shall remain unchanged.

### REQ-LAMP-007 — Communication timeout

When no valid vehicle message has been received for 100 ms, the controller
shall clear the active vehicle status and switch both lamp outputs OFF.

### REQ-LAMP-008 — Physical output mapping

The left lamp command shall drive the active-high PA5 output and the right lamp
command shall drive the active-high PA6 output. Both pins are logic-level
control signals for external protected lamp drivers and shall not directly
supply an automotive lamp load.
