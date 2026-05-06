// generated from rosidl_generator_c/resource/idl__functions.h.em
// with input from base_com:msg/BaseWheelVel.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "base_com/msg/base_wheel_vel.h"


#ifndef BASE_COM__MSG__DETAIL__BASE_WHEEL_VEL__FUNCTIONS_H_
#define BASE_COM__MSG__DETAIL__BASE_WHEEL_VEL__FUNCTIONS_H_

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
#include "base_com/msg/rosidl_generator_c__visibility_control.h"

#include "base_com/msg/detail/base_wheel_vel__struct.h"

/// Initialize msg/BaseWheelVel message.
/**
 * If the init function is called twice for the same message without
 * calling fini inbetween previously allocated memory will be leaked.
 * \param[in,out] msg The previously allocated message pointer.
 * Fields without a default value will not be initialized by this function.
 * You might want to call memset(msg, 0, sizeof(
 * base_com__msg__BaseWheelVel
 * )) before or use
 * base_com__msg__BaseWheelVel__create()
 * to allocate and initialize the message.
 * \return true if initialization was successful, otherwise false
 */
ROSIDL_GENERATOR_C_PUBLIC_base_com
bool
base_com__msg__BaseWheelVel__init(base_com__msg__BaseWheelVel * msg);

/// Finalize msg/BaseWheelVel message.
/**
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_base_com
void
base_com__msg__BaseWheelVel__fini(base_com__msg__BaseWheelVel * msg);

/// Create msg/BaseWheelVel message.
/**
 * It allocates the memory for the message, sets the memory to zero, and
 * calls
 * base_com__msg__BaseWheelVel__init().
 * \return The pointer to the initialized message if successful,
 * otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_base_com
base_com__msg__BaseWheelVel *
base_com__msg__BaseWheelVel__create(void);

/// Destroy msg/BaseWheelVel message.
/**
 * It calls
 * base_com__msg__BaseWheelVel__fini()
 * and frees the memory of the message.
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_base_com
void
base_com__msg__BaseWheelVel__destroy(base_com__msg__BaseWheelVel * msg);

/// Check for msg/BaseWheelVel message equality.
/**
 * \param[in] lhs The message on the left hand size of the equality operator.
 * \param[in] rhs The message on the right hand size of the equality operator.
 * \return true if messages are equal, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_base_com
bool
base_com__msg__BaseWheelVel__are_equal(const base_com__msg__BaseWheelVel * lhs, const base_com__msg__BaseWheelVel * rhs);

/// Copy a msg/BaseWheelVel message.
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
ROSIDL_GENERATOR_C_PUBLIC_base_com
bool
base_com__msg__BaseWheelVel__copy(
  const base_com__msg__BaseWheelVel * input,
  base_com__msg__BaseWheelVel * output);

/// Retrieve pointer to the hash of the description of this type.
ROSIDL_GENERATOR_C_PUBLIC_base_com
const rosidl_type_hash_t *
base_com__msg__BaseWheelVel__get_type_hash(
  const rosidl_message_type_support_t * type_support);

/// Retrieve pointer to the description of this type.
ROSIDL_GENERATOR_C_PUBLIC_base_com
const rosidl_runtime_c__type_description__TypeDescription *
base_com__msg__BaseWheelVel__get_type_description(
  const rosidl_message_type_support_t * type_support);

/// Retrieve pointer to the single raw source text that defined this type.
ROSIDL_GENERATOR_C_PUBLIC_base_com
const rosidl_runtime_c__type_description__TypeSource *
base_com__msg__BaseWheelVel__get_individual_type_description_source(
  const rosidl_message_type_support_t * type_support);

/// Retrieve pointer to the recursive raw sources that defined the description of this type.
ROSIDL_GENERATOR_C_PUBLIC_base_com
const rosidl_runtime_c__type_description__TypeSource__Sequence *
base_com__msg__BaseWheelVel__get_type_description_sources(
  const rosidl_message_type_support_t * type_support);

/// Initialize array of msg/BaseWheelVel messages.
/**
 * It allocates the memory for the number of elements and calls
 * base_com__msg__BaseWheelVel__init()
 * for each element of the array.
 * \param[in,out] array The allocated array pointer.
 * \param[in] size The size / capacity of the array.
 * \return true if initialization was successful, otherwise false
 * If the array pointer is valid and the size is zero it is guaranteed
 # to return true.
 */
ROSIDL_GENERATOR_C_PUBLIC_base_com
bool
base_com__msg__BaseWheelVel__Sequence__init(base_com__msg__BaseWheelVel__Sequence * array, size_t size);

/// Finalize array of msg/BaseWheelVel messages.
/**
 * It calls
 * base_com__msg__BaseWheelVel__fini()
 * for each element of the array and frees the memory for the number of
 * elements.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_base_com
void
base_com__msg__BaseWheelVel__Sequence__fini(base_com__msg__BaseWheelVel__Sequence * array);

/// Create array of msg/BaseWheelVel messages.
/**
 * It allocates the memory for the array and calls
 * base_com__msg__BaseWheelVel__Sequence__init().
 * \param[in] size The size / capacity of the array.
 * \return The pointer to the initialized array if successful, otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_base_com
base_com__msg__BaseWheelVel__Sequence *
base_com__msg__BaseWheelVel__Sequence__create(size_t size);

/// Destroy array of msg/BaseWheelVel messages.
/**
 * It calls
 * base_com__msg__BaseWheelVel__Sequence__fini()
 * on the array,
 * and frees the memory of the array.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_base_com
void
base_com__msg__BaseWheelVel__Sequence__destroy(base_com__msg__BaseWheelVel__Sequence * array);

/// Check for msg/BaseWheelVel message array equality.
/**
 * \param[in] lhs The message array on the left hand size of the equality operator.
 * \param[in] rhs The message array on the right hand size of the equality operator.
 * \return true if message arrays are equal in size and content, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_base_com
bool
base_com__msg__BaseWheelVel__Sequence__are_equal(const base_com__msg__BaseWheelVel__Sequence * lhs, const base_com__msg__BaseWheelVel__Sequence * rhs);

/// Copy an array of msg/BaseWheelVel messages.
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
ROSIDL_GENERATOR_C_PUBLIC_base_com
bool
base_com__msg__BaseWheelVel__Sequence__copy(
  const base_com__msg__BaseWheelVel__Sequence * input,
  base_com__msg__BaseWheelVel__Sequence * output);

#ifdef __cplusplus
}
#endif

#endif  // BASE_COM__MSG__DETAIL__BASE_WHEEL_VEL__FUNCTIONS_H_
