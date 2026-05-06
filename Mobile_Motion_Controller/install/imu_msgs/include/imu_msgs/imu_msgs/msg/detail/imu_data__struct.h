// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from imu_msgs:msg/IMUData.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "imu_msgs/msg/imu_data.h"


#ifndef IMU_MSGS__MSG__DETAIL__IMU_DATA__STRUCT_H_
#define IMU_MSGS__MSG__DETAIL__IMU_DATA__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Constants defined in the message

// Include directives for member types
// Member 'id'
#include "rosidl_runtime_c/string.h"
// Member 'orientation'
#include "imu_msgs/msg/detail/quaternion__struct.h"
// Member 'angular_velocity'
// Member 'linear_acceleration'
// Member 'magnetic_field'
#include "geometry_msgs/msg/detail/vector3__struct.h"

/// Struct defined in msg/IMUData in the package imu_msgs.
typedef struct imu_msgs__msg__IMUData
{
  rosidl_runtime_c__String id;
  imu_msgs__msg__Quaternion orientation;
  geometry_msgs__msg__Vector3 angular_velocity;
  geometry_msgs__msg__Vector3 linear_acceleration;
  geometry_msgs__msg__Vector3 magnetic_field;
} imu_msgs__msg__IMUData;

// Struct for a sequence of imu_msgs__msg__IMUData.
typedef struct imu_msgs__msg__IMUData__Sequence
{
  imu_msgs__msg__IMUData * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} imu_msgs__msg__IMUData__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // IMU_MSGS__MSG__DETAIL__IMU_DATA__STRUCT_H_
