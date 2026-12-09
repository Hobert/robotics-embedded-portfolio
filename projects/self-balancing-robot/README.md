# Five-Bar Self-Balancing Robot

October 2024 to May 2025 · National University Students Intelligent Car Race, Wheel-Leg Division

## My contribution

- Implemented cascaded PID for body balance, using an outer pitch-angle loop and an inner angular-rate loop. Used a lookup table to set the height of the five-bar legs.
- Calibrated the three-axis gyroscope bias and used a second-order complementary filter to estimate attitude.
- Processed CCD images on a single TC264 core to identify course features and used differential wheel speed to steer the robot.
- Built a pitch model in MATLAB/Simulink to simulate the cascaded angle and angular-rate control loops.

## Prototype and course tests

<img src="assets/robot.png" alt="Five-bar, two-wheel robot prototype" width="310">

The robot was tested on staggered single-sided bridges and transverse steps. The course specifications were 10–25 cm between bridge elements and up to 5 cm in step height.

![Robot on the transverse step course](assets/transverse-step.png)

## Attitude data

![Recorded angular velocity, raw accelerometer input, and filter output](assets/attitude-filter.png)

Recorded traces from the original project deck. Red is angular velocity, green is raw accelerometer input, and blue is the filter output.

![Comparison of three-axis gyroscope data before and after bias correction](assets/gyroscope-calibration.png)
