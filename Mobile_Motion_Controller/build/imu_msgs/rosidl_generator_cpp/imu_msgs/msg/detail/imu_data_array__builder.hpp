// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from imu_msgs:msg/IMUDataArray.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "imu_msgs/msg/imu_data_array.hpp"


#ifndef IMU_MSGS__MSG__DETAIL__IMU_DATA_ARRAY__BUILDER_HPP_
#define IMU_MSGS__MSG__DETAIL__IMU_DATA_ARRAY__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "imu_msgs/msg/detail/imu_data_array__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace imu_msgs
{

namespace msg
{

namespace builder
{

class Init_IMUDataArray_imu_data
{
public:
  explicit Init_IMUDataArray_imu_data(::imu_msgs::msg::IMUDataArray & msg)
  : msg_(msg)
  {}
  ::imu_msgs::msg::IMUDataArray imu_data(::imu_msgs::msg::IMUDataArray::_imu_data_type arg)
  {
    msg_.imu_data = std::move(arg);
    return std::move(msg_);
  }

private:
  ::imu_msgs::msg::IMUDataArray msg_;
};

class Init_IMUDataArray_timestamp
{
public:
  Init_IMUDataArray_timestamp()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_IMUDataArray_imu_data timestamp(::imu_msgs::msg::IMUDataArray::_timestamp_type arg)
  {
    msg_.timestamp = std::move(arg);
    return Init_IMUDataArray_imu_data(msg_);
  }

private:
  ::imu_msgs::msg::IMUDataArray msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::imu_msgs::msg::IMUDataArray>()
{
  return imu_msgs::msg::builder::Init_IMUDataArray_timestamp();
}

}  // namespace imu_msgs

#endif  // IMU_MSGS__MSG__DETAIL__IMU_DATA_ARRAY__BUILDER_HPP_
