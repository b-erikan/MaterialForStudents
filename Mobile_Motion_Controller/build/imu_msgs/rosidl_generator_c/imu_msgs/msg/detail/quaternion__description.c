// generated from rosidl_generator_c/resource/idl__description.c.em
// with input from imu_msgs:msg/Quaternion.idl
// generated code does not contain a copyright notice

#include "imu_msgs/msg/detail/quaternion__functions.h"

ROSIDL_GENERATOR_C_PUBLIC_imu_msgs
const rosidl_type_hash_t *
imu_msgs__msg__Quaternion__get_type_hash(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_type_hash_t hash = {1, {
      0x46, 0x74, 0xee, 0xcb, 0x85, 0x3a, 0xb9, 0xb2,
      0xa3, 0x89, 0xdb, 0x05, 0xd3, 0xdb, 0x21, 0x8f,
      0xaa, 0x74, 0x68, 0x66, 0x60, 0xe9, 0x59, 0x45,
      0x28, 0x55, 0x8f, 0xdd, 0xd6, 0x9d, 0x18, 0x51,
    }};
  return &hash;
}

#include <assert.h>
#include <string.h>

// Include directives for referenced types

// Hashes for external referenced types
#ifndef NDEBUG
#endif

static char imu_msgs__msg__Quaternion__TYPE_NAME[] = "imu_msgs/msg/Quaternion";

// Define type names, field names, and default values
static char imu_msgs__msg__Quaternion__FIELD_NAME__w[] = "w";
static char imu_msgs__msg__Quaternion__FIELD_NAME__x[] = "x";
static char imu_msgs__msg__Quaternion__FIELD_NAME__y[] = "y";
static char imu_msgs__msg__Quaternion__FIELD_NAME__z[] = "z";

static rosidl_runtime_c__type_description__Field imu_msgs__msg__Quaternion__FIELDS[] = {
  {
    {imu_msgs__msg__Quaternion__FIELD_NAME__w, 1, 1},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_DOUBLE,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {imu_msgs__msg__Quaternion__FIELD_NAME__x, 1, 1},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_DOUBLE,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {imu_msgs__msg__Quaternion__FIELD_NAME__y, 1, 1},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_DOUBLE,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {imu_msgs__msg__Quaternion__FIELD_NAME__z, 1, 1},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_DOUBLE,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
};

const rosidl_runtime_c__type_description__TypeDescription *
imu_msgs__msg__Quaternion__get_type_description(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static bool constructed = false;
  static const rosidl_runtime_c__type_description__TypeDescription description = {
    {
      {imu_msgs__msg__Quaternion__TYPE_NAME, 23, 23},
      {imu_msgs__msg__Quaternion__FIELDS, 4, 4},
    },
    {NULL, 0, 0},
  };
  if (!constructed) {
    constructed = true;
  }
  return &description;
}

static char toplevel_type_raw_source[] =
  "float64 w\n"
  "float64 x\n"
  "float64 y\n"
  "float64 z";

static char msg_encoding[] = "msg";

// Define all individual source functions

const rosidl_runtime_c__type_description__TypeSource *
imu_msgs__msg__Quaternion__get_individual_type_description_source(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static const rosidl_runtime_c__type_description__TypeSource source = {
    {imu_msgs__msg__Quaternion__TYPE_NAME, 23, 23},
    {msg_encoding, 3, 3},
    {toplevel_type_raw_source, 39, 39},
  };
  return &source;
}

const rosidl_runtime_c__type_description__TypeSource__Sequence *
imu_msgs__msg__Quaternion__get_type_description_sources(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_runtime_c__type_description__TypeSource sources[1];
  static const rosidl_runtime_c__type_description__TypeSource__Sequence source_sequence = {sources, 1, 1};
  static bool constructed = false;
  if (!constructed) {
    sources[0] = *imu_msgs__msg__Quaternion__get_individual_type_description_source(NULL),
    constructed = true;
  }
  return &source_sequence;
}
