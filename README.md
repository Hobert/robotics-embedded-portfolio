# Robotics & Embedded Systems Portfolio

I'm Hongbo Xiao, an electronics engineering student at Guangdong Ocean University. I work on robot software and embedded control, from prototyping in simulation to troubleshooting on physical hardware.

[View the full engineering portfolio (PDF, Chinese)](portfolio/Hongbo_Xiao_Engineering_Portfolio.pdf)

## Portfolio overview

The portfolio covers four projects: an STM32 development board, a ROS omnidirectional mobile robot, a two-axis gimbal and vision control system, and a five-bar self-balancing robot. It documents my contributions to firmware development, board bring-up, robot navigation, and motion control through prototype photos, navigation maps, and recorded test plots. It also includes my published research and selected competition awards.

作品集收录 STM32 开发板、ROS 全向移动机器人、二维云台与视觉控制系统、五连杆平衡轮腿智能车四项工程实践。结合实物照片、导航地图和调试曲线，展示我在嵌入式固件、板级联调、机器人导航和运动控制中的具体工作，并附论文成果与竞赛荣誉。

## Project code and evidence

| Project | My contributions | Engineering evidence and code |
| --- | --- | --- |
| [ROS Omnidirectional Mobile Robot](https://github.com/Hobert/robotics-embedded-portfolio/tree/main/projects/ros-mobile-robot) | Deployed ROS on an Intel NUC, integrated the STM32F4 chassis, and implemented multi-goal navigation and voice interaction | Prototype photo, competition map, archived route, and a runnable waypoint demo |
| [Two-Axis Gimbal and Vision Control System](https://github.com/Hobert/robotics-embedded-portfolio/tree/main/projects/two-axis-gimbal) | Led the team and developed the STM32F407 firmware, including FreeRTOS sampling and logging and asynchronous UART communication | Original board photos, a standalone telemetry demo, and Guangdong First Prize |
| [Five-Bar Self-Balancing Robot](https://github.com/Hobert/robotics-embedded-portfolio/tree/main/projects/self-balancing-robot) | Implemented attitude estimation, cascaded PID, and CCD-based line following. Modeled pitch dynamics in Simulink | Competition footage stills, recorded attitude traces, TC264 source excerpts, and a host-buildable PID demo |

Each case study identifies which files came from the project archive and which were prepared as standalone demonstrations. The quick-start commands on each page run with Python or a C compiler and do not require the physical robots.
