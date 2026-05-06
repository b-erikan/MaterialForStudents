import os
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch_ros.actions import Node
from ament_index_python.packages import get_package_share_directory

def generate_launch_description():
    # 1. Declare Arguments
    mode_arg = DeclareLaunchArgument(
        'mode',
        default_value='localization',
        description='Mode of operation: mapping or localization'
    )

    # 2. Realsense Camera Launch
    realsense_launch = IncludeLaunchDescription(
        PythonLaunchDescriptionSource([
            os.path.join(get_package_share_directory('realsense2_camera'), 'launch', 'rs_launch.py')
        ]),
        launch_arguments={
            'align_depth.enable': 'true',
            'pointcloud.enable': 'true',
        }.items()
    )

    # 3. URG Lidar Node
    lidar_node = Node(
        package='urg_node',
        executable='urg_node_driver',
        name='urg_node_driver',
        parameters=[{
            'serial_port': '/dev/ttyACM0',
            'frame_id': 'laser' 
        }],
        output='screen'
    )

    # --- THE MISSING PART ---
    # Return the LaunchDescription object containing all your actions
    return LaunchDescription([
        mode_arg,
        realsense_launch,
        lidar_node
    ])