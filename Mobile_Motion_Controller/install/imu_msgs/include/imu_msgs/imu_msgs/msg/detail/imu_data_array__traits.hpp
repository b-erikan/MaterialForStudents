// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from imu_msgs:msg/IMUDataArray.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "imu_msgs/msg/imu_data_array.hpp"


#ifndef IMU_MSGS__MSG__DETAIL__IMU_DATA_ARRAY__TRAITS_HPP_
#define IMU_MSGS__MSG__DETAIL__IMU_DATA_ARRAY__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "imu_msgs/msg/detail/imu_data_array__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'imu_data'
#include "imu_msgs/msg/detail/imu_data__traits.hpp"

namespace imu_msgs
{

namespace msg
{

inline void to_flow_style_yaml(
  const IMUDataArray & msg,
  std::ostream & out)
{
  out << "{";
  // member: timestamp
  {
    out << "timestamp: ";
    rosidl_generator_traits::value_to_yaml(msg.timestamp, out);
    out << ", ";
  }

  // member: imu_data
  {
    if (msg.imu_data.size() == 0) {
      out << "imu_data: []";
    } else {
      out << "imu_data: [";
      size_t pending_items = msg.imu_data.size();
      for (auto item : msg.imu_data) {
        to_flow_style_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const IMUDataArray & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: timestamp
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "timestamp: ";
    rosidl_generator_traits::value_to_yaml(msg.timestamp, out);
    out << "\n";
  }

  // member: imu_data
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.imu_data.size() == 0) {
      out << "imu_data: []\n";
    } else {
      out << "imu_data:\n";
      for (auto item : msg.imu_data) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "-\n";
        to_block_style_yaml(item, out, indentation + 2);
      }
    }
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const IMUDataArray & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace msg

}  // namespace imu_msgs

namespace rosidl_generator_traits
{

[[deprecated("use imu_msgs::msg::to_block_style_yaml() instead")]]
inline void to_yaml(
  const imu_msgs::msg::IMUDataArray & msg,
  std::ostream & out, size_t indentation = 0)
{
  imu_msgs::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use imu_msgs::msg::to_yaml() instead")]]
inline std::string to_yaml(const imu_msgs::msg::IMUDataArray & msg)
{
  return imu_msgs::msg::to_yaml(msg);
}

template<>
inline const char * data_type<imu_msgs::msg::IMUDataArray>()
{
  return "imu_msgs::msg::IMUDataArray";
}

template<>
inline const char * name<imu_msgs::msg::IMUDataArray>()
{
  return "imu_msgs/msg/IMUDataArray";
}

template<>
struct has_fixed_size<imu_msgs::msg::IMUDataArray>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<imu_msgs::msg::IMUDataArray>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<imu_msgs::msg::IMUDataArray>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // IMU_MSGS__MSG__DETAIL__IMU_DATA_ARRAY__TRAITS_HPP_
