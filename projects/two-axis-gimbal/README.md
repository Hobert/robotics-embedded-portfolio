# Two-Axis Gimbal and Vision Control System

July to August 2025 · Team lead · National Undergraduate Electronic Design Contest

## My contribution

- Designed the system, selected the hardware, and developed the STM32F407 firmware.
- Used FreeRTOS to implement periodic sampling and serial logging tasks.
- Configured DMA reception with UART idle-line detection across multiple serial ports. Used ring buffers to separate incoming serial data from packet parsing.
- Brought up the board and integrated the buttons and OLED status display. Verified communication between peripherals and the main controller during board-level testing.

## Project source excerpts

| File | What it shows |
| --- | --- |
| [key_input_excerpt.c](code/archive/key_input_excerpt.c) | The board's original STM32 HAL routine for reading four physical buttons. |
| [oled_startup_excerpt.c](code/archive/oled_startup_excerpt.c) | The original display startup routine, which initializes and clears the OLED. |

These excerpts are from the archived competition firmware. They depend on the board support package and display driver.

## Hardware and testing

The team received Guangdong First Prize. These two photos show the assembled expansion board and its OLED during power-on testing.

<table><tr>
<td width="50%"><a href="assets/board-bring-up.png"><img src="assets/board-bring-up.png" alt="Prototype board and OLED during power-on testing" width="285"></a></td>
<td width="50%"><a href="assets/expansion-board.jpg"><img src="assets/expansion-board.jpg" alt="Assembled expansion board with buttons and OLED" width="420"></a></td>
</tr><tr><td>OLED power-on test</td><td>Expansion board assembly</td></tr></table>

## Standalone telemetry demonstration

This separately prepared lab example demonstrates periodic sensor acquisition, queue-based logging, and serial FIFO behavior.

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
