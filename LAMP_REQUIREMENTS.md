# Automotive Lamp Controller V1

## Requirements

REQ-LAMP-001:
After initialization, the left and right lamps shall be OFF.

REQ-LAMP-002:
When HAZARD_REQUEST is active, both lamps shall blink synchronously.
HAZARD_REQUEST shall have priority over left and right requests.

REQ-LAMP-003:
When IGNITION_ON is active, HAZARD_REQUEST is inactive, and
LEFT_REQUEST is active, the left lamp shall blink and the right lamp
shall remain OFF.

REQ-LAMP-004:
When IGNITION_ON is active, HAZARD_REQUEST is inactive, and
RIGHT_REQUEST is active, the right lamp shall blink and the left lamp
shall remain OFF.

REQ-LAMP-005:
A blinking lamp shall toggle its output every 500 ms.

REQ-LAMP-006:
Two accepted button events shall be separated by at least 50 ms.
Events occurring earlier shall be ignored.

REQ-LAMP-007:
When LEFT_REQUEST and RIGHT_REQUEST are active simultaneously,
the controller shall operate both lamps synchronously as hazard lamps,
regardless of the HAZARD_REQUEST value.
The original input status shall remain unchanged.