// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from base_com:msg/BaseWheelVel.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "base_com/msg/base_wheel_vel.hpp"


#ifndef BASE_COM__MSG__DETAIL__BASE_WHEEL_VEL__TRAITS_HPP_
#define BASE_COM__MSG__DETAIL__BASE_WHEEL_VEL__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "base_com/msg/detail/base_wheel_vel__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

namespace base_com
{

namespace msg
{

inline void to_flow_style_yaml(
  const BaseWheelVel & msg,
  std::ostream & out)
{
  out << "{";
  // member: w1
  {
    out << "w1: ";
    rosidl_generator_traits::value_to_yaml(msg.w1, out);
    out << ", ";
  }

  // member: w2
  {
    out << "w2: ";
    rosidl_generator_traits::value_to_yaml(msg.w2, out);
    out << ", ";
  }

  // member: w3
  {
    out << "w3: ";
    rosidl_generator_traits::value_to_yaml(msg.w3, out);
    out << ", ";
  }

  // member: w4
  {
    out << "w4: ";
    rosidl_generator_traits::value_to_yaml(msg.w4, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const BaseWheelVel & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: w1
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "w1: ";
    rosidl_generator_traits::value_to_yaml(msg.w1, out);
    out << "\n";
  }

  // member: w2
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "w2: ";
    rosidl_generator_traits::value_to_yaml(msg.w2, out);
    out << "\n";
  }

  // member: w3
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "w3: ";
    rosidl_generator_traits::value_to_yaml(msg.w3, out);
    out << "\n";
  }

  // member: w4
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "w4: ";
    rosidl_generator_traits::value_to_yaml(msg.w4, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const BaseWheelVel & msg, bool use_flow_style = false)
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

}  // namespace base_com

namespace rosidl_generator_traits
{

[[deprecated("use base_com::msg::to_block_style_yaml() instead")]]
inline void to_yaml(
  const base_com::msg::BaseWheelVel & msg,
  std::ostream & out, size_t indentation = 0)
{
  base_com::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use base_com::msg::to_yaml() instead")]]
inline std::string to_yaml(const base_com::msg::BaseWheelVel & msg)
{
  return base_com::msg::to_yaml(msg);
}

template<>
inline const char * data_type<base_com::msg::BaseWheelVel>()
{
  return "base_com::msg::BaseWheelVel";
}

template<>
inline const char * name<base_com::msg::BaseWheelVel>()
{
  return "base_com/msg/BaseWheelVel";
}

template<>
struct has_fixed_size<base_com::msg::BaseWheelVel>
  : std::integral_constant<bool, true> {};

template<>
struct has_bounded_size<base_com::msg::BaseWheelVel>
  : std::integral_constant<bool, true> {};

template<>
struct is_message<base_com::msg::BaseWheelVel>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // BASE_COM__MSG__DETAIL__BASE_WHEEL_VEL__TRAITS_HPP_
