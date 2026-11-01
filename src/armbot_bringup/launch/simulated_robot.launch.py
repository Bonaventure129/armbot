import os

from ament_index_python.packages import get_package_share_directory

from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, ExecuteProcess, IncludeLaunchDescription
from launch.conditions import IfCondition
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.substitutions import LaunchConfiguration

from launch_ros.actions import Node


def generate_launch_description():

    use_voice = LaunchConfiguration("use_voice")
    voice_python = LaunchConfiguration("voice_python")

    use_voice_arg = DeclareLaunchArgument(
        "use_voice",
        default_value="false",
        description="Also start the microphone node (needs the Vosk environment)",
    )

    # Python that has vosk + sounddevice installed (the virtual environment from the setup)
    voice_python_arg = DeclareLaunchArgument(
        "voice_python",
        default_value=os.path.expanduser("~/armbot_voice_env/bin/python3"),
    )

    gazebo = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(
            os.path.join(
                get_package_share_directory("armbot_description"),
                "launch",
                "gazebo.launch.py",
            )
        ),
    )

    controller = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(
            os.path.join(
                get_package_share_directory("armbot_controller"),
                "launch",
                "controller.launch.py",
            )
        ),
        launch_arguments={"is_sim": "True"}.items(),
    )

    moveit = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(
            os.path.join(
                get_package_share_directory("armbot_moveit"),
                "launch",
                "moveit.launch.py",
            )
        ),
        launch_arguments={"is_sim": "True"}.items(),
    )

    task_server = Node(
        package="armbot_voice",
        executable="task_server",
        output="screen",
        parameters=[{"use_sim_time": True}],
    )

    voice = ExecuteProcess(
        cmd=[voice_python, "-m", "armbot_voice.voice_commander"],
        output="screen",
        condition=IfCondition(use_voice),
    )

    return LaunchDescription(
        [
            use_voice_arg,
            voice_python_arg,
            gazebo,
            controller,
            moveit,
            task_server,
            voice,
        ]
    )