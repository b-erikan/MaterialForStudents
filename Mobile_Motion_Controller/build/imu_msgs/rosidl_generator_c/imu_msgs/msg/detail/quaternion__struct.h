// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from imu_msgs:msg/Quaternion.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "imu_msgs/msg/quaternion.h"


#ifndef IMU_MSGS__MSG__DETAIL__QUATERNION__STRUCT_H_
#define IMU_MSGS__MSG__DETAIL__QUATERNION__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Constants defined in the message

/// Struct defined in msg/Quaternion in the package imu_msgs.
typedef struct imu_msgs__msg__Quaternion
{
  double w;
  double x;
  double y;
  double z;
} imu_msgs__msg__Quaternion;

// Struct for a sequence of imu_msgs__msg__Quaternion.
typedef struct imu_msgs__msg__Quaternion__Sequence
{
  imu_msgs__msg__Quaternion * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} imu_msgs__msg__Quaternion__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // IMU_MSGS__MSG__DETAIL__QUATERNION__STRUCT_H_
