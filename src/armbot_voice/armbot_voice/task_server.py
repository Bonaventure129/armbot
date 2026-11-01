#!/usr/bin/env python3
"""
task_server - turns simple task commands into MoveIt motions.

Action server  /armbot_task   (armbot_msgs/action/ArmbotTask)
    goal.command: turn_left, raise_arm, open_gripper, home, save_position, stop, ...

Every motion is planned and executed by MoveIt's move_group (action /move_action),
so it uses the planning scene, collision checking and the MoveIt controllers.
Requires: Gazebo (or the robot), controller.launch.py and moveit.launch.py.
"""
import threading
import time

import rclpy
from armbot_msgs.action import ArmbotTask
from moveit_msgs.action import MoveGroup
from moveit_msgs.msg import Constraints, JointConstraint, MoveItErrorCodes
from rclpy.action import ActionClient, ActionServer, CancelResponse, GoalResponse
from rclpy.callback_groups import ReentrantCallbackGroup
from rclpy.executors import MultiThreadedExecutor
from rclpy.node import Node
from sensor_msgs.msg import JointState

from armbot_voice import commands as cmd

ERROR_NAMES = {
    1: "success", -1: "planning failed", -2: "invalid motion plan", -4: "control failed",
    -6: "timed out", -7: "cancelled", -10: "start state in collision",
    -12: "goal in collision", -14: "goal constraints violated", -15: "invalid group name",
    -16: "invalid goal constraints", -31: "no IK solution", 99999: "failure",
}


class TaskServer(Node):
    def __init__(self):
        super().__init__("task_server")
        self.declare_parameter("step", 0.2)                    # rad per command
        self.declare_parameter("velocity_scaling", 0.5)
        self.declare_parameter("acceleration_scaling", 0.5)
        self.declare_parameter("planning_time", 3.0)

        self.step = self.get_parameter("step").value
        self.pos = {}
        self.saved = None
        self.active_handle = None            # MoveGroup goal being executed
        self.lock = threading.Lock()         # one motion at a time

        group = ReentrantCallbackGroup()
        self.create_subscription(JointState, "/joint_states", self._on_joint_states, 10,
                                 callback_group=group)
        self.move_client = ActionClient(self, MoveGroup, "/move_action", callback_group=group)
        self.server = ActionServer(
            self, ArmbotTask, "armbot_task",
            execute_callback=self.execute,
            goal_callback=lambda goal: GoalResponse.ACCEPT,
            cancel_callback=lambda goal_handle: CancelResponse.ACCEPT,
            callback_group=group,
        )
        self.get_logger().info("Task server ready (waiting for commands on /armbot_task)")

    # ------------------------------------------------------------------ helpers
    def _on_joint_states(self, msg):
        for name, position in zip(msg.name, msg.position):
            self.pos[name] = position

    @staticmethod
    def _wait(future, timeout=None):
        end = None if timeout is None else time.time() + timeout
        while not future.done():
            if end is not None and time.time() > end:
                return False
            time.sleep(0.02)
        return True

    def _build_goal(self, group, targets):
        """Joint-space goal for a planning group: {joint_name: position}."""
        goal = MoveGroup.Goal()
        request = goal.request
        request.group_name = group
        request.pipeline_id = "ompl"
        request.num_planning_attempts = 3
        request.allowed_planning_time = float(self.get_parameter("planning_time").value)
        request.max_velocity_scaling_factor = float(
            self.get_parameter("velocity_scaling").value)
        request.max_acceleration_scaling_factor = float(
            self.get_parameter("acceleration_scaling").value)
        request.start_state.is_diff = True          # start from the current robot state

        constraints = Constraints()
        for joint, position in targets.items():
            joint_constraint = JointConstraint()
            joint_constraint.joint_name = joint
            joint_constraint.position = float(position)
            joint_constraint.tolerance_above = 0.001
            joint_constraint.tolerance_below = 0.001
            joint_constraint.weight = 1.0
            constraints.joint_constraints.append(joint_constraint)
        request.goal_constraints.append(constraints)

        goal.planning_options.plan_only = False      # plan AND execute
        goal.planning_options.planning_scene_diff.is_diff = True
        goal.planning_options.planning_scene_diff.robot_state.is_diff = True
        return goal

    def _plan_and_execute(self, group, targets):
        if not self.move_client.wait_for_server(timeout_sec=2.0):
            return False, "MoveIt is not running (no /move_action)"
        send_future = self.move_client.send_goal_async(self._build_goal(group, targets))
        if not self._wait(send_future, timeout=5.0):
            return False, "MoveIt did not answer"
        handle = send_future.result()
        if not handle.accepted:
            return False, "MoveIt rejected the goal"
        self.active_handle = handle
        result_future = handle.get_result_async()
        self._wait(result_future)                    # planning + execution
        self.active_handle = None
        code = result_future.result().result.error_code.val
        if code == MoveItErrorCodes.SUCCESS:
            return True, "done"
        return False, f"MoveIt: {ERROR_NAMES.get(code, f'error code {code}')}"

    def _cancel_active(self):
        handle = self.active_handle
        if handle is not None:
            handle.cancel_goal_async()

    # ------------------------------------------------------------------ commands
    def run_command(self, command):
        if command == "stop":
            self._cancel_active()
            return True, "stopped"
        if command == "small_steps":
            self.step = cmd.STEP_SMALL
            return True, f"step = {self.step} rad"
        if command == "big_steps":
            self.step = cmd.STEP_BIG
            return True, f"step = {self.step} rad"
        if command == "save_position":
            if not all(j in self.pos for j in cmd.ARM_JOINTS + [cmd.GRIPPER_JOINT]):
                return False, "no joint states yet"
            self.saved = {j: self.pos[j] for j in cmd.ARM_JOINTS + [cmd.GRIPPER_JOINT]}
            return True, "position saved"

        known = (set(cmd.MOVES) | {"open_gripper", "close_gripper", "home",
                                   "go_saved_position"})
        if command not in known:
            return False, f"unknown command '{command}'"

        self._cancel_active()                         # a new command replaces the old one
        with self.lock:
            return self._motion(command)

    def _arm_targets(self):
        return {j: self.pos[j] for j in cmd.ARM_JOINTS}

    def _motion(self, command):
        if not all(j in self.pos for j in cmd.ARM_JOINTS + [cmd.GRIPPER_JOINT]):
            return False, "no joint states yet"

        if command in cmd.MOVES:
            joint, direction = cmd.MOVES[command]
            current = self.pos[joint]
            target = cmd.clamp(joint, current + direction * self.step)
            if abs(target - current) < 1e-3:
                return False, f"{joint} is at its limit"
            targets = self._arm_targets()
            targets[joint] = target
            return self._plan_and_execute("arm", targets)

        if command == "home":
            return self._plan_and_execute("arm", {j: 0.0 for j in cmd.ARM_JOINTS})
        if command == "open_gripper":
            return self._plan_and_execute("gripper", {cmd.GRIPPER_JOINT: cmd.GRIPPER_OPEN})
        if command == "close_gripper":
            return self._plan_and_execute("gripper", {cmd.GRIPPER_JOINT: cmd.GRIPPER_CLOSED})
        if command == "go_saved_position":
            if not self.saved:
                return False, "nothing saved yet - say 'save position' first"
            ok, message = self._plan_and_execute(
                "arm", {j: self.saved[j] for j in cmd.ARM_JOINTS})
            if not ok:
                return ok, message
            return self._plan_and_execute(
                "gripper", {cmd.GRIPPER_JOINT: self.saved[cmd.GRIPPER_JOINT]})
        return False, f"unknown command '{command}'"

    # ------------------------------------------------------------------ action server
    def execute(self, goal_handle):
        command = goal_handle.request.command.strip().lower()
        self.get_logger().info(f"task: {command}")
        try:
            ok, message = self.run_command(command)
        except Exception as error:                   # keep the server alive
            ok, message = False, f"error: {error}"
        self.get_logger().info(f"   -> {'OK' if ok else 'FAILED'}: {message}")
        goal_handle.succeed()
        result = ArmbotTask.Result()
        result.success = ok
        result.message = message
        return result


def main(args=None):
    rclpy.init(args=args)
    node = TaskServer()
    executor = MultiThreadedExecutor(num_threads=4)
    executor.add_node(node)
    try:
        executor.spin()
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.try_shutdown()


if __name__ == "__main__":
    main()