# Automotive Lamp Controller Requirements

## Functional requirements

### REQ-LAMP-001 — Safe initialization

After initialization and on fatal software error, the left and right lamp
outputs shall be OFF.

### REQ-LAMP-002 — Hazard priority

When `HAZARD_REQUEST` is active, both lamps shall blink synchronously. Hazard
shall have priority over individual left and right requests and shall not
require ignition.

### REQ-LAMP-003 — Left turn request

When ignition is ON, hazard is inactive, and `LEFT_REQUEST` is active, the left
lamp shall blink and the right lamp shall remain OFF.

### REQ-LAMP-004 — Right turn request

When ignition is ON, hazard is inactive, and `RIGHT_REQUEST` is active, the
right lamp shall blink and the left lamp shall remain OFF.

### REQ-LAMP-005 — Simultaneous requests

Simultaneous left and right requests shall be handled as hazard without
modifying the input status.

### REQ-LAMP-006 — Blink timing

A new active command shall start with its output ON immediately. Active outputs
shall then toggle every 500 ms and left/right hazard outputs shall use one
shared phase. Timing arithmetic shall remain correct across a 32-bit tick wrap.

### REQ-LAMP-007 — Communication timeout

Until a valid vehicle frame is received, and at or after 100 ms without another
valid frame, both outputs shall be OFF.

### REQ-CAN-001 — Accepted frame

The controller shall accept only an 11-bit standard CAN data frame with ID
`0x321` and DLC 4 for vehicle status.

### REQ-CAN-002 — Signal decoding

The vehicle frame shall decode little-endian engine-speed raw data divided by
four, coolant temperature with a -40 degree offset, and ignition/left/right/
hazard flags from byte 3 bits 0..3.

### REQ-CAN-003 — Receive buffering

CAN frames shall be transferred from interrupt context to the main loop through
a bounded FIFO queue. Queue overflow and decode failures shall be observable as
diagnostic fault bits.

### REQ-CAN-004 — CAN error supervision

The CAN controller shall use automatic bus-off recovery and expose bus-off as a
diagnostic fault bit.

### REQ-HW-001 — Output mapping

Left shall drive active-high PA5 and right shall drive active-high PA6. Both
outputs shall boot low.

### REQ-HW-002 — External interfaces

PA11/PA12 shall connect to a CAN transceiver. PA5/PA6 shall connect only to
protected external lamp drivers and shall not directly supply lamp loads.

### REQ-DBG-001 — Debug access

SWD shall remain enabled on PA13/PA14.
