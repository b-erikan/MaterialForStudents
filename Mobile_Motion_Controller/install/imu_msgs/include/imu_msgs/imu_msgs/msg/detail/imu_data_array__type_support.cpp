// generated from rosidl_typesupport_introspection_cpp/resource/idl__type_support.cpp.em
// with input from imu_msgs:msg/IMUDataArray.idl
// generated code does not contain a copyright notice

#include "array"
#include "cstddef"
#include "string"
#include "vector"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_interface/macros.h"
#include "imu_msgs/msg/detail/imu_data_array__functions.h"
#include "imu_msgs/msg/detail/imu_data_array__struct.hpp"
#include "rosidl_typesupport_introspection_cpp/field_types.hpp"
#include "rosidl_typesupport_introspection_cpp/identifier.hpp"
#include "rosidl_typesupport_introspection_cpp/message_introspection.hpp"
#include "rosidl_typesupport_introspection_cpp/message_type_support_decl.hpp"
#include "rosidl_typesupport_introspection_cpp/visibility_control.h"

namespace imu_msgs
{

namespace msg
{

namespace rosidl_typesupport_introspection_cpp
{

void IMUDataArray_init_function(
  void * message_memory, rosidl_runtime_cpp::MessageInitialization _init)
{
  new (message_memory) imu_msgs::msg::IMUDataArray(_init);
}

void IMUDataArray_fini_function(void * message_memory)
{
  auto typed_message = static_cast<imu_msgs::msg::IMUDataArray *>(message_memory);
  typed_message->~IMUDataArray();
}

size_t size_function__IMUDataArray__imu_data(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<imu_msgs::msg::IMUData> *>(untyped_member);
  return member->size();
}

const void * get_const_function__IMUDataArray__imu_data(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<imu_msgs::msg::IMUData> *>(untyped_member);
  return &member[index];
}

void * get_function__IMUDataArray__imu_data(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<imu_msgs::msg::IMUData> *>(untyped_member);
  return &member[index];
}

void fetch_function__IMUDataArray__imu_data(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const imu_msgs::msg::IMUData *>(
    get_const_function__IMUDataArray__imu_data(untyped_member, index));
  auto & value = *reinterpret_cast<imu_msgs::msg::IMUData *>(untyped_value);
  value = item;
}

void assign_function__IMUDataArray__imu_data(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<imu_msgs::msg::IMUData *>(
    get_function__IMUDataArray__imu_data(untyped_member, index));
  const auto & value = *reinterpret_cast<const imu_msgs::msg::IMUData *>(untyped_value);
  item = value;
}

void resize_function__IMUDataArray__imu_data(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<imu_msgs::msg::IMUData> *>(untyped_member);
  member->resize(size);
}

static const ::rosidl_typesupport_introspection_cpp::MessageMember IMUDataArray_message_member_array[2] = {
  {
    "timestamp",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_UINT64,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(imu_msgs::msg::IMUDataArray, timestamp),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "imu_data",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    ::rosidl_typesupport_introspection_cpp::get_message_type_support_handle<imu_msgs::msg::IMUData>(),  // members of sub message
    false,  // is key
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(imu_msgs::msg::IMUDataArray, imu_data),  // bytes offset in struct
    nullptr,  // default value
    size_function__IMUDataArray__imu_data,  // size() function pointer
    get_const_function__IMUDataArray__imu_data,  // get_const(index) function pointer
    get_function__IMUDataArray__imu_data,  // get(index) function pointer
    fetch_function__IMUDataArray__imu_data,  // fetch(index, &value) function pointer
    assign_function__IMUDataArray__imu_data,  // assign(index, value) function pointer
    resize_function__IMUDataArray__imu_data  // resize(index) function pointer
  }
};

static const ::rosidl_typesupport_introspection_cpp::MessageMembers IMUDataArray_message_members = {
  "imu_msgs::msg",  // message namespace
  "IMUDataArray",  // message name
  2,  // number of fields
  sizeof(imu_msgs::msg::IMUDataArray),
  false,  // has_any_key_member_
  IMUDataArray_message_member_array,  // message members
  IMUDataArray_init_function,  // function to initialize message memory (memory has to be allocated)
  IMUDataArray_fini_function  // function to terminate message instance (will not free memory)
};

static const rosidl_message_type_support_t IMUDataArray_message_type_support_handle = {
  ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  &IMUDataArray_message_members,
  get_message_typesupport_handle_function,
  &imu_msgs__msg__IMUDataArray__get_type_hash,
  &imu_msgs__msg__IMUDataArray__get_type_description,
  &imu_msgs__msg__IMUDataArray__get_type_description_sources,
};

}  // namespace rosidl_typesupport_introspection_cpp

}  // namespace msg

}  // namespace imu_msgs


namespace rosidl_typesupport_introspection_cpp
{

template<>
ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
get_message_type_support_handle<imu_msgs::msg::IMUDataArray>()
{
  return &::imu_msgs::msg::rosidl_typesupport_introspection_cpp::IMUDataArray_message_type_support_handle;
}

}  // namespace rosidl_typesupport_introspection_cpp

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, imu_msgs, msg, IMUDataArray)() {
  return &::imu_msgs::msg::rosidl_typesupport_introspection_cpp::IMUDataArray_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif
