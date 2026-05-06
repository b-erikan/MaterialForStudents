#include "motion_controller/motion_control.h"
MPC::MPC(int N, float dt, float u_max_x, float u_max_y, float w_max)
    : N_(N), dt_(dt), u_max_x_(u_max_x), u_max_y_(u_max_y), w_max_(w_max)
{
    std::vector<double> weights = {100, 100, 100, 0, 0, 0,
                                     1,   1,   1,
                                   100, 100, 100, 0, 0, 0};
    u_min_x_ = -u_max_x_;
    u_min_y_ = -u_max_y_;
    w_min_   = -w_max_;
    Q_ = DM::zeros(6, 6);
    R_ = DM::zeros(3, 3);
    P_ = DM::zeros(6, 6);
    setWeights(weights);
    system_dynamics_ = setSystemModel();
}
MPC::~MPC() {}
void MPC::setWeights(std::vector<double> weights)
{
    Q_(0,0) = weights[0];  Q_(1,1) = weights[1];  Q_(2,2) = weights[2];
    Q_(3,3) = weights[3];  Q_(4,4) = weights[4];  Q_(5,5) = weights[5];
    R_(0,0) = weights[6];  R_(1,1) = weights[7];  R_(2,2) = weights[8];
    P_(0,0) = weights[9];  P_(1,1) = weights[10]; P_(2,2) = weights[11];
    P_(3,3) = weights[12]; P_(4,4) = weights[13]; P_(5,5) = weights[14];
}
Function MPC::setSystemModel()
{
    MX p_x   = MX::sym("p_x");
    MX p_y   = MX::sym("p_y");
    MX theta = MX::sym("theta");
    MX v_x   = MX::sym("v_x");
    MX v_y   = MX::sym("v_y");
    MX w     = MX::sym("w");
    MX state_vars = MX::vertcat({p_x, p_y, theta, v_x, v_y, w});
    MX v_x_cmd = MX::sym("v_x_cmd");
    MX v_y_cmd = MX::sym("v_y_cmd");
    MX w_cmd   = MX::sym("w_cmd");
    MX control_vars = MX::vertcat({v_x_cmd, v_y_cmd, w_cmd});
    MX R_z = MX::vertcat({
        MX::horzcat({MX::cos(theta), -MX::sin(theta), MX::zeros(1,1)}),
        MX::horzcat({MX::sin(theta),  MX::cos(theta), MX::zeros(1,1)}),
        MX::horzcat({MX::zeros(1,1),  MX::zeros(1,1), MX::ones(1,1)})
    });
    MX vel_body  = MX::vertcat({v_x, v_y, w});
    MX delta_pos = dt_ * mtimes(R_z, vel_body);
    MX pos_next  = MX::vertcat({p_x, p_y, theta}) + delta_pos;
    MX vel_next = control_vars;
    MX rhs = MX::vertcat({pos_next, vel_next});
    return Function("system_dynamics", {state_vars, control_vars}, {rhs});
}
bool MPC::optimize(Eigen::VectorXd current_states, Eigen::MatrixXd desired_states)
{
    const int n_states   = 6;
    const int n_controls = 3;
    Opti  opti = Opti();
    Slice all;
    X = opti.variable(n_states,   N_ + 1);
    U = opti.variable(n_controls, N_);
    MX X_ref = opti.parameter(n_states, N_ + 1);
    MX X_cur = opti.parameter(n_states);
    if (current_states.size() != 6)
    {
        RCLCPP_ERROR(rclcpp::get_logger("Motion_Controller"),
                     "Current states vector must be exactly 6 elements long!");
        return false;
    }
    std::vector<double> x_tmp_v(current_states.data(),
                                current_states.data() + current_states.size());
    opti.set_value(X_cur, DM(x_tmp_v));
    if (desired_states.rows() != 6 || desired_states.cols() != N_ + 1)
    {
        RCLCPP_ERROR(rclcpp::get_logger("MPC"),
                     "Desired states matrix must be 6x(N+1)!");
        return false;
    }
    DM X_ref_dm = DM::zeros(n_states, N_ + 1);
    for (int r = 0; r < n_states; ++r)
        for (int c = 0; c <= N_; ++c)
            X_ref_dm(r, c) = desired_states(r, c);
    opti.set_value(X_ref, X_ref_dm);
    MX cost = 0;
    for (int i = 0; i < N_; ++i)
    {
        MX X_err = X(all, i) - X_ref(all, i);
        MX U_k   = U(all, i);
        cost += MX::mtimes({X_err.T(), Q_, X_err});
        cost += MX::mtimes({U_k.T(),   R_, U_k});
    }
    MX X_err_N = X(all, N_) - X_ref(all, N_);
    cost += MX::mtimes({X_err_N.T(), P_, X_err_N});
    opti.minimize(cost);
    opti.subject_to(X(all, 0) == X_cur);
    for (int i = 0; i < N_; ++i)
    {
        std::vector<MX> input = {X(all, i), U(all, i)};
        MX X_next = system_dynamics_(input)[0];
        opti.subject_to(X_next == X(all, i + 1));
    }
    MX v_x_ref = U(0, all);
    MX v_y_ref = U(1, all);
    MX w_ref   = U(2, all);
    opti.subject_to(-u_max_x_ <= v_x_ref <= u_max_x_);
    opti.subject_to(-u_max_y_ <= v_y_ref <= u_max_y_);
    opti.subject_to(-w_max_   <= w_ref   <= w_max_);
    casadi::Dict solver_opts;
    solver_opts["expand"]                        = true;
    solver_opts["ipopt.max_iter"]                = 10000;
    solver_opts["ipopt.print_level"]             = 0;
    solver_opts["print_time"]                    = 0;
    solver_opts["ipopt.acceptable_tol"]          = 1e-6;
    solver_opts["ipopt.acceptable_obj_change_tol"] = 1e-6;
    opti.solver("ipopt", solver_opts);
    try
    {
        solution_ = std::make_unique<casadi::OptiSol>(opti.solve());
    }
    catch (const std::exception &e)
    {
        RCLCPP_ERROR(rclcpp::get_logger("MPC"), "IPOPT solve failed: %s", e.what());
        return false;
    }
    return true;
}
std::vector<double> MPC::getPredictU()
{
    std::vector<double> u_res;
    auto vel_cmd = solution_->value(U);
    for (int i = 0; i < N_; ++i)
    {
        u_res.push_back(static_cast<double>(vel_cmd(0, i)));
        u_res.push_back(static_cast<double>(vel_cmd(1, i)));
        u_res.push_back(static_cast<double>(vel_cmd(2, i)));
    }
    return u_res;
}
std::vector<double> MPC::getPredictX()
{
    std::vector<double> res;
    auto predict_x = solution_->value(X);
    for (int i = 0; i <= N_; ++i)
    {
        res.push_back(static_cast<double>(predict_x(0, i)));
        res.push_back(static_cast<double>(predict_x(1, i)));
        res.push_back(static_cast<double>(predict_x(2, i)));
        res.push_back(static_cast<double>(predict_x(3, i)));
        res.push_back(static_cast<double>(predict_x(4, i)));
        res.push_back(static_cast<double>(predict_x(5, i)));
    }
    return res;
}
int MPC::getHorizon()
{
    return N_;
}
PID::PID(float kp, float ki, float kd, float dt, float max_output)
    : kp_(kp), ki_(ki), kd_(kd),
      prev_error_(0.0), integral_(0.0), prev_output_(0.0),
      dt_(dt), max_output_(max_output) {}
float PID::update(float error)
{
    float raw_derivative = (error - prev_error_) / dt_;
    const float alpha = 0.7f;
    derivative_ = alpha * derivative_ + (1.0f - alpha) * raw_derivative;
    float P = kp_ * error;
    float integral_candidate = integral_ + error * dt_;
    float I = ki_ * integral_candidate;
    float D = kd_ * derivative_;
    float output = P + I + D;
    float clamped_output = std::clamp(output, -max_output_, max_output_);
    if (output == clamped_output)
    {
        integral_ = integral_candidate;
    }
    prev_error_  = error;
    prev_output_ = clamped_output;
    return clamped_output;
}
Controller::Controller()
    : Node("motion_controller"),
      vx_meas(0.0), vy_meas(0.0), wz_meas(0.0),
      px_meas(0.0), py_meas(0.0), theta_meas(0.0)
{
    VelCmdPub = this->create_publisher<base_com::msg::BaseWheelVel>(
        "robot_wheel_command", 10);
    PosFeedbackSub = this->create_subscription<nav_msgs::msg::Odometry>(
        "/odometry/filtered", 10,
        std::bind(&Controller::stateEstimatorCallback, this, std::placeholders::_1));
    prediction_viz_pub = this->create_publisher<visualization_msgs::msg::MarkerArray>(
        "predicted_trajectory", 10);
    trajectory_planner = std::make_unique<MPC>(
        MPC_PredictionHorizon, MPC_dt, u_max_x, u_max_y, w_max);
    if (readWaypoints(waypoints_path, waypoints))
    {
        printWaypoints(waypoints);
    }
    std::vector<TrajectoryPoint> desired_trajectory_tmp =
        generateTrajectory(waypoints, cruise_speed);
    desired_trajectory = interpolateTrajectory(desired_trajectory_tmp, MPC_dt);
    writeTrajectoryToCSV(desired_trajectory, trajectory_path);
}
void Controller::logStates(const std::vector<float> &cmd_vel,
                           const std::vector<float> &meas_states,
                           const std::vector<double> &predicted_x,
                           const std::vector<double> &predicted_u)
{
    if (cmd_vel.size() != 3 || meas_states.size() != 6)
    {
        RCLCPP_WARN(this->get_logger(),
                    "logStates: unexpected sizes cmd=%zu meas=%zu",
                    cmd_vel.size(), meas_states.size());
        return;
    }
    cmd_history.push_back(cmd_vel);
    state_history.push_back(meas_states);
    pred_x_history.push_back(predicted_x);
    pred_u_history.push_back(predicted_u);
}
void Controller::saveLogFile()
{
    if (state_history.empty())
    {
        RCLCPP_WARN(this->get_logger(), "No data to save to log file");
        return;
    }
    std::ofstream file(log_filename);
    if (!file.is_open())
    {
        RCLCPP_ERROR(rclcpp::get_logger("MPC"),
                     "Could not open log file: %s", log_filename.c_str());
        return;
    }
    file << "idx,"
         << "px,py,theta,vx,vy,wz,"
         << "cmd_vx,cmd_vy,cmd_wz";
    int N = trajectory_planner->getHorizon();
    for (int i = 0; i <= N; ++i)
        file << ",pred_px_" << i << ",pred_py_" << i << ",pred_theta_" << i
             << ",pred_vx_" << i << ",pred_vy_" << i << ",pred_wz_" << i;
    for (int i = 0; i < N; ++i)
        file << ",pred_u_vx_" << i << ",pred_u_vy_" << i << ",pred_u_w_" << i;
    file << "\n";
    for (size_t idx = 0; idx < state_history.size(); ++idx)
    {
        file << idx;
        for (auto v : state_history[idx])  file << "," << v;
        for (auto v : cmd_history[idx])    file << "," << v;
        if (idx < pred_x_history.size())
            for (auto v : pred_x_history[idx])  file << "," << v;
        else
            for (int i = 0; i < (N + 1) * 6; ++i)  file << ",";
        if (idx < pred_u_history.size())
            for (auto v : pred_u_history[idx])  file << "," << v;
        else
            for (int i = 0; i < N * 3; ++i)  file << ",";
        file << "\n";
    }
    file.close();
    RCLCPP_INFO(this->get_logger(), "Log saved to %s (%zu entries)",
                log_filename.c_str(), state_history.size());
}
void Controller::stateEstimatorCallback(
    const nav_msgs::msg::Odometry::SharedPtr msg)
{
    px_meas    = msg->pose.pose.position.x;
    py_meas    = msg->pose.pose.position.y;
    auto q     = msg->pose.pose.orientation;
    theta_meas = std::atan2(2.0 * (q.w * q.z + q.x * q.y),
                            1.0 - 2.0 * (q.y * q.y + q.z * q.z));
    vx_meas    = msg->twist.twist.linear.x;
    vy_meas    = msg->twist.twist.linear.y;
    wz_meas    = msg->twist.twist.angular.z;
}
void Controller::update_wheel_speeds(float vx, float vy, float wz)
{
    base_com::msg::BaseWheelVel wheel_speed_command;
    const float Lx = 0.65, Ly = 0.65, Rw = 0.125;
    float w1 = (vx - vy - (Lx + Ly) * wz) / Rw;
    float w2 = (vx + vy + (Lx + Ly) * wz) / Rw;
    float w3 = (vx + vy - (Lx + Ly) * wz) / Rw;
    float w4 = (vx - vy + (Lx + Ly) * wz) / Rw;
    float max_curr = fmax(fmax(fabs(w1), fabs(w2)), fmax(fabs(w3), fabs(w4)));
    if (max_curr > max_wheel_speed)
    {
        RCLCPP_WARN(this->get_logger(),
                    "Wheel speed limit exceeded – scaling down (max=%.2f)", max_curr);
        float sf = max_wheel_speed / max_curr;
        w1 *= sf;  w2 *= sf;  w3 *= sf;  w4 *= sf;
    }
    wheel_speed_command.w1 = w1;
    wheel_speed_command.w2 = w2;
    wheel_speed_command.w3 = w3;
    wheel_speed_command.w4 = w4;
    VelCmdPub->publish(wheel_speed_command);
}
size_t Controller::selectNearestPoint(Eigen::MatrixXd &desired_states)
{
    size_t currentIndex    = 0;
    double closestDistSq   = std::numeric_limits<double>::max();
    for (size_t i = 0; i < desired_trajectory.size(); ++i)
    {
        double dx = desired_trajectory[i].x - px_meas;
        double dy = desired_trajectory[i].y - py_meas;
        if (double d = dx*dx + dy*dy; d < closestDistSq)
        {
            closestDistSq = d;
            currentIndex  = i;
        }
    }
    size_t startIndex = currentIndex;
    if (startIndex + 1 < desired_trajectory.size())
    {
        double path_dx  = desired_trajectory[startIndex+1].x - desired_trajectory[startIndex].x;
        double path_dy  = desired_trajectory[startIndex+1].y - desired_trajectory[startIndex].y;
        double robot_dx = px_meas - desired_trajectory[startIndex].x;
        double robot_dy = py_meas - desired_trajectory[startIndex].y;
        if (path_dx*robot_dx + path_dy*robot_dy > 0.0 &&
            std::sqrt(path_dx*path_dx + path_dy*path_dy) > 0.01)
        {
            startIndex++;
        }
    }
    int N = trajectory_planner->getHorizon();
    for (int i = 0; i <= N; ++i)
    {
        size_t idx     = std::min(startIndex + static_cast<size_t>(i),
                                  desired_trajectory.size() - 1);
        size_t idx_prev = (idx > 0) ? idx - 1 : 0;
        desired_states(0, i) = desired_trajectory[idx].x;
        desired_states(1, i) = desired_trajectory[idx].y;
        desired_states(2, i) = desired_trajectory[idx].theta;
        double vx_ref_w = (desired_trajectory[idx].x - desired_trajectory[idx_prev].x) / MPC_dt;
        double vy_ref_w = (desired_trajectory[idx].y - desired_trajectory[idx_prev].y) / MPC_dt;
        double dth      = desired_trajectory[idx].theta - desired_trajectory[idx_prev].theta;
        if (dth >  M_PI) dth -= 2*M_PI;
        if (dth < -M_PI) dth += 2*M_PI;
        double wz_ref   = dth / MPC_dt;
        double cth = std::cos(desired_trajectory[idx].theta);
        double sth = std::sin(desired_trajectory[idx].theta);
        desired_states(3, i) =  cth * vx_ref_w + sth * vy_ref_w;
        desired_states(4, i) = -sth * vx_ref_w + cth * vy_ref_w;
        desired_states(5, i) =  wz_ref;
    }
    return currentIndex;
}
void Controller::visualizePredictedTrajectory(const std::vector<double> &predicted_x)
{
    if (predicted_x.size() < 3)
        return;
    visualization_msgs::msg::MarkerArray marker_array;
    {
        visualization_msgs::msg::Marker m;
        m.header.frame_id      = "map";
        m.header.stamp         = this->now();
        m.ns                   = "original_path";
        m.id                   = 0;
        m.type                 = visualization_msgs::msg::Marker::LINE_STRIP;
        m.action               = visualization_msgs::msg::Marker::ADD;
        m.pose.orientation.w   = 1.0;
        m.scale.x              = 0.02;
        m.color.r = 1.0f;
        m.color.g = 1.0f;
        m.color.b = 0.0f;
        m.color.a = 0.8f;
        for (const auto &pt : waypoints)
        {
            geometry_msgs::msg::Point p;
            p.x = pt.x;  p.y = pt.y;  p.z = 0.05;
            m.points.push_back(p);
        }
        marker_array.markers.push_back(m);
    }
    for (size_t i = 0; i + 5 < predicted_x.size(); i += 18)
    {
        visualization_msgs::msg::Marker m;
        m.header.frame_id    = "map";
        m.header.stamp       = this->now();
        m.ns                 = "predicted_poses";
        m.id                 = static_cast<int>(i / 6);
        m.type               = visualization_msgs::msg::Marker::ARROW;
        m.action             = visualization_msgs::msg::Marker::ADD;
        m.pose.position.x    = predicted_x[i];
        m.pose.position.y    = predicted_x[i + 1];
        m.pose.position.z    = 0.1;
        tf2::Quaternion q;
        q.setRPY(0, 0, predicted_x[i + 2]);
        m.pose.orientation.x = q.x();
        m.pose.orientation.y = q.y();
        m.pose.orientation.z = q.z();
        m.pose.orientation.w = q.w();
        m.scale.x = 0.2;  m.scale.y = 0.05;  m.scale.z = 0.05;
        m.color.b = 1.0;  m.color.a = 0.7;
        marker_array.markers.push_back(m);
    }
    prediction_viz_pub->publish(marker_array);
}
std::vector<Eigen::Vector3d> Controller::interpolateVelocities(
    const std::vector<double> &predicted_u)
{
    std::vector<Eigen::Vector3d> out;
    int factor = static_cast<int>(std::round(MPC_dt / PID_dt));
    if (predicted_u.size() < 6)
    {
        RCLCPP_ERROR(rclcpp::get_logger("Motion_Controller"),
                     "Not enough inputs for interpolation!");
        return out;
    }
    int mpc_steps = static_cast<int>(predicted_u.size() / 3) - 1;
    mpc_steps = std::min(mpc_steps, MPC_PredictionHorizon);
    for (int step = 0; step < mpc_steps; ++step)
    {
        Eigen::Vector3d cur(predicted_u[step*3+0],
                            predicted_u[step*3+1],
                            predicted_u[step*3+2]);
        Eigen::Vector3d nxt(predicted_u[(step+1)*3+0],
                            predicted_u[(step+1)*3+1],
                            predicted_u[(step+1)*3+2]);
        for (int i = 0; i < factor; ++i)
        {
            double alpha = static_cast<double>(i) / factor;
            out.push_back(cur + alpha * (nxt - cur));
        }
    }
    out.push_back(Eigen::Vector3d(predicted_u[mpc_steps*3+0],
                                  predicted_u[mpc_steps*3+1],
                                  predicted_u[mpc_steps*3+2]));
    return out;
}
void Controller::startControlLoop()
{
    PID PID_Vx(4.0, 1.2, 0.0, PID_dt, u_max_x);
    PID PID_Vy(1.0, 0.0, 0.0, PID_dt, u_max_y);
    PID PID_w (1.5, 0.0, 0.0, PID_dt, w_max);
    Eigen::MatrixXd desired_states(6, trajectory_planner->getHorizon() + 1);
    std::vector<double> predicted_u;
    std::vector<double> predicted_x;
    const int mpc_period = static_cast<int>(
        std::round(MPC_ControlHorizon * MPC_dt / PID_dt));
    rclcpp::Rate rate(1.0 / PID_dt);
    size_t loop_ctr = 0;
    std::cout << "\n" << GREEN_TEXT << "Motion control has started!" << RESET_COLOR << "\n";
    try
    {
        float  cmd_vx = 0.0f, cmd_vy = 0.0f, cmd_wz = 0.0f;
        while (rclcpp::ok())
        {
            if (loop_ctr % mpc_period == 0)
            {
                Eigen::VectorXd current_state(6);
                current_state << px_meas, py_meas, theta_meas,
                                 vx_meas, vy_meas, wz_meas;
                selectNearestPoint(desired_states);
                if (trajectory_planner->optimize(current_state, desired_states))
                {
                    predicted_u = trajectory_planner->getPredictU();
                    predicted_x = trajectory_planner->getPredictX();
                    interpolated_velocities = interpolateVelocities(predicted_u);
                    visualizePredictedTrajectory(predicted_x);
                }
                else
                {
                    RCLCPP_ERROR(rclcpp::get_logger("Motion_Controller"),
                                 "MPC optimization failed!");
                    update_wheel_speeds(0.0, 0.0, 0.0);
                }
            }
            size_t pid_idx = loop_ctr % mpc_period;
            float  cmd_vx = 0.0f, cmd_vy = 0.0f, cmd_wz = 0.0f;
            if (!interpolated_velocities.empty() && pid_idx < interpolated_velocities.size())
            {
                float error_vx = static_cast<float>(interpolated_velocities[pid_idx][0]) - vx_meas;
                float error_vy = static_cast<float>(interpolated_velocities[pid_idx][1]) - vy_meas;
                float error_wz = static_cast<float>(interpolated_velocities[pid_idx][2]) - wz_meas;
                cmd_vx = static_cast<float>(interpolated_velocities[pid_idx][0]) + PID_Vx.update(error_vx);
                cmd_vy = static_cast<float>(interpolated_velocities[pid_idx][1]) + PID_Vx.update(error_vy);
                cmd_wz = static_cast<float>(interpolated_velocities[pid_idx][2]) + PID_Vx.update(error_wz);
            }
            else
            {
                RCLCPP_WARN_THROTTLE(this->get_logger(), *this->get_clock(), 1000,
                                     "No valid interpolated velocity at pid_idx=%zu / %zu",
                                     pid_idx, interpolated_velocities.size());
            }
            update_wheel_speeds(cmd_vx, cmd_vy, cmd_wz);
            logStates(
                {cmd_vx, cmd_vy, cmd_wz},
                {px_meas, py_meas, theta_meas, vx_meas, vy_meas, wz_meas},
                predicted_x,
                predicted_u
            );
            ++loop_ctr;
            if (rclcpp::ok())
            {
                rclcpp::spin_some(this->get_node_base_interface());
            }
            rate.sleep();
        }
    }
    catch (const std::exception &e)
    {
        RCLCPP_ERROR(this->get_logger(), "Exception in control loop: %s", e.what());
    }
    saveLogFile();
}
bool Controller::readWaypoints(const std::string &filePath,
                               std::vector<Point> &waypoints)
{
    waypoints.clear();
    std::ifstream file(filePath);
    if (!file.is_open())
    {
        RCLCPP_ERROR(rclcpp::get_logger("Motion_Controller"),
                     "Could not open waypoint file!");
        return false;
    }
    std::string line;
    bool headerProcessed = false;
    while (std::getline(file, line))
    {
        if (!headerProcessed)
        {
            headerProcessed = true;
            std::stringstream hs(line);
            std::string first;
            if (std::getline(hs, first, ','))
            {
                if (first == "time")
                {
                    RCLCPP_ERROR(rclcpp::get_logger("Motion_Controller"),
                                 "This is a trajectory file, not a path file!");
                    return false;
                }
                else if (first != "X")
                {
                    RCLCPP_ERROR(rclcpp::get_logger("Motion_Controller"),
                                 "Invalid path file – expected header [X, Y, Angle]!");
                    return false;
                }
            }
            continue;
        }
        std::stringstream ss(line);
        std::string cell;
        double v1, v2, v3;
        auto parse = [&](double &val) -> bool {
            if (!std::getline(ss, cell, ','))  return false;
            try { val = std::stod(cell); }
            catch (...) { return false; }
            return true;
        };
        if (!parse(v1) || !parse(v2))
        {
            std::getline(ss, cell);
            continue;
        }
        if (!std::getline(ss, cell))
            continue;
        try { v3 = std::stod(cell); }
        catch (...) { continue; }
        waypoints.push_back({v1, v2, v3});
    }
    file.close();
    std::cout << "Successfully read " << waypoints.size()
              << " waypoints from CSV.\n";
    return true;
}
void Controller::printWaypoints(const std::vector<Point> &waypoints)
{
    std::cout << std::string(58, '-') << "\n"
              << std::setw(6)  << "Index" << " | "
              << std::setw(15) << "p_x (m)"    << " | "
              << std::setw(15) << "p_y (m)"    << " | "
              << std::setw(15) << "theta (rad)" << "\n"
              << std::string(58, '-') << "\n";
    std::cout << std::fixed << std::setprecision(4);
    for (size_t i = 0; i < waypoints.size(); ++i)
        std::cout << std::setw(6) << i << " | "
                  << std::setw(15) << waypoints[i].x << " | "
                  << std::setw(15) << waypoints[i].y << " | "
                  << std::setw(15) << waypoints[i].theta << "\n";
    std::cout << std::string(58, '-') << "\n"
              << "Total: " << waypoints.size() << " entries\n";
}
std::vector<TrajectoryPoint> Controller::generateTrajectory(
    const std::vector<Point> &waypoints, double linearSpeed)
{
    if (waypoints.size() < 2)
    {
        std::cerr << "Error: at least two waypoints required.\n";
        return {};
    }
    std::vector<TrajectoryPoint> traj;
    traj.push_back({waypoints[0].x, waypoints[0].y, waypoints[0].theta, 0.0});
    double cumTime = 0.0, totalDist = 0.0;
    for (size_t i = 1; i < waypoints.size(); ++i)
    {
        double dx   = waypoints[i].x - waypoints[i-1].x;
        double dy   = waypoints[i].y - waypoints[i-1].y;
        double dist = std::sqrt(dx*dx + dy*dy);
        cumTime   += dist / linearSpeed;
        totalDist += dist;
        traj.push_back({waypoints[i].x, waypoints[i].y,
                        waypoints[i].theta, cumTime});
    }
    std::cout << "Trajectory: " << traj.size() << " pts | "
              << totalDist << " m | " << cumTime << " s\n";
    return traj;
}
std::vector<TrajectoryPoint> Controller::interpolateTrajectory(
    const std::vector<TrajectoryPoint> &trajectory, double timeStep)
{
    if (trajectory.empty())
        return {};
    std::vector<TrajectoryPoint> out;
    double t0 = trajectory.front().time;
    double t1 = trajectory.back().time;
    for (double t = t0; t <= t1; t += timeStep)
    {
        auto it = std::lower_bound(
            trajectory.begin(), trajectory.end(), t,
            [](const TrajectoryPoint &pt, double tv) { return pt.time < tv; });
        if (it == trajectory.begin()) { out.push_back(trajectory.front()); continue; }
        if (it == trajectory.end())   { out.push_back(trajectory.back());  continue; }
        const TrajectoryPoint &p2 = *it;
        const TrajectoryPoint &p1 = *(it - 1);
        double alpha = (t - p1.time) / (p2.time - p1.time);
        double dth = p2.theta - p1.theta;
        if (dth >  M_PI) dth -= 2*M_PI;
        if (dth < -M_PI) dth += 2*M_PI;
        out.push_back({p1.x + alpha*(p2.x - p1.x),
                       p1.y + alpha*(p2.y - p1.y),
                       p1.theta + alpha*dth,
                       t});
    }
    return out;
}
void Controller::writeTrajectoryToCSV(const std::vector<TrajectoryPoint> &trajectory,
                                      const std::string &path)
{
    std::ofstream file(path);
    if (!file.is_open())
    {
        RCLCPP_ERROR(rclcpp::get_logger("Motion_Controller"),
                     "Could not open trajectory file!");
        return;
    }
    file << "time,x,y,theta\n";
    for (const auto &pt : trajectory)
        file << pt.time << "," << pt.x << "," << pt.y << "," << pt.theta << "\n";
    file.close();
    std::cout << "Trajectory written to " << path << "\n";
}
int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<Controller>();
    node->startControlLoop();
    rclcpp::shutdown();
    return 0;
}