// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from imu_msgs:msg/IMUDataSingle.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "imu_msgs/msg/imu_data_single.hpp"


#ifndef IMU_MSGS__MSG__DETAIL__IMU_DATA_SINGLE__STRUCT_HPP_
#define IMU_MSGS__MSG__DETAIL__IMU_DATA_SINGLE__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'imu_data'
#include "imu_msgs/msg/detail/imu_data__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__imu_msgs__msg__IMUDataSingle __attribute__((deprecated))
#else
# define DEPRECATED__imu_msgs__msg__IMUDataSingle __declspec(deprecated)
#endif

namespace imu_msgs
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct IMUDataSingle_
{
  using Type = IMUDataSingle_<ContainerAllocator>;

  explicit IMUDataSingle_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : imu_data(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->timestamp = 0ull;
    }
  }

  explicit IMUDataSingle_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : imu_data(_alloc, _init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->timestamp = 0ull;
    }
  }

  // field types and members
  using _timestamp_type =
    uint64_t;
  _timestamp_type timestamp;
  using _imu_data_type =
    imu_msgs::msg::IMUData_<ContainerAllocator>;
  _imu_data_type imu_data;

  // setters for named parameter idiom
  Type & set__timestamp(
    const uint64_t & _arg)
  {
    this->timestamp = _arg;
    return *this;
  }
  Type & set__imu_data(
    const imu_msgs::msg::IMUData_<ContainerAllocator> & _arg)
  {
    this->imu_data = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    imu_msgs::msg::IMUDataSingle_<ContainerAllocator> *;
  using ConstRawPtr =
    const imu_msgs::msg::IMUDataSingle_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<imu_msgs::msg::IMUDataSingle_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<imu_msgs::msg::IMUDataSingle_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      imu_msgs::msg::IMUDataSingle_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<imu_msgs::msg::IMUDataSingle_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      imu_msgs::msg::IMUDataSingle_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<imu_msgs::msg::IMUDataSingle_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<imu_msgs::msg::IMUDataSingle_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<imu_msgs::msg::IMUDataSingle_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__imu_msgs__msg__IMUDataSingle
    std::shared_ptr<imu_msgs::msg::IMUDataSingle_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__imu_msgs__msg__IMUDataSingle
    std::shared_ptr<imu_msgs::msg::IMUDataSingle_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const IMUDataSingle_ & other) const
  {
    if (this->timestamp != other.timestamp) {
      return false;
    }
    if (this->imu_data != other.imu_data) {
      return false;
    }
    return true;
  }
  bool operator!=(const IMUDataSingle_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct IMUDataSingle_

// alias to use template instance with default allocator
using IMUDataSingle =
  imu_msgs::msg::IMUDataSingle_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace imu_msgs

#endif  // IMU_MSGS__MSG__DETAIL__IMU_DATA_SINGLE__STRUCT_HPP_
