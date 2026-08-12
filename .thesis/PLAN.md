# Approved Plan

1. Add PA6 as a locked GPIO output in the CubeMX configuration.
2. Define stable PA5-left and PA6-right mappings and initialize both outputs low.
3. Write each computed logical lamp state to its corresponding hardware pin.
4. Add source-level regression coverage and a HAL/CMSIS syntax check.
5. Update requirements, test evidence, and README with electrical limitations.
6. Run `make test` and inspect the final diff before gated release.

The main risks are PA6 alternate-function conflicts and unsafe direct lamp
loads. The current project enables no conflicting PA6 peripheral, and the
documentation requires a protected external driver stage.
