// generated from rosidl_typesupport_cpp/resource/idl__type_support.cpp.em
// with input from imu_msgs:msg/IMUDataArray.idl
// generated code does not contain a copyright notice

#include "cstddef"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "imu_msgs/msg/detail/imu_data_array__functions.h"
#include "imu_msgs/msg/detail/imu_data_array__struct.hpp"
#include "rosidl_typesupport_cpp/identifier.hpp"
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_c/type_support_map.h"
#include "rosidl_typesupport_cpp/message_type_support_dispatch.hpp"
#include "rosidl_typesupport_cpp/visibility_control.h"
#include "rosidl_typesupport_interface/macros.h"

namespace imu_msgs
{

namespace msg
{

namespace rosidl_typesupport_cpp
{

typedef struct _IMUDataArray_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _IMUDataArray_type_support_ids_t;

static const _IMUDataArray_type_support_ids_t _IMUDataArray_message_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_cpp",  // ::rosidl_typesupport_fastrtps_cpp::typesupport_identifier,
    "rosidl_typesupport_introspection_cpp",  // ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  }
};

typedef struct _IMUDataArray_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _IMUDataArray_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _IMUDataArray_type_support_symbol_names_t _IMUDataArray_message_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, imu_msgs, msg, IMUDataArray)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, imu_msgs, msg, IMUDataArray)),
  }
};

typedef struct _IMUDataArray_type_support_data_t
{
  void * data[2];
} _IMUDataArray_type_support_data_t;

static _IMUDataArray_type_support_data_t _IMUDataArray_message_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _IMUDataArray_message_typesupport_map = {
  2,
  "imu_msgs",
  &_IMUDataArray_message_typesupport_ids.typesupport_identifier[0],
  &_IMUDataArray_message_typesupport_symbol_names.symbol_name[0],
  &_IMUDataArray_message_typesupport_data.data[0],
};

static const rosidl_message_type_support_t IMUDataArray_message_type_support_handle = {
  ::rosidl_typesupport_cpp::typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_IMUDataArray_message_typesupport_map),
  ::rosidl_typesupport_cpp::get_message_typesupport_handle_function,
  &imu_msgs__msg__IMUDataArray__get_type_hash,
  &imu_msgs__msg__IMUDataArray__get_type_description,
  &imu_msgs__msg__IMUDataArray__get_type_description_sources,
};

}  // namespace rosidl_typesupport_cpp

}  // namespace msg

}  // namespace imu_msgs

namespace rosidl_typesupport_cpp
{

template<>
ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
get_message_type_support_handle<imu_msgs::msg::IMUDataArray>()
{
  return &::imu_msgs::msg::rosidl_typesupport_cpp::IMUDataArray_message_type_support_handle;
}

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_cpp, imu_msgs, msg, IMUDataArray)() {
  return get_message_type_support_handle<imu_msgs::msg::IMUDataArray>();
}

#ifdef __cplusplus
}
#endif
}  // namespace rosidl_typesupport_cpp
