// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from imu_msgs:msg/Quaternion.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "imu_msgs/msg/quaternion.hpp"


#ifndef IMU_MSGS__MSG__DETAIL__QUATERNION__BUILDER_HPP_
#define IMU_MSGS__MSG__DETAIL__QUATERNION__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "imu_msgs/msg/detail/quaternion__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace imu_msgs
{

namespace msg
{

namespace builder
{

class Init_Quaternion_z
{
public:
  explicit Init_Quaternion_z(::imu_msgs::msg::Quaternion & msg)
  : msg_(msg)
  {}
  ::imu_msgs::msg::Quaternion z(::imu_msgs::msg::Quaternion::_z_type arg)
  {
    msg_.z = std::move(arg);
    return std::move(msg_);
  }

private:
  ::imu_msgs::msg::Quaternion msg_;
};

class Init_Quaternion_y
{
public:
  explicit Init_Quaternion_y(::imu_msgs::msg::Quaternion & msg)
  : msg_(msg)
  {}
  Init_Quaternion_z y(::imu_msgs::msg::Quaternion::_y_type arg)
  {
    msg_.y = std::move(arg);
    return Init_Quaternion_z(msg_);
  }

private:
  ::imu_msgs::msg::Quaternion msg_;
};

class Init_Quaternion_x
{
public:
  explicit Init_Quaternion_x(::imu_msgs::msg::Quaternion & msg)
  : msg_(msg)
  {}
  Init_Quaternion_y x(::imu_msgs::msg::Quaternion::_x_type arg)
  {
    msg_.x = std::move(arg);
    return Init_Quaternion_y(msg_);
  }

private:
  ::imu_msgs::msg::Quaternion msg_;
};

class Init_Quaternion_w
{
public:
  Init_Quaternion_w()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_Quaternion_x w(::imu_msgs::msg::Quaternion::_w_type arg)
  {
    msg_.w = std::move(arg);
    return Init_Quaternion_x(msg_);
  }

private:
  ::imu_msgs::msg::Quaternion msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::imu_msgs::msg::Quaternion>()
{
  return imu_msgs::msg::builder::Init_Quaternion_w();
}

}  // namespace imu_msgs

#endif  // IMU_MSGS__MSG__DETAIL__QUATERNION__BUILDER_HPP_
