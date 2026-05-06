// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from imu_msgs:msg/IMUDataSingle.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "imu_msgs/msg/imu_data_single.h"


#ifndef IMU_MSGS__MSG__DETAIL__IMU_DATA_SINGLE__STRUCT_H_
#define IMU_MSGS__MSG__DETAIL__IMU_DATA_SINGLE__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Constants defined in the message

// Include directives for member types
// Member 'imu_data'
#include "imu_msgs/msg/detail/imu_data__struct.h"

/// Struct defined in msg/IMUDataSingle in the package imu_msgs.
typedef struct imu_msgs__msg__IMUDataSingle
{
  uint64_t timestamp;
  imu_msgs__msg__IMUData imu_data;
} imu_msgs__msg__IMUDataSingle;

// Struct for a sequence of imu_msgs__msg__IMUDataSingle.
typedef struct imu_msgs__msg__IMUDataSingle__Sequence
{
  imu_msgs__msg__IMUDataSingle * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} imu_msgs__msg__IMUDataSingle__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // IMU_MSGS__MSG__DETAIL__IMU_DATA_SINGLE__STRUCT_H_
