# Day 1 Teaching Packet

## Wire physical right-lamp GPIO

### Knowledge to explain

- The original defect was in GPIO adaptation, not command arbitration.
- A shared blink phase keeps hazard outputs synchronous.
- Host verification cannot replace target electrical and timing tests.

### Decisions

- Used PA6 because the official datasheet confirms it is available and no configured peripheral conflicts with it.
- Kept both outputs active high and required external protected drivers.

### Remaining problems

- No target board or ARM cross-compiler was available for electrical, timing, or full target-build evidence.
