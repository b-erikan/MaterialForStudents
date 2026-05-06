// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from imu_msgs:msg/IMUData.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "imu_msgs/msg/imu_data.hpp"


#ifndef IMU_MSGS__MSG__DETAIL__IMU_DATA__BUILDER_HPP_
#define IMU_MSGS__MSG__DETAIL__IMU_DATA__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "imu_msgs/msg/detail/imu_data__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace imu_msgs
{

namespace msg
{

namespace builder
{

class Init_IMUData_magnetic_field
{
public:
  explicit Init_IMUData_magnetic_field(::imu_msgs::msg::IMUData & msg)
  : msg_(msg)
  {}
  ::imu_msgs::msg::IMUData magnetic_field(::imu_msgs::msg::IMUData::_magnetic_field_type arg)
  {
    msg_.magnetic_field = std::move(arg);
    return std::move(msg_);
  }

private:
  ::imu_msgs::msg::IMUData msg_;
};

class Init_IMUData_linear_acceleration
{
public:
  explicit Init_IMUData_linear_acceleration(::imu_msgs::msg::IMUData & msg)
  : msg_(msg)
  {}
  Init_IMUData_magnetic_field linear_acceleration(::imu_msgs::msg::IMUData::_linear_acceleration_type arg)
  {
    msg_.linear_acceleration = std::move(arg);
    return Init_IMUData_magnetic_field(msg_);
  }

private:
  ::imu_msgs::msg::IMUData msg_;
};

class Init_IMUData_angular_velocity
{
public:
  explicit Init_IMUData_angular_velocity(::imu_msgs::msg::IMUData & msg)
  : msg_(msg)
  {}
  Init_IMUData_linear_acceleration angular_velocity(::imu_msgs::msg::IMUData::_angular_velocity_type arg)
  {
    msg_.angular_velocity = std::move(arg);
    return Init_IMUData_linear_acceleration(msg_);
  }

private:
  ::imu_msgs::msg::IMUData msg_;
};

class Init_IMUData_orientation
{
public:
  explicit Init_IMUData_orientation(::imu_msgs::msg::IMUData & msg)
  : msg_(msg)
  {}
  Init_IMUData_angular_velocity orientation(::imu_msgs::msg::IMUData::_orientation_type arg)
  {
    msg_.orientation = std::move(arg);
    return Init_IMUData_angular_velocity(msg_);
  }

private:
  ::imu_msgs::msg::IMUData msg_;
};

class Init_IMUData_id
{
public:
  Init_IMUData_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_IMUData_orientation id(::imu_msgs::msg::IMUData::_id_type arg)
  {
    msg_.id = std::move(arg);
    return Init_IMUData_orientation(msg_);
  }

private:
  ::imu_msgs::msg::IMUData msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::imu_msgs::msg::IMUData>()
{
  return imu_msgs::msg::builder::Init_IMUData_id();
}

}  // namespace imu_msgs

#endif  // IMU_MSGS__MSG__DETAIL__IMU_DATA__BUILDER_HPP_
