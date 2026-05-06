#ifndef MPC_CONTROLLER_H
#define MPC_CONTROLLER_H

#include <iostream>
#include <rclcpp/rclcpp.hpp>

#include <std_msgs/msg/float32_multi_array.hpp>
#include <std_msgs/msg/int32.hpp>

#include <cmath>
#include <base_com/msg/base_wheel_vel.hpp>

#include <casadi/casadi.hpp>
#include <Eigen/Core>

#include <vector>
#include <memory>
#include <string>
#include <sstream>
#include <algorithm>
#include <fstream>

#include <tf2/LinearMath/Quaternion.h>

#include <geometry_msgs/msg/twist.hpp>
#include <nav_msgs/msg/odometry.hpp>
#include <visualization_msgs/msg/marker.hpp>
#include <visualization_msgs/msg/marker_array.hpp>

#define GREEN_TEXT "\033[1;92m"
#define RESET_COLOR "\033[0m"

using namespace casadi;

// ===================== DATA STRUCTS =====================

struct Point {
    double x;
    double y;
    double theta;
};

struct TrajectoryPoint {
    double x;
    double y;
    double theta;
    double time;
};

// ===================== MPC CLASS =====================

class MPC
{
public:
    MPC(int N, float dt, float u_max_x, float u_max_y, float w_max);
    ~MPC();

    Function setSystemModel();
    void setWeights(std::vector<double> weights);

    bool optimize(Eigen::VectorXd current_states,
                  Eigen::MatrixXd desired_states);

    std::vector<double> getPredictU();
    std::vector<double> getPredictX();
    int getHorizon();

private:
    int N_;
    double dt_;

    double u_max_x_, u_max_y_, w_max_;
    double u_min_x_, u_min_y_, w_min_;

    DM Q_, R_, P_;

    MX X;
    MX U;

    Function kinematic_equation_;
    Function system_dynamics_;

    std::unique_ptr<casadi::OptiSol> solution_;
};

// ===================== PID CLASS =====================

class PID
{
private:
    float kp_, ki_, kd_;
    float prev_error_, integral_, prev_output_, derivative_;
    float dt_;
    float max_output_;

public:
    PID(float kp, float ki, float kd, float dt, float max_output);
    float update(float error);
};

// ===================== CONTROLLER NODE =====================

class Controller : public rclcpp::Node
{
private:
    // ROS2 publishers/subscribers (FIXED)
    rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr PosFeedbackSub;
    rclcpp::Publisher<base_com::msg::BaseWheelVel>::SharedPtr VelCmdPub;
    rclcpp::Publisher<visualization_msgs::msg::MarkerArray>::SharedPtr prediction_viz_pub;

    Eigen::VectorXd current_state;

    std::unique_ptr<MPC> trajectory_planner;

    std::string waypoints_path = "/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/Path_Files/Ahmet_path.csv";
    std::string trajectory_path = "/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/Path_Files/robot_trajectory.csv";

    std::vector<Point> waypoints;
    std::vector<TrajectoryPoint> desired_trajectory, local_trajectory;

    std::vector<Eigen::Vector3d> interpolated_velocities;

    std::vector<std::vector<float>> state_history;
    std::vector<std::vector<float>> cmd_history;

    std::vector<std::vector<double>> pred_x_history;
    std::vector<std::vector<double>> pred_u_history;
    std::string log_filename ="/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/Controller_Logs/controller_log.csv";

public:
    volatile float vx_meas, vy_meas, wz_meas, px_meas, py_meas, theta_meas;

    const float MPC_dt = 1.f / 10.f;
    const int MPC_PredictionHorizon = 50;
    const int MPC_ControlHorizon = 1;

    const float PID_dt = 1.f / 50.f;
    const float Controller_dt = PID_dt;

    const float max_wheel_speed = 50.0;
    const float cruise_speed = 0.2;

    const float u_max_x = 5;
    const float u_max_y = 5;
    const float w_max = 2;

    // FIXED constructor
    Controller();

    void stateEstimatorCallback(const nav_msgs::msg::Odometry::SharedPtr msg);

    void update_wheel_speeds(float vx, float vy, float wz);

    void startControlLoop();

    bool readWaypoints(const std::string &filePath,
                        std::vector<Point> &waypoints);

    void printWaypoints(const std::vector<Point>& waypoints);

    void writeTrajectoryToCSV(const std::vector<TrajectoryPoint> &trajectory,
                              const std::string &trajectory_path);

    std::vector<TrajectoryPoint> interpolateTrajectory(
        const std::vector<TrajectoryPoint> &trajectory,
        double timeStep);

    std::vector<TrajectoryPoint> generateTrajectory(
        const std::vector<Point> &waypoints,
        double linearSpeed);

    size_t selectNearestPoint(Eigen::MatrixXd& desired_states);

    void visualizePredictedTrajectory(const std::vector<double>& predicted_x);

    std::vector<Eigen::Vector3d> interpolateVelocities(
        const std::vector<double>& predicted_u);

    void logStates(const std::vector<float> &cmd_vel,
               const std::vector<float> &meas_states,
               const std::vector<double> &predicted_x,
               const std::vector<double> &predicted_u);

    void saveLogFile();

    void systemIdentificationLoop();
};

#endif // MPC_CONTROLLER_H