# Two-Axis Gimbal and Vision Control System

July to August 2025 · Team lead · National Undergraduate Electronic Design Contest

## My contribution

- Designed the system, selected the hardware, and developed the STM32F407 firmware.
- Used FreeRTOS to implement periodic sampling and serial logging tasks.
- Configured DMA reception with UART idle-line detection across multiple serial ports. Used ring buffers to separate incoming serial data from packet parsing.
- Brought up the board and integrated the buttons and OLED status display. Verified communication between peripherals and the main controller during board-level testing.

## Result

The team received Guangdong First Prize. The photo shows the board during a power-on test with the OLED status display.

<img src="assets/board-bring-up.png" alt="Powered STM32 prototype board with an OLED status display" width="390">
