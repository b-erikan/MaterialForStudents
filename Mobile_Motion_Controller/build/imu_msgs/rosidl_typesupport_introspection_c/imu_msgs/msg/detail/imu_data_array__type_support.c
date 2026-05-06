// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from imu_msgs:msg/IMUDataArray.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "imu_msgs/msg/detail/imu_data_array__rosidl_typesupport_introspection_c.h"
#include "imu_msgs/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "imu_msgs/msg/detail/imu_data_array__functions.h"
#include "imu_msgs/msg/detail/imu_data_array__struct.h"


// Include directives for member types
// Member `imu_data`
#include "imu_msgs/msg/imu_data.h"
// Member `imu_data`
#include "imu_msgs/msg/detail/imu_data__rosidl_typesupport_introspection_c.h"

#ifdef __cplusplus
extern "C"
{
#endif

void imu_msgs__msg__IMUDataArray__rosidl_typesupport_introspection_c__IMUDataArray_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  imu_msgs__msg__IMUDataArray__init(message_memory);
}

void imu_msgs__msg__IMUDataArray__rosidl_typesupport_introspection_c__IMUDataArray_fini_function(void * message_memory)
{
  imu_msgs__msg__IMUDataArray__fini(message_memory);
}

size_t imu_msgs__msg__IMUDataArray__rosidl_typesupport_introspection_c__size_function__IMUDataArray__imu_data(
  const void * untyped_member)
{
  const imu_msgs__msg__IMUData__Sequence * member =
    (const imu_msgs__msg__IMUData__Sequence *)(untyped_member);
  return member->size;
}

const void * imu_msgs__msg__IMUDataArray__rosidl_typesupport_introspection_c__get_const_function__IMUDataArray__imu_data(
  const void * untyped_member, size_t index)
{
  const imu_msgs__msg__IMUData__Sequence * member =
    (const imu_msgs__msg__IMUData__Sequence *)(untyped_member);
  return &member->data[index];
}

void * imu_msgs__msg__IMUDataArray__rosidl_typesupport_introspection_c__get_function__IMUDataArray__imu_data(
  void * untyped_member, size_t index)
{
  imu_msgs__msg__IMUData__Sequence * member =
    (imu_msgs__msg__IMUData__Sequence *)(untyped_member);
  return &member->data[index];
}

void imu_msgs__msg__IMUDataArray__rosidl_typesupport_introspection_c__fetch_function__IMUDataArray__imu_data(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const imu_msgs__msg__IMUData * item =
    ((const imu_msgs__msg__IMUData *)
    imu_msgs__msg__IMUDataArray__rosidl_typesupport_introspection_c__get_const_function__IMUDataArray__imu_data(untyped_member, index));
  imu_msgs__msg__IMUData * value =
    (imu_msgs__msg__IMUData *)(untyped_value);
  *value = *item;
}

void imu_msgs__msg__IMUDataArray__rosidl_typesupport_introspection_c__assign_function__IMUDataArray__imu_data(
  void * untyped_member, size_t index, const void * untyped_value)
{
  imu_msgs__msg__IMUData * item =
    ((imu_msgs__msg__IMUData *)
    imu_msgs__msg__IMUDataArray__rosidl_typesupport_introspection_c__get_function__IMUDataArray__imu_data(untyped_member, index));
  const imu_msgs__msg__IMUData * value =
    (const imu_msgs__msg__IMUData *)(untyped_value);
  *item = *value;
}

bool imu_msgs__msg__IMUDataArray__rosidl_typesupport_introspection_c__resize_function__IMUDataArray__imu_data(
  void * untyped_member, size_t size)
{
  imu_msgs__msg__IMUData__Sequence * member =
    (imu_msgs__msg__IMUData__Sequence *)(untyped_member);
  imu_msgs__msg__IMUData__Sequence__fini(member);
  return imu_msgs__msg__IMUData__Sequence__init(member, size);
}

static rosidl_typesupport_introspection_c__MessageMember imu_msgs__msg__IMUDataArray__rosidl_typesupport_introspection_c__IMUDataArray_message_member_array[2] = {
  {
    "timestamp",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_UINT64,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(imu_msgs__msg__IMUDataArray, timestamp),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "imu_data",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is key
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(imu_msgs__msg__IMUDataArray, imu_data),  // bytes offset in struct
    NULL,  // default value
    imu_msgs__msg__IMUDataArray__rosidl_typesupport_introspection_c__size_function__IMUDataArray__imu_data,  // size() function pointer
    imu_msgs__msg__IMUDataArray__rosidl_typesupport_introspection_c__get_const_function__IMUDataArray__imu_data,  // get_const(index) function pointer
    imu_msgs__msg__IMUDataArray__rosidl_typesupport_introspection_c__get_function__IMUDataArray__imu_data,  // get(index) function pointer
    imu_msgs__msg__IMUDataArray__rosidl_typesupport_introspection_c__fetch_function__IMUDataArray__imu_data,  // fetch(index, &value) function pointer
    imu_msgs__msg__IMUDataArray__rosidl_typesupport_introspection_c__assign_function__IMUDataArray__imu_data,  // assign(index, value) function pointer
    imu_msgs__msg__IMUDataArray__rosidl_typesupport_introspection_c__resize_function__IMUDataArray__imu_data  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers imu_msgs__msg__IMUDataArray__rosidl_typesupport_introspection_c__IMUDataArray_message_members = {
  "imu_msgs__msg",  // message namespace
  "IMUDataArray",  // message name
  2,  // number of fields
  sizeof(imu_msgs__msg__IMUDataArray),
  false,  // has_any_key_member_
  imu_msgs__msg__IMUDataArray__rosidl_typesupport_introspection_c__IMUDataArray_message_member_array,  // message members
  imu_msgs__msg__IMUDataArray__rosidl_typesupport_introspection_c__IMUDataArray_init_function,  // function to initialize message memory (memory has to be allocated)
  imu_msgs__msg__IMUDataArray__rosidl_typesupport_introspection_c__IMUDataArray_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t imu_msgs__msg__IMUDataArray__rosidl_typesupport_introspection_c__IMUDataArray_message_type_support_handle = {
  0,
  &imu_msgs__msg__IMUDataArray__rosidl_typesupport_introspection_c__IMUDataArray_message_members,
  get_message_typesupport_handle_function,
  &imu_msgs__msg__IMUDataArray__get_type_hash,
  &imu_msgs__msg__IMUDataArray__get_type_description,
  &imu_msgs__msg__IMUDataArray__get_type_description_sources,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_imu_msgs
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, imu_msgs, msg, IMUDataArray)() {
  imu_msgs__msg__IMUDataArray__rosidl_typesupport_introspection_c__IMUDataArray_message_member_array[1].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, imu_msgs, msg, IMUData)();
  if (!imu_msgs__msg__IMUDataArray__rosidl_typesupport_introspection_c__IMUDataArray_message_type_support_handle.typesupport_identifier) {
    imu_msgs__msg__IMUDataArray__rosidl_typesupport_introspection_c__IMUDataArray_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &imu_msgs__msg__IMUDataArray__rosidl_typesupport_introspection_c__IMUDataArray_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
