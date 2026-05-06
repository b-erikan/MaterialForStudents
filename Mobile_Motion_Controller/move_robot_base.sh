#!/bin/bash
WORKSPACE_DIR="/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller"
MODE="manual"
while [[ "$#" -gt 0 ]]; do
    case $1 in
        --mode)
            MODE="$2"
            shift 2
            ;;
        *)
            echo "Usage: $0 --mode [manual|auto]"
            exit 1
            ;;
    esac
done
if [[ "$MODE" != "manual" && "$MODE" != "auto" ]]; then
    echo "Error: Invalid mode '$MODE'"
    exit 1
fi
SESSION="robot_session"
echo "Starting tmux session (top/bottom split)..."
tmux new-session -d -s $SESSION
tmux send-keys -t $SESSION "cd $WORKSPACE_DIR" C-m
tmux send-keys -t $SESSION "source install/setup.bash" C-m
if ros2 node list | grep -q "/base_motor_controller"; then
    tmux send-keys -t $SESSION "echo 'base_com is already running. Skipping launch.'" C-m
else
    tmux send-keys -t $SESSION "echo 'Starting CAN Communication...'" C-m
    tmux send-keys -t $SESSION "ros2 run base_com start_com" C-m
fi
tmux split-window -v -t $SESSION
tmux send-keys -t $SESSION "cd $WORKSPACE_DIR" C-m
tmux send-keys -t $SESSION "source install/setup.bash" C-m
if [[ "$MODE" == "manual" ]]; then
    tmux send-keys -t $SESSION "echo 'Manual Mode (W A S D Q E)'" C-m
    tmux send-keys -t $SESSION "ros2 run base_com base_keyboard_control.py" C-m
else
    tmux send-keys -t $SESSION "echo 'Auto Mode'" C-m
    if ros2 node list | grep -q "kalman_filter_node"; then
        tmux send-keys -t $SESSION "echo 'Kalman filter running. Starting MPC...'" C-m
        tmux send-keys -t $SESSION "ros2 run MPC_Base_Control mpc_base_control" C-m
    else
        tmux send-keys -t $SESSION "echo 'ERROR: kalman_filter_node is NOT running. Start it before MPC.'" C-m
    fi
fi
tmux attach-session -t $SESSION