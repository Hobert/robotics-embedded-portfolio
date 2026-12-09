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

![Assembled STM32 expansion board with buttons and an OLED](assets/expansion-board.jpg)

The assembly and power-on photos come from the project archive and my engineering portfolio.

## Code

The public code is a standalone environment-sensor telemetry example. It demonstrates periodic acquisition, queue-based logging, and FIFO behavior using a lab sensor and console.

| File | What to look at |
| --- | --- |
| [freertos_telemetry.c](code/freertos_telemetry.c) | Two FreeRTOS tasks. One samples temperature at a fixed period, and the other logs the most recent reading. It requires a FreeRTOS kernel and two board-specific hooks. |
| [telemetry_buffer.c](code/telemetry_buffer.c) | Portable byte FIFO illustrating the separation of byte storage and consumption. The caller provides synchronization if multiple tasks share the same buffer. |
| [telemetry_demo.c](code/telemetry_demo.c) | Host example checking FIFO ordering, wraparound, empty reads, and full writes. |

Run the FIFO demo from this project directory with a C11 compiler.

```sh
cc -std=c11 -Wall -Wextra -pedantic code/telemetry_buffer.c code/telemetry_demo.c -o telemetry-demo
./telemetry-demo
```
