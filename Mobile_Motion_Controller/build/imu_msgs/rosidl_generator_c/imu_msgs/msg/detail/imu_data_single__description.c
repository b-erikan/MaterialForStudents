// generated from rosidl_generator_c/resource/idl__description.c.em
// with input from imu_msgs:msg/IMUDataSingle.idl
// generated code does not contain a copyright notice

#include "imu_msgs/msg/detail/imu_data_single__functions.h"

ROSIDL_GENERATOR_C_PUBLIC_imu_msgs
const rosidl_type_hash_t *
imu_msgs__msg__IMUDataSingle__get_type_hash(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_type_hash_t hash = {1, {
      0x07, 0xc7, 0x10, 0xdc, 0x69, 0xbb, 0x90, 0xed,
      0x74, 0xab, 0x5d, 0x6f, 0xe4, 0x2f, 0x80, 0x12,
      0x2e, 0x82, 0x71, 0xe3, 0x7e, 0xbe, 0xc2, 0x8a,
      0x29, 0x15, 0x48, 0x2e, 0x90, 0x05, 0xe7, 0x99,
    }};
  return &hash;
}

#include <assert.h>
#include <string.h>

// Include directives for referenced types
#include "geometry_msgs/msg/detail/vector3__functions.h"
#include "imu_msgs/msg/detail/quaternion__functions.h"
#include "imu_msgs/msg/detail/imu_data__functions.h"

// Hashes for external referenced types
#ifndef NDEBUG
static const rosidl_type_hash_t geometry_msgs__msg__Vector3__EXPECTED_HASH = {1, {
    0xcc, 0x12, 0xfe, 0x83, 0xe4, 0xc0, 0x27, 0x19,
    0xf1, 0xce, 0x80, 0x70, 0xbf, 0xd1, 0x4a, 0xec,
    0xd4, 0x0f, 0x75, 0xa9, 0x66, 0x96, 0xa6, 0x7a,
    0x2a, 0x1f, 0x37, 0xf7, 0xdb, 0xb0, 0x76, 0x5d,
  }};
static const rosidl_type_hash_t imu_msgs__msg__IMUData__EXPECTED_HASH = {1, {
    0xaa, 0x96, 0x11, 0xc8, 0x20, 0xa2, 0x1a, 0xdf,
    0xf9, 0x43, 0x36, 0x03, 0x18, 0x1b, 0x71, 0x6d,
    0x09, 0x7a, 0xff, 0x60, 0x6c, 0xf9, 0x89, 0x0c,
    0xd4, 0x59, 0x40, 0x67, 0xb7, 0xa9, 0xec, 0x3f,
  }};
static const rosidl_type_hash_t imu_msgs__msg__Quaternion__EXPECTED_HASH = {1, {
    0x46, 0x74, 0xee, 0xcb, 0x85, 0x3a, 0xb9, 0xb2,
    0xa3, 0x89, 0xdb, 0x05, 0xd3, 0xdb, 0x21, 0x8f,
    0xaa, 0x74, 0x68, 0x66, 0x60, 0xe9, 0x59, 0x45,
    0x28, 0x55, 0x8f, 0xdd, 0xd6, 0x9d, 0x18, 0x51,
  }};
#endif

static char imu_msgs__msg__IMUDataSingle__TYPE_NAME[] = "imu_msgs/msg/IMUDataSingle";
static char geometry_msgs__msg__Vector3__TYPE_NAME[] = "geometry_msgs/msg/Vector3";
static char imu_msgs__msg__IMUData__TYPE_NAME[] = "imu_msgs/msg/IMUData";
static char imu_msgs__msg__Quaternion__TYPE_NAME[] = "imu_msgs/msg/Quaternion";

// Define type names, field names, and default values
static char imu_msgs__msg__IMUDataSingle__FIELD_NAME__timestamp[] = "timestamp";
static char imu_msgs__msg__IMUDataSingle__FIELD_NAME__imu_data[] = "imu_data";

static rosidl_runtime_c__type_description__Field imu_msgs__msg__IMUDataSingle__FIELDS[] = {
  {
    {imu_msgs__msg__IMUDataSingle__FIELD_NAME__timestamp, 9, 9},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_UINT64,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {imu_msgs__msg__IMUDataSingle__FIELD_NAME__imu_data, 8, 8},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_NESTED_TYPE,
      0,
      0,
      {imu_msgs__msg__IMUData__TYPE_NAME, 20, 20},
    },
    {NULL, 0, 0},
  },
};

static rosidl_runtime_c__type_description__IndividualTypeDescription imu_msgs__msg__IMUDataSingle__REFERENCED_TYPE_DESCRIPTIONS[] = {
  {
    {geometry_msgs__msg__Vector3__TYPE_NAME, 25, 25},
    {NULL, 0, 0},
  },
  {
    {imu_msgs__msg__IMUData__TYPE_NAME, 20, 20},
    {NULL, 0, 0},
  },
  {
    {imu_msgs__msg__Quaternion__TYPE_NAME, 23, 23},
    {NULL, 0, 0},
  },
};

const rosidl_runtime_c__type_description__TypeDescription *
imu_msgs__msg__IMUDataSingle__get_type_description(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static bool constructed = false;
  static const rosidl_runtime_c__type_description__TypeDescription description = {
    {
      {imu_msgs__msg__IMUDataSingle__TYPE_NAME, 26, 26},
      {imu_msgs__msg__IMUDataSingle__FIELDS, 2, 2},
    },
    {imu_msgs__msg__IMUDataSingle__REFERENCED_TYPE_DESCRIPTIONS, 3, 3},
  };
  if (!constructed) {
    assert(0 == memcmp(&geometry_msgs__msg__Vector3__EXPECTED_HASH, geometry_msgs__msg__Vector3__get_type_hash(NULL), sizeof(rosidl_type_hash_t)));
    description.referenced_type_descriptions.data[0].fields = geometry_msgs__msg__Vector3__get_type_description(NULL)->type_description.fields;
    assert(0 == memcmp(&imu_msgs__msg__IMUData__EXPECTED_HASH, imu_msgs__msg__IMUData__get_type_hash(NULL), sizeof(rosidl_type_hash_t)));
    description.referenced_type_descriptions.data[1].fields = imu_msgs__msg__IMUData__get_type_description(NULL)->type_description.fields;
    assert(0 == memcmp(&imu_msgs__msg__Quaternion__EXPECTED_HASH, imu_msgs__msg__Quaternion__get_type_hash(NULL), sizeof(rosidl_type_hash_t)));
    description.referenced_type_descriptions.data[2].fields = imu_msgs__msg__Quaternion__get_type_description(NULL)->type_description.fields;
    constructed = true;
  }
  return &description;
}

static char toplevel_type_raw_source[] =
  "uint64 timestamp\n"
  "imu_msgs/IMUData imu_data";

static char msg_encoding[] = "msg";

// Define all individual source functions

const rosidl_runtime_c__type_description__TypeSource *
imu_msgs__msg__IMUDataSingle__get_individual_type_description_source(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static const rosidl_runtime_c__type_description__TypeSource source = {
    {imu_msgs__msg__IMUDataSingle__TYPE_NAME, 26, 26},
    {msg_encoding, 3, 3},
    {toplevel_type_raw_source, 42, 42},
  };
  return &source;
}

const rosidl_runtime_c__type_description__TypeSource__Sequence *
imu_msgs__msg__IMUDataSingle__get_type_description_sources(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_runtime_c__type_description__TypeSource sources[4];
  static const rosidl_runtime_c__type_description__TypeSource__Sequence source_sequence = {sources, 4, 4};
  static bool constructed = false;
  if (!constructed) {
    sources[0] = *imu_msgs__msg__IMUDataSingle__get_individual_type_description_source(NULL),
    sources[1] = *geometry_msgs__msg__Vector3__get_individual_type_description_source(NULL);
    sources[2] = *imu_msgs__msg__IMUData__get_individual_type_description_source(NULL);
    sources[3] = *imu_msgs__msg__Quaternion__get_individual_type_description_source(NULL);
    constructed = true;
  }
  return &source_sequence;
}
