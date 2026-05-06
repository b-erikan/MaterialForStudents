// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from imu_msgs:msg/IMUDataArray.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "imu_msgs/msg/imu_data_array.h"


#ifndef IMU_MSGS__MSG__DETAIL__IMU_DATA_ARRAY__STRUCT_H_
#define IMU_MSGS__MSG__DETAIL__IMU_DATA_ARRAY__STRUCT_H_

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

/// Struct defined in msg/IMUDataArray in the package imu_msgs.
typedef struct imu_msgs__msg__IMUDataArray
{
  uint64_t timestamp;
  imu_msgs__msg__IMUData__Sequence imu_data;
} imu_msgs__msg__IMUDataArray;

// Struct for a sequence of imu_msgs__msg__IMUDataArray.
typedef struct imu_msgs__msg__IMUDataArray__Sequence
{
  imu_msgs__msg__IMUDataArray * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} imu_msgs__msg__IMUDataArray__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // IMU_MSGS__MSG__DETAIL__IMU_DATA_ARRAY__STRUCT_H_
