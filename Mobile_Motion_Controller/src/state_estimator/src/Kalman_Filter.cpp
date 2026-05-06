#include <memory>
#include <string>
#include <vector>
#include <map>
#include <cmath>
#include <Eigen/Dense>
#include <rclcpp/rclcpp.hpp>
#include "nav_msgs/msg/odometry.hpp"
#include "imu_msgs/msg/imu_data_single.hpp"
#include "geometry_msgs/msg/pose_with_covariance_stamped.hpp"
#include "tf2/utils.h"
#include "tf2_geometry_msgs/tf2_geometry_msgs.hpp"
#include "tf2_ros/transform_broadcaster.h"
#include "tf2_ros/buffer.h"
#include "tf2_ros/transform_listener.h"
#include "geometry_msgs/msg/transform_stamped.hpp"
using std::placeholders::_1;
class KalmanFilterNode : public rclcpp::Node {
public:
    KalmanFilterNode() : Node("kalman_filter_node"), is_filtering_(false) {
        tf_broadcaster_ = std::make_shared<tf2_ros::TransformBroadcaster>(this);
        tf_buffer_       = std::make_shared<tf2_ros::Buffer>(this->get_clock());
        tf_listener_     = std::make_shared<tf2_ros::TransformListener>(*tf_buffer_);
        x_ = Eigen::VectorXd::Zero(6);
        P_ = Eigen::MatrixXd::Identity(6, 6) * 0.5;
        Q_ = Eigen::MatrixXd::Zero(6, 6);
        Q_.diagonal() << 0.0005, 0.0005, 0.0005, 0.02, 0.02, 0.02;
        sensor_checks_ = {{"IMU", 0}, {"Wheel Odom", 0}, {"RTAB Odom", 0}};
        imu_sub_ = this->create_subscription<imu_msgs::msg::IMUDataSingle>(
            "/IMU_Data", 10,
            [this](const imu_msgs::msg::IMUDataSingle::SharedPtr msg) {
                sensor_checks_["IMU"]++;
                if (is_filtering_) imu_callback(msg);
            });
        wheel_sub_ = this->create_subscription<nav_msgs::msg::Odometry>(
            "/wheel_odometry", 10,
            [this](const nav_msgs::msg::Odometry::SharedPtr msg) {
                sensor_checks_["Wheel Odom"]++;
                if (is_filtering_) wheel_callback(msg);
            });
        rtab_odom_sub_ = this->create_subscription<nav_msgs::msg::Odometry>(
            "/rtabmap/odom", 10,
            [this](const nav_msgs::msg::Odometry::SharedPtr msg) {
                sensor_checks_["RTAB Odom"]++;
                if (is_filtering_) rtab_odom_callback(msg);
            });
        loc_sub_ = this->create_subscription<geometry_msgs::msg::PoseWithCovarianceStamped>(
            "/rtabmap/localization_pose", 1,
            std::bind(&KalmanFilterNode::localization_callback, this, _1));
        filtered_odom_pub_ = this->create_publisher<nav_msgs::msg::Odometry>("/odometry/filtered", 10);
        startup_timer_ = this->create_wall_timer(
            std::chrono::seconds(1),
            std::bind(&KalmanFilterNode::check_sensors_health, this));
        RCLCPP_INFO(this->get_logger(), "Filter initialised. Monitoring sensor topics...");
    }
private:
    void check_sensors_health() {
        if (is_filtering_) {
            startup_timer_->cancel();
            return;
        }
        bool all_present = true;
        std::stringstream ss;
        ss << "\nSensor Health Check:\n";
        for (auto const& [name, count] : sensor_checks_) {
            if (count == 0) {
                RCLCPP_WARN(this->get_logger(),
                    "WAITING FOR SENSOR: %s is not publishing!", name.c_str());
                all_present = false;
            } else {
                ss << " - " << name << ": ~" << count << " Hz\n";
            }
        }
        if (all_present && is_initialized_) {
            RCLCPP_INFO(this->get_logger(),
                "%sAll sensors detected. Starting Kalman Filter.", ss.str().c_str());
            is_filtering_ = true;
            last_update_time_ = this->now();
        } else if (all_present && !is_initialized_) {
            RCLCPP_INFO_THROTTLE(this->get_logger(), *this->get_clock(), 2000,
                "Sensors active. Waiting for /rtabmap/localization_pose to set initial state...");
        }
        for (auto& [name, count] : sensor_checks_) count = 0;
    }
    void localization_callback(
        const geometry_msgs::msg::PoseWithCovarianceStamped::SharedPtr msg)
    {
        if (is_initialized_) return;
        try {
            if (tf_buffer_->canTransform("base_link", "IMU_link", tf2::TimePointZero, tf2::durationFromSec(1.0))) {
                auto tf = tf_buffer_->lookupTransform(
                    "base_link", "IMU_link", tf2::TimePointZero);
                imu_offset_x_ = tf.transform.translation.x;
                imu_offset_y_ = tf.transform.translation.y;
                RCLCPP_INFO(this->get_logger(),
                    "IMU lever arm from TF: x=%.4f m  y=%.4f m",
                    imu_offset_x_, imu_offset_y_);
            } else {
                RCLCPP_WARN(this->get_logger(), "Timed out waiting for IMU_link transform!");
                imu_offset_x_ = 0.0;
                imu_offset_y_ = 0.0;
            }
        } catch (const tf2::TransformException& ex) {
            RCLCPP_WARN(this->get_logger(),
                "Could not get IMU_link transform: %s", ex.what());
            imu_offset_x_ = 0.0;
            imu_offset_y_ = 0.0;
        }
        x_(0) = msg->pose.pose.position.x;
        x_(1) = msg->pose.pose.position.y;
        x_(2) = tf2::getYaw(msg->pose.pose.orientation);
        is_initialized_ = true;
        RCLCPP_INFO(this->get_logger(),
            "Initial state set: x=%.3f  y=%.3f  yaw=%.3f", x_(0), x_(1), x_(2));
    }
    void imu_callback(const imu_msgs::msg::IMUDataSingle::SharedPtr msg) {
        double dt = (this->now() - last_update_time_).seconds();
        last_update_time_ = this->now();
        if (dt <= 0.0 || dt > 0.5) return;
        double omega = msg->imu_data.angular_velocity.z;
        double alpha = (omega - x_(5)) / dt;
        double rx = imu_offset_x_;
        double ry = imu_offset_y_;
        double ax_raw = msg->imu_data.linear_acceleration.x;
        double ay_raw = msg->imu_data.linear_acceleration.y;
        double ax = ax_raw - (-omega * omega * rx - alpha * ry);
        double ay = ay_raw - (-omega * omega * ry + alpha * rx);
        double theta = x_(2);
        x_(0) += (x_(3) * std::cos(theta) - x_(4) * std::sin(theta)) * dt;
        x_(1) += (x_(3) * std::sin(theta) + x_(4) * std::cos(theta)) * dt;
        x_(2) += x_(5) * dt;
        x_(3) += ax * dt;
        x_(4) += ay * dt;
        x_(5)  = omega;
        x_(2) = std::atan2(std::sin(x_(2)), std::cos(x_(2)));
        Eigen::MatrixXd F = Eigen::MatrixXd::Identity(6, 6);
        F(0, 2) = (-x_(3) * std::sin(theta) - x_(4) * std::cos(theta)) * dt;
        F(0, 3) =  std::cos(theta) * dt;
        F(0, 4) = -std::sin(theta) * dt;
        F(1, 2) = ( x_(3) * std::cos(theta) - x_(4) * std::sin(theta)) * dt;
        F(1, 3) =  std::sin(theta) * dt;
        F(1, 4) =  std::cos(theta) * dt;
        F(2, 5) =  dt;
        P_ = F * P_ * F.transpose() + Q_;
        publish_filtered_odom();
    }
    void wheel_callback(const nav_msgs::msg::Odometry::SharedPtr msg) {
        Eigen::VectorXd z(6);
        z << msg->pose.pose.position.x,
             msg->pose.pose.position.y,
             tf2::getYaw(msg->pose.pose.orientation),
             msg->twist.twist.linear.x,
             msg->twist.twist.linear.y,
             msg->twist.twist.angular.z;
        apply_update(z,
                     Eigen::MatrixXd::Identity(6, 6),
                     Eigen::MatrixXd::Identity(6, 6) * 0.02);
    }
    void rtab_odom_callback(const nav_msgs::msg::Odometry::SharedPtr msg) {
        Eigen::VectorXd z(3);
        z << msg->pose.pose.position.x,
             msg->pose.pose.position.y,
             tf2::getYaw(msg->pose.pose.orientation);
        Eigen::MatrixXd H = Eigen::MatrixXd::Zero(3, 6);
        H(0, 0) = 1.0;
        H(1, 1) = 1.0;
        H(2, 2) = 1.0;
        apply_update(z, H, Eigen::MatrixXd::Identity(3, 3) * 0.3);
    }
    void apply_update(const Eigen::VectorXd& z,
                      const Eigen::MatrixXd& H,
                      const Eigen::MatrixXd& R)
    {
        Eigen::VectorXd y = z - (H * x_);
        if (z.size() >= 3 && H(2, 2) > 0.0) {
            y(2) = std::atan2(std::sin(y(2)), std::cos(y(2)));
        }
        Eigen::MatrixXd S = H * P_ * H.transpose() + R;
        Eigen::MatrixXd K = P_ * H.transpose() * S.inverse();
        x_ = x_ + K * y;
        Eigen::MatrixXd I_KH = Eigen::MatrixXd::Identity(6, 6) - K * H;
        P_ = I_KH * P_ * I_KH.transpose() + K * R * K.transpose();
    }
    void publish_filtered_odom() {
        nav_msgs::msg::Odometry odom;
        odom.header.stamp    = this->now();
        odom.header.frame_id = "odom";
        odom.child_frame_id  = "robot_base";
        odom.pose.pose.position.x = x_(0);
        odom.pose.pose.position.y = x_(1);
        tf2::Quaternion q;
        q.setRPY(0, 0, x_(2));
        odom.pose.pose.orientation = tf2::toMsg(q);
        odom.twist.twist.linear.x  = x_(3);
        odom.twist.twist.linear.y  = x_(4);
        odom.twist.twist.angular.z = x_(5);
        filtered_odom_pub_->publish(odom);
        publish_tf();
    }
    void publish_tf() {
        geometry_msgs::msg::TransformStamped t;
        t.header.stamp    = this->now();
        t.header.frame_id = "odom";
        t.child_frame_id  = "robot_base";
        t.transform.translation.x = x_(0);
        t.transform.translation.y = x_(1);
        t.transform.translation.z = 0.0;
        tf2::Quaternion q;
        q.setRPY(0, 0, x_(2));
        t.transform.rotation = tf2::toMsg(q);
        tf_broadcaster_->sendTransform(t);
    }
    bool is_initialized_ = false;
    bool is_filtering_   = false;
    double imu_offset_x_ = 0.0;
    double imu_offset_y_ = 0.0;
    Eigen::VectorXd x_;
    Eigen::MatrixXd P_;
    Eigen::MatrixXd Q_;
    rclcpp::Time last_update_time_;
    std::map<std::string, int> sensor_checks_;
    rclcpp::TimerBase::SharedPtr startup_timer_;
    std::shared_ptr<tf2_ros::TransformBroadcaster> tf_broadcaster_;
    std::shared_ptr<tf2_ros::Buffer>               tf_buffer_;
    std::shared_ptr<tf2_ros::TransformListener>    tf_listener_;
    rclcpp::Subscription<imu_msgs::msg::IMUDataSingle>::SharedPtr              imu_sub_;
    rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr                   wheel_sub_;
    rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr                   rtab_odom_sub_;
    rclcpp::Subscription<geometry_msgs::msg::PoseWithCovarianceStamped>::SharedPtr loc_sub_;
    rclcpp::Publisher<nav_msgs::msg::Odometry>::SharedPtr filtered_odom_pub_;
};
int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<KalmanFilterNode>());
    rclcpp::shutdown();
    return 0;
}