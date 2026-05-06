// generated from rosidl_typesupport_fastrtps_c/resource/idl__rosidl_typesupport_fastrtps_c.h.em
// with input from imu_msgs:msg/IMUDataSingle.idl
// generated code does not contain a copyright notice
#ifndef IMU_MSGS__MSG__DETAIL__IMU_DATA_SINGLE__ROSIDL_TYPESUPPORT_FASTRTPS_C_H_
#define IMU_MSGS__MSG__DETAIL__IMU_DATA_SINGLE__ROSIDL_TYPESUPPORT_FASTRTPS_C_H_


#include <stddef.h>
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_interface/macros.h"
#include "imu_msgs/msg/rosidl_typesupport_fastrtps_c__visibility_control.h"
#include "imu_msgs/msg/detail/imu_data_single__struct.h"
#include "fastcdr/Cdr.h"

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_imu_msgs
bool cdr_serialize_imu_msgs__msg__IMUDataSingle(
  const imu_msgs__msg__IMUDataSingle * ros_message,
  eprosima::fastcdr::Cdr & cdr);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_imu_msgs
bool cdr_deserialize_imu_msgs__msg__IMUDataSingle(
  eprosima::fastcdr::Cdr &,
  imu_msgs__msg__IMUDataSingle * ros_message);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_imu_msgs
size_t get_serialized_size_imu_msgs__msg__IMUDataSingle(
  const void * untyped_ros_message,
  size_t current_alignment);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_imu_msgs
size_t max_serialized_size_imu_msgs__msg__IMUDataSingle(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_imu_msgs
bool cdr_serialize_key_imu_msgs__msg__IMUDataSingle(
  const imu_msgs__msg__IMUDataSingle * ros_message,
  eprosima::fastcdr::Cdr & cdr);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_imu_msgs
size_t get_serialized_size_key_imu_msgs__msg__IMUDataSingle(
  const void * untyped_ros_message,
  size_t current_alignment);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_imu_msgs
size_t max_serialized_size_key_imu_msgs__msg__IMUDataSingle(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_imu_msgs
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, imu_msgs, msg, IMUDataSingle)();

#ifdef __cplusplus
}
#endif

#endif  // IMU_MSGS__MSG__DETAIL__IMU_DATA_SINGLE__ROSIDL_TYPESUPPORT_FASTRTPS_C_H_
