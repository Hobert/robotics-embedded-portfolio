# Five-Bar Self-Balancing Robot

October 2024 to May 2025 · National University Students Intelligent Car Race, Wheel-Leg Division

## My contribution

- Implemented cascaded PID for body balance, using an outer pitch-angle loop and an inner angular-rate loop. Used a lookup table to set the height of the five-bar legs.
- Calibrated the three-axis gyroscope bias and used a second-order complementary filter to estimate attitude.
- Processed CCD images on a single TC264 core to identify course features and used differential wheel speed to steer the robot.
- Built a pitch model in MATLAB/Simulink to simulate the cascaded angle and angular-rate control loops.

## Prototype and course tests

<table><tr>
<td width="50%"><a href="assets/robot.png"><img src="assets/robot.png" alt="Five-bar, two-wheel robot prototype" width="290"></a></td>
<td width="50%"><a href="assets/five-bar-linkage.png"><img src="assets/five-bar-linkage.png" alt="CAD view of the five-bar wheel-leg mechanism" width="275"></a></td>
</tr><tr><td>Robot prototype</td><td>Five-bar linkage CAD</td></tr></table>

The robot was tested on staggered single-sided bridges and transverse steps. The course specifications were 10–25 cm between bridge elements and up to 5 cm in step height.

<table><tr>
<td width="50%"><a href="assets/transverse-step.png"><img src="assets/transverse-step.png" alt="Robot on the transverse step course" width="375"></a></td>
<td width="50%"><a href="assets/staggered-bridge.jpg"><img src="assets/staggered-bridge.jpg" alt="Robot on the staggered bridge course" width="375"></a></td>
</tr><tr><td>Transverse step</td><td>Staggered bridge</td></tr></table>

## Attitude data

![Recorded angular velocity, raw accelerometer input, and filter output](assets/attitude-filter.png)

Recorded traces from the original project deck. Red is angular velocity, green is raw accelerometer input, and blue is the filter output.

![Comparison of three-axis gyroscope data before and after bias correction](assets/gyroscope-calibration.png)

The mechanical render, course frames, and recorded traces come from the original project deck. The traces show the sensing and calibration work on the prototype.

## Code

| File | What to look at |
| --- | --- |
| [PID.c](code/PID.c) and [PID.h](code/PID.h) | TC264 project PID module, including controller state, integral clamping, and output saturation. The portfolio copy corrects duplicate application of the integral gain in the archived routine. |
| [Akebi_imu.c](code/Akebi_imu.c) and [Akebi_imu.h](code/Akebi_imu.h) | Original board-dependent application code for IMU initialization and attitude processing. It refers to the original board support package. |
| [leg_height_table.c](code/archive/leg_height_table.c) | Original three-position leg-height presets for the four linkage actuators, stored as signed 16-bit values to preserve the original numbers. |
| [pid_demo.c](code/pid_demo.c) | Host example exercising one cascaded angle/rate update, integral clamping, and output saturation. |

Run the PID demo from this project directory with a C11 compiler.

```sh
cc -std=c11 -Wall -Wextra -pedantic code/PID.c code/pid_demo.c -o pid-demo
./pid-demo
```
