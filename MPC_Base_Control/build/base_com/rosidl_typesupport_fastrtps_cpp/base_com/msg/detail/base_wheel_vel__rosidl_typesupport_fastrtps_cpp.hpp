// generated from rosidl_typesupport_fastrtps_cpp/resource/idl__rosidl_typesupport_fastrtps_cpp.hpp.em
// with input from base_com:msg/BaseWheelVel.idl
// generated code does not contain a copyright notice

#ifndef BASE_COM__MSG__DETAIL__BASE_WHEEL_VEL__ROSIDL_TYPESUPPORT_FASTRTPS_CPP_HPP_
#define BASE_COM__MSG__DETAIL__BASE_WHEEL_VEL__ROSIDL_TYPESUPPORT_FASTRTPS_CPP_HPP_

#include <cstddef>
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_interface/macros.h"
#include "base_com/msg/rosidl_typesupport_fastrtps_cpp__visibility_control.h"
#include "base_com/msg/detail/base_wheel_vel__struct.hpp"

#ifndef _WIN32
# pragma GCC diagnostic push
# pragma GCC diagnostic ignored "-Wunused-parameter"
# ifdef __clang__
#  pragma clang diagnostic ignored "-Wdeprecated-register"
#  pragma clang diagnostic ignored "-Wreturn-type-c-linkage"
# endif
#endif
#ifndef _WIN32
# pragma GCC diagnostic pop
#endif

#include "fastcdr/Cdr.h"

namespace base_com
{

namespace msg
{

namespace typesupport_fastrtps_cpp
{

bool
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_base_com
cdr_serialize(
  const base_com::msg::BaseWheelVel & ros_message,
  eprosima::fastcdr::Cdr & cdr);

bool
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_base_com
cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  base_com::msg::BaseWheelVel & ros_message);

size_t
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_base_com
get_serialized_size(
  const base_com::msg::BaseWheelVel & ros_message,
  size_t current_alignment);

size_t
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_base_com
max_serialized_size_BaseWheelVel(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

bool
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_base_com
cdr_serialize_key(
  const base_com::msg::BaseWheelVel & ros_message,
  eprosima::fastcdr::Cdr &);

size_t
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_base_com
get_serialized_size_key(
  const base_com::msg::BaseWheelVel & ros_message,
  size_t current_alignment);

size_t
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_base_com
max_serialized_size_key_BaseWheelVel(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

}  // namespace typesupport_fastrtps_cpp

}  // namespace msg

}  // namespace base_com

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_base_com
const rosidl_message_type_support_t *
  ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, base_com, msg, BaseWheelVel)();

#ifdef __cplusplus
}
#endif

#endif  // BASE_COM__MSG__DETAIL__BASE_WHEEL_VEL__ROSIDL_TYPESUPPORT_FASTRTPS_CPP_HPP_
