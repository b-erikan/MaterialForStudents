// generated from rosidl_typesupport_fastrtps_c/resource/idl__type_support_c.cpp.em
// with input from base_com:msg/BaseWheelVel.idl
// generated code does not contain a copyright notice
#include "base_com/msg/detail/base_wheel_vel__rosidl_typesupport_fastrtps_c.h"


#include <cassert>
#include <cstddef>
#include <limits>
#include <string>
#include "rosidl_typesupport_fastrtps_c/identifier.h"
#include "rosidl_typesupport_fastrtps_c/serialization_helpers.hpp"
#include "rosidl_typesupport_fastrtps_c/wstring_conversion.hpp"
#include "rosidl_typesupport_fastrtps_cpp/message_type_support.h"
#include "base_com/msg/rosidl_typesupport_fastrtps_c__visibility_control.h"
#include "base_com/msg/detail/base_wheel_vel__struct.h"
#include "base_com/msg/detail/base_wheel_vel__functions.h"
#include "fastcdr/Cdr.h"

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

// includes and forward declarations of message dependencies and their conversion functions

#if defined(__cplusplus)
extern "C"
{
#endif


// forward declare type support functions


using _BaseWheelVel__ros_msg_type = base_com__msg__BaseWheelVel;


ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_base_com
bool cdr_serialize_base_com__msg__BaseWheelVel(
  const base_com__msg__BaseWheelVel * ros_message,
  eprosima::fastcdr::Cdr & cdr)
{
  // Field name: w1
  {
    cdr << ros_message->w1;
  }

  // Field name: w2
  {
    cdr << ros_message->w2;
  }

  // Field name: w3
  {
    cdr << ros_message->w3;
  }

  // Field name: w4
  {
    cdr << ros_message->w4;
  }

  return true;
}

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_base_com
bool cdr_deserialize_base_com__msg__BaseWheelVel(
  eprosima::fastcdr::Cdr & cdr,
  base_com__msg__BaseWheelVel * ros_message)
{
  // Field name: w1
  {
    cdr >> ros_message->w1;
  }

  // Field name: w2
  {
    cdr >> ros_message->w2;
  }

  // Field name: w3
  {
    cdr >> ros_message->w3;
  }

  // Field name: w4
  {
    cdr >> ros_message->w4;
  }

  return true;
}  // NOLINT(readability/fn_size)


ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_base_com
size_t get_serialized_size_base_com__msg__BaseWheelVel(
  const void * untyped_ros_message,
  size_t current_alignment)
{
  const _BaseWheelVel__ros_msg_type * ros_message = static_cast<const _BaseWheelVel__ros_msg_type *>(untyped_ros_message);
  (void)ros_message;
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  (void)padding;
  (void)wchar_size;

  // Field name: w1
  {
    size_t item_size = sizeof(ros_message->w1);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Field name: w2
  {
    size_t item_size = sizeof(ros_message->w2);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Field name: w3
  {
    size_t item_size = sizeof(ros_message->w3);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Field name: w4
  {
    size_t item_size = sizeof(ros_message->w4);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  return current_alignment - initial_alignment;
}


ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_base_com
size_t max_serialized_size_base_com__msg__BaseWheelVel(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment)
{
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  size_t last_member_size = 0;
  (void)last_member_size;
  (void)padding;
  (void)wchar_size;

  full_bounded = true;
  is_plain = true;

  // Field name: w1
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Field name: w2
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Field name: w3
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Field name: w4
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }


  size_t ret_val = current_alignment - initial_alignment;
  if (is_plain) {
    // All members are plain, and type is not empty.
    // We still need to check that the in-memory alignment
    // is the same as the CDR mandated alignment.
    using DataType = base_com__msg__BaseWheelVel;
    is_plain =
      (
      offsetof(DataType, w4) +
      last_member_size
      ) == ret_val;
  }
  return ret_val;
}

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_base_com
bool cdr_serialize_key_base_com__msg__BaseWheelVel(
  const base_com__msg__BaseWheelVel * ros_message,
  eprosima::fastcdr::Cdr & cdr)
{
  // Field name: w1
  {
    cdr << ros_message->w1;
  }

  // Field name: w2
  {
    cdr << ros_message->w2;
  }

  // Field name: w3
  {
    cdr << ros_message->w3;
  }

  // Field name: w4
  {
    cdr << ros_message->w4;
  }

  return true;
}

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_base_com
size_t get_serialized_size_key_base_com__msg__BaseWheelVel(
  const void * untyped_ros_message,
  size_t current_alignment)
{
  const _BaseWheelVel__ros_msg_type * ros_message = static_cast<const _BaseWheelVel__ros_msg_type *>(untyped_ros_message);
  (void)ros_message;

  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  (void)padding;
  (void)wchar_size;

  // Field name: w1
  {
    size_t item_size = sizeof(ros_message->w1);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Field name: w2
  {
    size_t item_size = sizeof(ros_message->w2);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Field name: w3
  {
    size_t item_size = sizeof(ros_message->w3);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Field name: w4
  {
    size_t item_size = sizeof(ros_message->w4);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  return current_alignment - initial_alignment;
}

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_base_com
size_t max_serialized_size_key_base_com__msg__BaseWheelVel(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment)
{
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  size_t last_member_size = 0;
  (void)last_member_size;
  (void)padding;
  (void)wchar_size;

  full_bounded = true;
  is_plain = true;
  // Field name: w1
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Field name: w2
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Field name: w3
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Field name: w4
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  size_t ret_val = current_alignment - initial_alignment;
  if (is_plain) {
    // All members are plain, and type is not empty.
    // We still need to check that the in-memory alignment
    // is the same as the CDR mandated alignment.
    using DataType = base_com__msg__BaseWheelVel;
    is_plain =
      (
      offsetof(DataType, w4) +
      last_member_size
      ) == ret_val;
  }
  return ret_val;
}


static bool _BaseWheelVel__cdr_serialize(
  const void * untyped_ros_message,
  eprosima::fastcdr::Cdr & cdr)
{
  if (!untyped_ros_message) {
    fprintf(stderr, "ros message handle is null\n");
    return false;
  }
  const base_com__msg__BaseWheelVel * ros_message = static_cast<const base_com__msg__BaseWheelVel *>(untyped_ros_message);
  (void)ros_message;
  return cdr_serialize_base_com__msg__BaseWheelVel(ros_message, cdr);
}

static bool _BaseWheelVel__cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  void * untyped_ros_message)
{
  if (!untyped_ros_message) {
    fprintf(stderr, "ros message handle is null\n");
    return false;
  }
  base_com__msg__BaseWheelVel * ros_message = static_cast<base_com__msg__BaseWheelVel *>(untyped_ros_message);
  (void)ros_message;
  return cdr_deserialize_base_com__msg__BaseWheelVel(cdr, ros_message);
}

static uint32_t _BaseWheelVel__get_serialized_size(const void * untyped_ros_message)
{
  return static_cast<uint32_t>(
    get_serialized_size_base_com__msg__BaseWheelVel(
      untyped_ros_message, 0));
}

static size_t _BaseWheelVel__max_serialized_size(char & bounds_info)
{
  bool full_bounded;
  bool is_plain;
  size_t ret_val;

  ret_val = max_serialized_size_base_com__msg__BaseWheelVel(
    full_bounded, is_plain, 0);

  bounds_info =
    is_plain ? ROSIDL_TYPESUPPORT_FASTRTPS_PLAIN_TYPE :
    full_bounded ? ROSIDL_TYPESUPPORT_FASTRTPS_BOUNDED_TYPE : ROSIDL_TYPESUPPORT_FASTRTPS_UNBOUNDED_TYPE;
  return ret_val;
}


static message_type_support_callbacks_t __callbacks_BaseWheelVel = {
  "base_com::msg",
  "BaseWheelVel",
  _BaseWheelVel__cdr_serialize,
  _BaseWheelVel__cdr_deserialize,
  _BaseWheelVel__get_serialized_size,
  _BaseWheelVel__max_serialized_size,
  nullptr
};

static rosidl_message_type_support_t _BaseWheelVel__type_support = {
  rosidl_typesupport_fastrtps_c__identifier,
  &__callbacks_BaseWheelVel,
  get_message_typesupport_handle_function,
  &base_com__msg__BaseWheelVel__get_type_hash,
  &base_com__msg__BaseWheelVel__get_type_description,
  &base_com__msg__BaseWheelVel__get_type_description_sources,
};

const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, base_com, msg, BaseWheelVel)() {
  return &_BaseWheelVel__type_support;
}

#if defined(__cplusplus)
}
#endif
