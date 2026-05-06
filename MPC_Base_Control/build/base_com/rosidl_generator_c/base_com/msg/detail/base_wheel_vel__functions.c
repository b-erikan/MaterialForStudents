// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from base_com:msg/BaseWheelVel.idl
// generated code does not contain a copyright notice
#include "base_com/msg/detail/base_wheel_vel__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


bool
base_com__msg__BaseWheelVel__init(base_com__msg__BaseWheelVel * msg)
{
  if (!msg) {
    return false;
  }
  // w1
  // w2
  // w3
  // w4
  return true;
}

void
base_com__msg__BaseWheelVel__fini(base_com__msg__BaseWheelVel * msg)
{
  if (!msg) {
    return;
  }
  // w1
  // w2
  // w3
  // w4
}

bool
base_com__msg__BaseWheelVel__are_equal(const base_com__msg__BaseWheelVel * lhs, const base_com__msg__BaseWheelVel * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // w1
  if (lhs->w1 != rhs->w1) {
    return false;
  }
  // w2
  if (lhs->w2 != rhs->w2) {
    return false;
  }
  // w3
  if (lhs->w3 != rhs->w3) {
    return false;
  }
  // w4
  if (lhs->w4 != rhs->w4) {
    return false;
  }
  return true;
}

bool
base_com__msg__BaseWheelVel__copy(
  const base_com__msg__BaseWheelVel * input,
  base_com__msg__BaseWheelVel * output)
{
  if (!input || !output) {
    return false;
  }
  // w1
  output->w1 = input->w1;
  // w2
  output->w2 = input->w2;
  // w3
  output->w3 = input->w3;
  // w4
  output->w4 = input->w4;
  return true;
}

base_com__msg__BaseWheelVel *
base_com__msg__BaseWheelVel__create(void)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  base_com__msg__BaseWheelVel * msg = (base_com__msg__BaseWheelVel *)allocator.allocate(sizeof(base_com__msg__BaseWheelVel), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(base_com__msg__BaseWheelVel));
  bool success = base_com__msg__BaseWheelVel__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
base_com__msg__BaseWheelVel__destroy(base_com__msg__BaseWheelVel * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    base_com__msg__BaseWheelVel__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
base_com__msg__BaseWheelVel__Sequence__init(base_com__msg__BaseWheelVel__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  base_com__msg__BaseWheelVel * data = NULL;

  if (size) {
    data = (base_com__msg__BaseWheelVel *)allocator.zero_allocate(size, sizeof(base_com__msg__BaseWheelVel), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = base_com__msg__BaseWheelVel__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        base_com__msg__BaseWheelVel__fini(&data[i - 1]);
      }
      allocator.deallocate(data, allocator.state);
      return false;
    }
  }
  array->data = data;
  array->size = size;
  array->capacity = size;
  return true;
}

void
base_com__msg__BaseWheelVel__Sequence__fini(base_com__msg__BaseWheelVel__Sequence * array)
{
  if (!array) {
    return;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();

  if (array->data) {
    // ensure that data and capacity values are consistent
    assert(array->capacity > 0);
    // finalize all array elements
    for (size_t i = 0; i < array->capacity; ++i) {
      base_com__msg__BaseWheelVel__fini(&array->data[i]);
    }
    allocator.deallocate(array->data, allocator.state);
    array->data = NULL;
    array->size = 0;
    array->capacity = 0;
  } else {
    // ensure that data, size, and capacity values are consistent
    assert(0 == array->size);
    assert(0 == array->capacity);
  }
}

base_com__msg__BaseWheelVel__Sequence *
base_com__msg__BaseWheelVel__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  base_com__msg__BaseWheelVel__Sequence * array = (base_com__msg__BaseWheelVel__Sequence *)allocator.allocate(sizeof(base_com__msg__BaseWheelVel__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = base_com__msg__BaseWheelVel__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
base_com__msg__BaseWheelVel__Sequence__destroy(base_com__msg__BaseWheelVel__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    base_com__msg__BaseWheelVel__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
base_com__msg__BaseWheelVel__Sequence__are_equal(const base_com__msg__BaseWheelVel__Sequence * lhs, const base_com__msg__BaseWheelVel__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!base_com__msg__BaseWheelVel__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
base_com__msg__BaseWheelVel__Sequence__copy(
  const base_com__msg__BaseWheelVel__Sequence * input,
  base_com__msg__BaseWheelVel__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(base_com__msg__BaseWheelVel);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    base_com__msg__BaseWheelVel * data =
      (base_com__msg__BaseWheelVel *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!base_com__msg__BaseWheelVel__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          base_com__msg__BaseWheelVel__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!base_com__msg__BaseWheelVel__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
