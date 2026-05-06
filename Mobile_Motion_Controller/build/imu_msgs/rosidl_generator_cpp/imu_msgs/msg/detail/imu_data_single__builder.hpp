// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from imu_msgs:msg/IMUDataSingle.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "imu_msgs/msg/imu_data_single.hpp"


#ifndef IMU_MSGS__MSG__DETAIL__IMU_DATA_SINGLE__BUILDER_HPP_
#define IMU_MSGS__MSG__DETAIL__IMU_DATA_SINGLE__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "imu_msgs/msg/detail/imu_data_single__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace imu_msgs
{

namespace msg
{

namespace builder
{

class Init_IMUDataSingle_imu_data
{
public:
  explicit Init_IMUDataSingle_imu_data(::imu_msgs::msg::IMUDataSingle & msg)
  : msg_(msg)
  {}
  ::imu_msgs::msg::IMUDataSingle imu_data(::imu_msgs::msg::IMUDataSingle::_imu_data_type arg)
  {
    msg_.imu_data = std::move(arg);
    return std::move(msg_);
  }

private:
  ::imu_msgs::msg::IMUDataSingle msg_;
};

class Init_IMUDataSingle_timestamp
{
public:
  Init_IMUDataSingle_timestamp()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_IMUDataSingle_imu_data timestamp(::imu_msgs::msg::IMUDataSingle::_timestamp_type arg)
  {
    msg_.timestamp = std::move(arg);
    return Init_IMUDataSingle_imu_data(msg_);
  }

private:
  ::imu_msgs::msg::IMUDataSingle msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::imu_msgs::msg::IMUDataSingle>()
{
  return imu_msgs::msg::builder::Init_IMUDataSingle_timestamp();
}

}  // namespace imu_msgs

#endif  // IMU_MSGS__MSG__DETAIL__IMU_DATA_SINGLE__BUILDER_HPP_
