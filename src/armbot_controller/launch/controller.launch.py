import os

from ament_index_python.packages import get_package_share_directory

from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, RegisterEventHandler
from launch.conditions import UnlessCondition
from launch.event_handlers import OnProcessExit
from launch.substitutions import Command, LaunchConfiguration

from launch_ros.actions import Node
from launch_ros.parameter_descriptions import ParameterValue


def generate_launch_description():

    is_sim = LaunchConfiguration("is_sim")

    is_sim_arg = DeclareLaunchArgument(
        "is_sim",
        default_value="True",
    )

    # Only used for the real robot (in simulation Gazebo owns the controller manager)
    robot_description = ParameterValue(
        Command(
            [
                "xacro ",
                os.path.join(
                    get_package_share_directory("armbot_description"),
                    "urdf",
                    "armbot.urdf.xacro",
                ),
                " is_sim:=False",
            ]
        ),
        value_type=str,
    )

    robot_state_publisher_node = Node(
        package="robot_state_publisher",
        executable="robot_state_publisher",
        parameters=[{"robot_description": robot_description,
                     "use_sim_time": False}],
        condition=UnlessCondition(is_sim),
    )

    # yaml first, then the dict, so use_sim_time=False wins on the real robot
    controller_manager = Node(
        package="controller_manager",
        executable="ros2_control_node",
        parameters=[
            os.path.join(
                get_package_share_directory("armbot_controller"),
                "config",
                "armbot_controllers.yaml",
            ),
            {"robot_description": robot_description,
             "use_sim_time": is_sim},
        ],
        condition=UnlessCondition(is_sim),
    )

    def spawner(name):
        return Node(
            package="controller_manager",
            executable="spawner",
            arguments=[name, "--controller-manager", "/controller_manager",
                       "--controller-manager-timeout", "60"],
        )

    joint_state_broadcaster_spawner = spawner("joint_state_broadcaster")
    arm_controller_spawner = spawner("arm_controller")
    gripper_controller_spawner = spawner("gripper_controller")

    # One after another: broadcaster -> arm -> gripper
    after_jsb = RegisterEventHandler(
        OnProcessExit(target_action=joint_state_broadcaster_spawner,
                      on_exit=[arm_controller_spawner])
    )
    after_arm = RegisterEventHandler(
        OnProcessExit(target_action=arm_controller_spawner,
                      on_exit=[gripper_controller_spawner])
    )

    return LaunchDescription(
        [
            is_sim_arg,
            robot_state_publisher_node,
            controller_manager,
            joint_state_broadcaster_spawner,
            after_jsb,
            after_arm,
        ]
    )