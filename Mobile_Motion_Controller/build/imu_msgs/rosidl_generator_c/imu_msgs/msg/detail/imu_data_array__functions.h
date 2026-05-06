// generated from rosidl_generator_c/resource/idl__functions.h.em
// with input from imu_msgs:msg/IMUDataArray.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "imu_msgs/msg/imu_data_array.h"


#ifndef IMU_MSGS__MSG__DETAIL__IMU_DATA_ARRAY__FUNCTIONS_H_
#define IMU_MSGS__MSG__DETAIL__IMU_DATA_ARRAY__FUNCTIONS_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stdlib.h>

#include "rosidl_runtime_c/action_type_support_struct.h"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_runtime_c/service_type_support_struct.h"
#include "rosidl_runtime_c/type_description/type_description__struct.h"
#include "rosidl_runtime_c/type_description/type_source__struct.h"
#include "rosidl_runtime_c/type_hash.h"
#include "rosidl_runtime_c/visibility_control.h"
#include "imu_msgs/msg/rosidl_generator_c__visibility_control.h"

#include "imu_msgs/msg/detail/imu_data_array__struct.h"

/// Initialize msg/IMUDataArray message.
/**
 * If the init function is called twice for the same message without
 * calling fini inbetween previously allocated memory will be leaked.
 * \param[in,out] msg The previously allocated message pointer.
 * Fields without a default value will not be initialized by this function.
 * You might want to call memset(msg, 0, sizeof(
 * imu_msgs__msg__IMUDataArray
 * )) before or use
 * imu_msgs__msg__IMUDataArray__create()
 * to allocate and initialize the message.
 * \return true if initialization was successful, otherwise false
 */
ROSIDL_GENERATOR_C_PUBLIC_imu_msgs
bool
imu_msgs__msg__IMUDataArray__init(imu_msgs__msg__IMUDataArray * msg);

/// Finalize msg/IMUDataArray message.
/**
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_imu_msgs
void
imu_msgs__msg__IMUDataArray__fini(imu_msgs__msg__IMUDataArray * msg);

/// Create msg/IMUDataArray message.
/**
 * It allocates the memory for the message, sets the memory to zero, and
 * calls
 * imu_msgs__msg__IMUDataArray__init().
 * \return The pointer to the initialized message if successful,
 * otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_imu_msgs
imu_msgs__msg__IMUDataArray *
imu_msgs__msg__IMUDataArray__create(void);

/// Destroy msg/IMUDataArray message.
/**
 * It calls
 * imu_msgs__msg__IMUDataArray__fini()
 * and frees the memory of the message.
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_imu_msgs
void
imu_msgs__msg__IMUDataArray__destroy(imu_msgs__msg__IMUDataArray * msg);

/// Check for msg/IMUDataArray message equality.
/**
 * \param[in] lhs The message on the left hand size of the equality operator.
 * \param[in] rhs The message on the right hand size of the equality operator.
 * \return true if messages are equal, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_imu_msgs
bool
imu_msgs__msg__IMUDataArray__are_equal(const imu_msgs__msg__IMUDataArray * lhs, const imu_msgs__msg__IMUDataArray * rhs);

/// Copy a msg/IMUDataArray message.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source message pointer.
 * \param[out] output The target message pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer is null
 *   or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_imu_msgs
bool
imu_msgs__msg__IMUDataArray__copy(
  const imu_msgs__msg__IMUDataArray * input,
  imu_msgs__msg__IMUDataArray * output);

/// Retrieve pointer to the hash of the description of this type.
ROSIDL_GENERATOR_C_PUBLIC_imu_msgs
const rosidl_type_hash_t *
imu_msgs__msg__IMUDataArray__get_type_hash(
  const rosidl_message_type_support_t * type_support);

/// Retrieve pointer to the description of this type.
ROSIDL_GENERATOR_C_PUBLIC_imu_msgs
const rosidl_runtime_c__type_description__TypeDescription *
imu_msgs__msg__IMUDataArray__get_type_description(
  const rosidl_message_type_support_t * type_support);

/// Retrieve pointer to the single raw source text that defined this type.
ROSIDL_GENERATOR_C_PUBLIC_imu_msgs
const rosidl_runtime_c__type_description__TypeSource *
imu_msgs__msg__IMUDataArray__get_individual_type_description_source(
  const rosidl_message_type_support_t * type_support);

/// Retrieve pointer to the recursive raw sources that defined the description of this type.
ROSIDL_GENERATOR_C_PUBLIC_imu_msgs
const rosidl_runtime_c__type_description__TypeSource__Sequence *
imu_msgs__msg__IMUDataArray__get_type_description_sources(
  const rosidl_message_type_support_t * type_support);

/// Initialize array of msg/IMUDataArray messages.
/**
 * It allocates the memory for the number of elements and calls
 * imu_msgs__msg__IMUDataArray__init()
 * for each element of the array.
 * \param[in,out] array The allocated array pointer.
 * \param[in] size The size / capacity of the array.
 * \return true if initialization was successful, otherwise false
 * If the array pointer is valid and the size is zero it is guaranteed
 # to return true.
 */
ROSIDL_GENERATOR_C_PUBLIC_imu_msgs
bool
imu_msgs__msg__IMUDataArray__Sequence__init(imu_msgs__msg__IMUDataArray__Sequence * array, size_t size);

/// Finalize array of msg/IMUDataArray messages.
/**
 * It calls
 * imu_msgs__msg__IMUDataArray__fini()
 * for each element of the array and frees the memory for the number of
 * elements.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_imu_msgs
void
imu_msgs__msg__IMUDataArray__Sequence__fini(imu_msgs__msg__IMUDataArray__Sequence * array);

/// Create array of msg/IMUDataArray messages.
/**
 * It allocates the memory for the array and calls
 * imu_msgs__msg__IMUDataArray__Sequence__init().
 * \param[in] size The size / capacity of the array.
 * \return The pointer to the initialized array if successful, otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_imu_msgs
imu_msgs__msg__IMUDataArray__Sequence *
imu_msgs__msg__IMUDataArray__Sequence__create(size_t size);

/// Destroy array of msg/IMUDataArray messages.
/**
 * It calls
 * imu_msgs__msg__IMUDataArray__Sequence__fini()
 * on the array,
 * and frees the memory of the array.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_imu_msgs
void
imu_msgs__msg__IMUDataArray__Sequence__destroy(imu_msgs__msg__IMUDataArray__Sequence * array);

/// Check for msg/IMUDataArray message array equality.
/**
 * \param[in] lhs The message array on the left hand size of the equality operator.
 * \param[in] rhs The message array on the right hand size of the equality operator.
 * \return true if message arrays are equal in size and content, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_imu_msgs
bool
imu_msgs__msg__IMUDataArray__Sequence__are_equal(const imu_msgs__msg__IMUDataArray__Sequence * lhs, const imu_msgs__msg__IMUDataArray__Sequence * rhs);

/// Copy an array of msg/IMUDataArray messages.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source array pointer.
 * \param[out] output The target array pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer
 *   is null or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_imu_msgs
bool
imu_msgs__msg__IMUDataArray__Sequence__copy(
  const imu_msgs__msg__IMUDataArray__Sequence * input,
  imu_msgs__msg__IMUDataArray__Sequence * output);

#ifdef __cplusplus
}
#endif

#endif  // IMU_MSGS__MSG__DETAIL__IMU_DATA_ARRAY__FUNCTIONS_H_
