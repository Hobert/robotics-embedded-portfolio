# ROS Omnidirectional Mobile Robot

October 2023 to January 2025 · China Robot and Artificial Intelligence Competition

## My contribution

- Validated the navigation stack in Gazebo, then deployed ROS on an Intel NUC connected to the robot's STM32F4 chassis and a lidar.
- Integrated Gmapping for occupancy-grid mapping, AMCL for localization, and DWA for local planning and obstacle avoidance.
- Implemented a Python dispatcher with ROS `actionlib` and `move_base`. The dispatcher sends six goal poses in order, checks the execution status, and cancels a goal if it exceeds the configured 60-second timeout.
- Integrated vision-based object counting, digit recognition, and arithmetic recognition. Published results as ROS messages and integrated wake-word detection, Mandarin speech recognition, and text-to-speech.

## Validation

The robot was tested on the competition course. Our team received a national second prize in Autonomous Navigation in 2024.

| Navigation configuration | Value |
| --- | --- |
| Goal poses | 6 |
| Per-goal timeout | 60 s |
| Occupancy-grid resolution | 2 cm per cell |

![Occupancy grid with six numbered goal positions](assets/navigation-map.png)

The markers represent configured goal positions. Grid resolution is a map setting.
