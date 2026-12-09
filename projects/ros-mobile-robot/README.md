# ROS Omnidirectional Mobile Robot

October 2023 to January 2025 · China Robot and Artificial Intelligence Competition

<table><tr>
<td width="50%"><a href="assets/robot.png"><img src="assets/robot.png" alt="Omnidirectional competition robot with display and lidar" width="280"></a></td>
<td width="50%"><a href="assets/competition-course.jpg"><img src="assets/competition-course.jpg" alt="Autonomous navigation robot on the indoor course" width="400"></a></td>
</tr><tr><td>Competition prototype</td><td>Indoor navigation course</td></tr></table>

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

<a href="assets/navigation-map.png"><img src="assets/navigation-map.png" alt="Occupancy grid with six numbered goal positions" width="500"></a>

The markers represent configured goal positions. Grid resolution is a map setting.

## Code

| File | What to look at |
| --- | --- |
| [dispatch.py](code/dispatch.py) | Sequential dispatch, execution status, and route termination on failure |
| [run_route.py](code/run_route.py) | A console demo and a ROS 1 adapter for `move_base`. On timeout the adapter cancels the active goal. |
| [route.csv](code/route.csv) | Six poses transcribed from the archived ROS launch configuration. Coordinates are in meters, and yaw is in degrees. |
| [move_base_goal_excerpt.py](code/archive/move_base_goal_excerpt.py) | Original navigation-only excerpt showing how a map-frame goal and heading are passed to the ROS action client. |

Run the example from this project directory with Python 3.8 or later.

```sh
python code/run_route.py
python code/run_route.py --demo-timeout-at 3
```

The first command dispatches all six goals to a simulated executor. The second stops after a timeout at goal 3 and returns a nonzero exit status. The optional `--ros` adapter requires a running ROS 1 navigation stack and a route defined in that stack’s `map` frame. Use `--route PATH` to provide a route for your own map. The portfolio code was adapted from the original single-robot navigation workflow. The archived route is included as a test fixture.
