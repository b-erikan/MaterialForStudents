// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from base_com:msg/BaseWheelVel.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "base_com/msg/base_wheel_vel.h"


#ifndef BASE_COM__MSG__DETAIL__BASE_WHEEL_VEL__STRUCT_H_
#define BASE_COM__MSG__DETAIL__BASE_WHEEL_VEL__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Constants defined in the message

/// Struct defined in msg/BaseWheelVel in the package base_com.
typedef struct base_com__msg__BaseWheelVel
{
  float w1;
  float w2;
  float w3;
  float w4;
} base_com__msg__BaseWheelVel;

// Struct for a sequence of base_com__msg__BaseWheelVel.
typedef struct base_com__msg__BaseWheelVel__Sequence
{
  base_com__msg__BaseWheelVel * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} base_com__msg__BaseWheelVel__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // BASE_COM__MSG__DETAIL__BASE_WHEEL_VEL__STRUCT_H_
