"""Original goto method from the archived navigation_goals.py.

This excerpt expects an initialized ROS action client and the three callbacks
on the original class. Use ../run_route.py for the standalone example.
"""
from math import pi

import rospy
from move_base_msgs.msg import MoveBaseGoal
from tf_conversions import transformations


def goto(self, p):
    goal = MoveBaseGoal()

    goal.target_pose.header.frame_id = 'map'
    goal.target_pose.header.stamp = rospy.Time.now()
    goal.target_pose.pose.position.x = p[0]
    goal.target_pose.pose.position.y = p[1]
    q = transformations.quaternion_from_euler(0.0, 0.0, p[2]/180.0*pi)
    goal.target_pose.pose.orientation.x = q[0]
    goal.target_pose.pose.orientation.y = q[1]
    goal.target_pose.pose.orientation.z = q[2]
    goal.target_pose.pose.orientation.w = q[3]

    self.move_base.send_goal(goal, self._done_cb, self._active_cb, self._feedback_cb)
    return True
