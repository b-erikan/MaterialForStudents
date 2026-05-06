// generated from rosidl_generator_c/resource/idl__description.c.em
// with input from base_com:msg/BaseWheelVel.idl
// generated code does not contain a copyright notice

#include "base_com/msg/detail/base_wheel_vel__functions.h"

ROSIDL_GENERATOR_C_PUBLIC_base_com
const rosidl_type_hash_t *
base_com__msg__BaseWheelVel__get_type_hash(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_type_hash_t hash = {1, {
      0x4c, 0xdf, 0xc3, 0xa4, 0x82, 0x9e, 0x71, 0xb2,
      0x1b, 0x92, 0x32, 0x0b, 0xb3, 0x0f, 0xad, 0x74,
      0xb2, 0x57, 0xde, 0x29, 0x4e, 0xac, 0x71, 0x31,
      0xbd, 0xe7, 0xe9, 0x69, 0xe6, 0x54, 0x9c, 0x3b,
    }};
  return &hash;
}

#include <assert.h>
#include <string.h>

// Include directives for referenced types

// Hashes for external referenced types
#ifndef NDEBUG
#endif

static char base_com__msg__BaseWheelVel__TYPE_NAME[] = "base_com/msg/BaseWheelVel";

// Define type names, field names, and default values
static char base_com__msg__BaseWheelVel__FIELD_NAME__w1[] = "w1";
static char base_com__msg__BaseWheelVel__FIELD_NAME__w2[] = "w2";
static char base_com__msg__BaseWheelVel__FIELD_NAME__w3[] = "w3";
static char base_com__msg__BaseWheelVel__FIELD_NAME__w4[] = "w4";

static rosidl_runtime_c__type_description__Field base_com__msg__BaseWheelVel__FIELDS[] = {
  {
    {base_com__msg__BaseWheelVel__FIELD_NAME__w1, 2, 2},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_FLOAT,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {base_com__msg__BaseWheelVel__FIELD_NAME__w2, 2, 2},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_FLOAT,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {base_com__msg__BaseWheelVel__FIELD_NAME__w3, 2, 2},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_FLOAT,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {base_com__msg__BaseWheelVel__FIELD_NAME__w4, 2, 2},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_FLOAT,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
};

const rosidl_runtime_c__type_description__TypeDescription *
base_com__msg__BaseWheelVel__get_type_description(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static bool constructed = false;
  static const rosidl_runtime_c__type_description__TypeDescription description = {
    {
      {base_com__msg__BaseWheelVel__TYPE_NAME, 25, 25},
      {base_com__msg__BaseWheelVel__FIELDS, 4, 4},
    },
    {NULL, 0, 0},
  };
  if (!constructed) {
    constructed = true;
  }
  return &description;
}

static char toplevel_type_raw_source[] =
  "float32 w1\n"
  "float32 w2\n"
  "float32 w3\n"
  "float32 w4";

static char msg_encoding[] = "msg";

// Define all individual source functions

const rosidl_runtime_c__type_description__TypeSource *
base_com__msg__BaseWheelVel__get_individual_type_description_source(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static const rosidl_runtime_c__type_description__TypeSource source = {
    {base_com__msg__BaseWheelVel__TYPE_NAME, 25, 25},
    {msg_encoding, 3, 3},
    {toplevel_type_raw_source, 44, 44},
  };
  return &source;
}

const rosidl_runtime_c__type_description__TypeSource__Sequence *
base_com__msg__BaseWheelVel__get_type_description_sources(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_runtime_c__type_description__TypeSource sources[1];
  static const rosidl_runtime_c__type_description__TypeSource__Sequence source_sequence = {sources, 1, 1};
  static bool constructed = false;
  if (!constructed) {
    sources[0] = *base_com__msg__BaseWheelVel__get_individual_type_description_source(NULL),
    constructed = true;
  }
  return &source_sequence;
}
