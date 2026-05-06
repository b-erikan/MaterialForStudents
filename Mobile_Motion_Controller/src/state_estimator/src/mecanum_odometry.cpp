#include <chrono>
#include <memory>
#include <cmath>
#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/joint_state.hpp"
#include "nav_msgs/msg/odometry.hpp"
#include "tf2/LinearMath/Quaternion.h"
#include "tf2_geometry_msgs/tf2_geometry_msgs.hpp"
#include "tf2_ros/transform_broadcaster.h"
class MecanumOdometry : public rclcpp::Node {
public:
    MecanumOdometry() : Node("mecanum_odometry_node"), x_(0.0), y_(0.0), theta_(0.0) {
        R_ = 0.125;
        L_ = 0.615/2;
        W_ = 0.645/2;
        K_ = 1.0 / (L_ + W_);
        odom_pub_ = this->create_publisher<nav_msgs::msg::Odometry>("/wheel_odometry", 10);
        joint_sub_ = this->create_subscription<sensor_msgs::msg::JointState>(
            "/bigtoy/wheel_joint_states", 10,
            std::bind(&MecanumOdometry::jointCallback, this, std::placeholders::_1));
        tf_broadcaster_ = std::make_unique<tf2_ros::TransformBroadcaster>(*this);
        last_time_ = this->now();
        RCLCPP_INFO(this->get_logger(), "Mecanum Odometry Node Started");
    }
    std::unique_ptr<tf2_ros::TransformBroadcaster> tf_broadcaster_;
private:
    void jointCallback(const sensor_msgs::msg::JointState::SharedPtr msg) {
        if (msg->velocity.size() < 4) return;
        rclcpp::Time current_time = msg->header.stamp;
        double dt = (current_time - last_time_).seconds();
        if (dt <= 0) return;
        double w1 = msg->velocity[0]; 
        double w2 = msg->velocity[1];
        double w3 = msg->velocity[2];
        double w4 = msg->velocity[3];
        double vx_b = (R_ / 4.0) * (w1 + w2 + w3 + w4);
        double vy_b = (R_ / 4.0) * (-w1 + w2 + w3 - w4);
        double wz   = (R_ / 4.0) * (-w1 + w2 - w3 + w4) * K_;
        double delta_x = (vx_b * cos(theta_) - vy_b * sin(theta_)) * dt;
        double delta_y = (vx_b * sin(theta_) + vy_b * cos(theta_)) * dt;
        double delta_theta = wz * dt;
        x_ += delta_x;
        y_ += delta_y;
        theta_ += delta_theta;
        publishOdometry(current_time, vx_b, vy_b, wz);
        last_time_ = current_time;
    }
    void publishOdometry(rclcpp::Time stamp, double vx, double vy, double wz) {
        nav_msgs::msg::Odometry odom;
        odom.header.stamp = stamp;
        odom.header.frame_id = "odom";
        odom.child_frame_id = "base_link";
        odom.pose.pose.position.x = x_;
        odom.pose.pose.position.y = y_;
        tf2::Quaternion q;
        q.setRPY(0, 0, theta_);
        odom.pose.pose.orientation = tf2::toMsg(q);
        odom.twist.twist.linear.x = vx;
        odom.twist.twist.linear.y = vy;
        odom.twist.twist.angular.z = wz;
        odom_pub_->publish(odom);
        geometry_msgs::msg::TransformStamped t;
        t.header.stamp = stamp;
        t.header.frame_id = "odom";
        t.child_frame_id = "base_link";
        t.transform.translation.x = x_;
        t.transform.translation.y = y_;
        t.transform.translation.z = 0.0;
        t.transform.rotation = odom.pose.pose.orientation;
        tf_broadcaster_->sendTransform(t);
    }
    double R_, L_, W_, K_;
    double x_, y_, theta_;
    rclcpp::Time last_time_;
    rclcpp::Publisher<nav_msgs::msg::Odometry>::SharedPtr odom_pub_;
    rclcpp::Subscription<sensor_msgs::msg::JointState>::SharedPtr joint_sub_;
};
int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<MecanumOdometry>());
    rclcpp::shutdown();
    return 0;
}