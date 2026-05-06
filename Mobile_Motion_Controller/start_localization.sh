#!/bin/bash
set -e
WORKSPACE_DIR="/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller"
MODE="localization"
echo "Cleaning up any ghost processes and releasing hardware..."
pkill -f realsense2_camera_node 2>/dev/null || true
pkill -f urg_node_driver 2>/dev/null || true
pkill -f rtabmap 2>/dev/null || true
pkill -f IMU_manager 2>/dev/null || true
pkill -f start_com 2>/dev/null || true
pkill -f mecanum_odometry 2>/dev/null || true
sleep 2
cleanup() {
    echo -e "\n\n[Shutting down] Stopping nodes in safe order..."
    set +e
    kill -INT $ODOM_PID $RTAB_PID $KALMAN_PID 2/dev/null
    sleep 1
    kill -INT $REALSENSE_PID 2>/dev/null
    kill -INT $URG_PID       2>/dev/null
    kill -INT $IMU_PID       2>/dev/null
    sleep 2
    echo "Stopping CAN communication cleanly..."
    kill -INT $BASE_PID 2>/dev/null
    sleep 3
    kill -9 $ODOM_PID $RTAB_PID $REALSENSE_PID $URG_PID $IMU_PID $BASE_PID $KALMAN_PID 2/dev/null
    ros2 daemon stop 2>/dev/null
    echo "Done. Hardware is now available for next use."
    exit
}
trap cleanup SIGINT SIGTERM
if [ ! -d "$WORKSPACE_DIR" ]; then
    echo "Error: Directory $WORKSPACE_DIR does not exist."
    exit 1
fi
while [[ "$#" -gt 0 ]]; do
    case $1 in
        --mode)
            MODE="$2"
            shift 2
            ;;
        *)
            echo "Unknown parameter: $1"
            echo "Usage: $0 --mode [mapping|localization]"
            exit 1
            ;;
    esac
done
echo "Initializing robot software stack in '$MODE' mode..."
source "$WORKSPACE_DIR/install/setup.bash"
echo "Checking Base Communication..."
if ros2 node list | grep -q "/base_com_node"; then
    echo "base_com is already running."
else
    echo "Starting CAN Communication..."
    setsid ros2 run base_com start_com &
    BASE_PID=$!
fi
echo "Starting Mecanum Odometry..."
ros2 run state_estimator mecanum_odometry &
ODOM_PID=$!
echo "Starting Xsens IMU Manager..."
ros2 run xsens_mtw_driver IMU_manager > /tmp/imu_output.log 2>&1 &
IMU_PID=$!
echo "Waiting for IMU to connect (Timeout: 60s)..."
CONNECTED=false
for i in {1..60}; do
    if grep -q "Connected to MTw" /tmp/imu_output.log; then
        echo -e "\nIMU Connected successfully!"
        CONNECTED=true
        break
    fi
    echo -n "."
    sleep 1
done
if [ "$CONNECTED" = false ]; then
    echo -e "\nERROR: IMU node did not start properly."
    cleanup
fi
echo "Publishing Static Transforms..."
ros2 run tf2_ros static_transform_publisher --x 0.418 --y 0.0 --z -0.10 --yaw 0 --pitch 0 --roll 0 --frame-id base_link --child-frame-id camera_link &
ros2 run tf2_ros static_transform_publisher --x 0.3855 --y -0.2375 --z 0.205 --yaw -1.57 --pitch 0 --roll 0 --frame-id base_link --child-frame-id laser &
ros2 run tf2_ros static_transform_publisher --x 0 --y 0 --z 0 --yaw 0 --pitch 0 --roll 0 --frame-id map --child-frame-id odom &
ros2 run tf2_ros static_transform_publisher --x -0.037 --y 0.0 --z 0.0 --yaw 0 --pitch 0 --roll 0 --frame-id base_link --child-frame-id IMU_link &
echo "Starting RealSense Camera..."
ros2 launch realsense2_camera rs_launch.py \
    depth_module.depth_profile:=480x270x15 \
    rgb_camera.color_profile:=480x270x15 \
    align_depth.enable:=true \
    enable_sync:=false \
    pointcloud.enable:=false \
    enable_accel:=true \
    enable_gyro:=true \
    unite_imu_method:=1 &
REALSENSE_PID=$!
echo "Starting URG Node..."
ros2 run urg_node urg_node_driver --ros-args -p serial_port:=/dev/ttyACM0 &
URG_PID=$!
echo "Waiting for sensors to stabilize..."
sleep 5
echo "Starting RTAB-Map (Output Suppressed)..."
if [[ "$MODE" == "mapping" ]]; then
    ros2 launch rtabmap_launch rtabmap.launch.py \
        rtabmap_args:="--delete_db_on_start" \
        rgb_topic:=/camera/camera/color/image_raw \
        depth_topic:=/camera/camera/aligned_depth_to_color/image_raw \
        camera_info_topic:=/camera/camera/color/camera_info \
        frame_id:=base_link \
        subscribe_scan:=true \
        scan_topic:=/scan \
        approx_sync:=true \
        qos:=1 \
        rtabmap_viz:=true \
        rviz:=false > /dev/null 2>&1 &
else
    ros2 launch rtabmap_launch rtabmap.launch.py \
        rgb_topic:=/camera/camera/color/image_raw \
        depth_topic:=/camera/camera/aligned_depth_to_color/image_raw \
        camera_info_topic:=/camera/camera/color/camera_info \
        frame_id:=base_link \
        subscribe_scan:=true \
        scan_topic:=/scan \
        approx_sync:=true \
        qos:=1 \
        rtabmap_viz:=false \
        rviz:=false \
        Mem/IncrementalMemory:=false \
        localization:=true > /dev/null 2>&1 &
fi
RTAB_PID=$!
echo "Waiting 5 seconds before starting Kalman Filter..."
sleep 5
ros2 run state_estimator Kalman_Filter &
KALMAN_PID=$!
echo "-------------------------------------------------------"
echo "All nodes started. Monitoring process health..."
echo "Press [CTRL+C] to stop and release hardware."
echo "-------------------------------------------------------"
set +e
wait
