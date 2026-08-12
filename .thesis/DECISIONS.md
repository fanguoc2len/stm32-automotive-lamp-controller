# Technical Decisions

## PA6 right-lamp mapping

DS5319 identifies PA6 as an I/O on the STM32F103RBT6 LQFP64 package. It is used
for the right active-high logic signal while PA5 remains the left signal. Both
outputs share GPIOA initialization and require external protected load drivers.
