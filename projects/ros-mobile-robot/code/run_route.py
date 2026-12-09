"""Run the archived waypoint sequence against ROS move_base or a console demo."""

import argparse
import csv
import math
from pathlib import Path

from dispatch import Pose, dispatch


def load_route(path):
    with Path(path).open(encoding="utf-8", newline="") as file:
        poses = [
            Pose(float(r["x_m"]), float(r["y_m"]), float(r["yaw_deg"]))
            for r in csv.DictReader(file)
        ]
    if not poses or not all(
        math.isfinite(value) for pose in poses
        for value in (pose.x_m, pose.y_m, pose.yaw_deg)
    ):
        raise ValueError("route must contain valid, finite poses")
    return poses


def ros_executor():
    import actionlib
    import rospy
    from actionlib_msgs.msg import GoalStatus
    from move_base_msgs.msg import MoveBaseAction, MoveBaseGoal

    rospy.init_node("portfolio_navigation_route")
    client = actionlib.SimpleActionClient("move_base", MoveBaseAction)
    if not client.wait_for_server(rospy.Duration(10.0)):
        raise RuntimeError("move_base did not start")
    rospy.on_shutdown(client.cancel_goal)

    def execute(pose, timeout_s):
        goal = MoveBaseGoal()
        goal.target_pose.header.frame_id = "map"
        goal.target_pose.header.stamp = rospy.Time.now()
        goal.target_pose.pose.position.x = pose.x_m
        goal.target_pose.pose.position.y = pose.y_m
        half_yaw = math.radians(pose.yaw_deg) / 2.0
        goal.target_pose.pose.orientation.z = math.sin(half_yaw)
        goal.target_pose.pose.orientation.w = math.cos(half_yaw)
        client.send_goal(goal)
        if not client.wait_for_result(rospy.Duration(timeout_s)):
            client.cancel_goal()
            return "timeout"
        state = client.get_state()
        return "succeeded" if state == GoalStatus.SUCCEEDED else f"failed ({state})"

    return execute


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--route", type=Path, default=Path(__file__).with_name("route.csv"))
    parser.add_argument("--ros", action="store_true", help="send goals to a running ROS 1 stack")
    parser.add_argument(
        "--demo-timeout-at", type=int, metavar="N", help="simulate a timeout at goal N"
    )
    args = parser.parse_args()
    route = load_route(args.route)
    if args.demo_timeout_at is not None and (
        args.ros or not 1 <= args.demo_timeout_at <= len(route)
    ):
        parser.error("--demo-timeout-at must select a goal in the console demo")

    calls = 0

    def demo_executor(pose, timeout_s):
        nonlocal calls
        calls += 1
        print(f"goal {calls}: {pose}; limit = {timeout_s:g}s")
        return "timeout" if calls == args.demo_timeout_at else "succeeded"

    try:
        execute = ros_executor() if args.ros else demo_executor
        return 0 if dispatch(route, execute) else 1
    except RuntimeError as error:
        parser.exit(1, f"{error}\n")


if __name__ == "__main__":
    raise SystemExit(main())
