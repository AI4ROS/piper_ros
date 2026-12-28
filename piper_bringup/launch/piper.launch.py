# Copyright (C) 2024 Miguel Ángel González Santamarta
#
# This program is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation, either version 3 of the License, or
# (at your option) any later version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program.  If not, see <https://www.gnu.org/licenses/>.

import os
from launch_ros.actions import Node
from launch import LaunchDescription
from launch.conditions import IfCondition
from launch.substitutions import LaunchConfiguration, PythonExpression
from ament_index_python.packages import get_package_share_directory


def generate_launch_description():

    config_dir = os.path.join(get_package_share_directory("piper_bringup"), "config")

    piper_params_file = LaunchConfiguration(
        "piper_params_file",
        default=os.path.join(config_dir, "piper.yaml"),
    )

    return LaunchDescription(
        [
            Node(
                package="piper_ros",
                executable="piper_node",
                name="piper_node",
                parameters=[piper_params_file],
                remappings=[("audio", "audio/out")],
            ),
            Node(
                package="audio_common",
                executable="audio_player_node",
                name="player_node",
                namespace="audio",
                parameters=[
                    {
                        "channels": LaunchConfiguration("channels", default=1),
                    }
                ],
                remappings=[("audio", "out")],
                condition=IfCondition(
                    PythonExpression(
                        [LaunchConfiguration("launch_audio_player", default=True)]
                    )
                ),
            ),
        ]
    )
