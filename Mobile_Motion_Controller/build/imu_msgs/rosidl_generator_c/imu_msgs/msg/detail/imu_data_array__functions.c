// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from imu_msgs:msg/IMUDataArray.idl
// generated code does not contain a copyright notice
#include "imu_msgs/msg/detail/imu_data_array__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `imu_data`
#include "imu_msgs/msg/detail/imu_data__functions.h"

bool
imu_msgs__msg__IMUDataArray__init(imu_msgs__msg__IMUDataArray * msg)
{
  if (!msg) {
    return false;
  }
  // timestamp
  // imu_data
  if (!imu_msgs__msg__IMUData__Sequence__init(&msg->imu_data, 0)) {
    imu_msgs__msg__IMUDataArray__fini(msg);
    return false;
  }
  return true;
}

void
imu_msgs__msg__IMUDataArray__fini(imu_msgs__msg__IMUDataArray * msg)
{
  if (!msg) {
    return;
  }
  // timestamp
  // imu_data
  imu_msgs__msg__IMUData__Sequence__fini(&msg->imu_data);
}

bool
imu_msgs__msg__IMUDataArray__are_equal(const imu_msgs__msg__IMUDataArray * lhs, const imu_msgs__msg__IMUDataArray * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // timestamp
  if (lhs->timestamp != rhs->timestamp) {
    return false;
  }
  // imu_data
  if (!imu_msgs__msg__IMUData__Sequence__are_equal(
      &(lhs->imu_data), &(rhs->imu_data)))
  {
    return false;
  }
  return true;
}

bool
imu_msgs__msg__IMUDataArray__copy(
  const imu_msgs__msg__IMUDataArray * input,
  imu_msgs__msg__IMUDataArray * output)
{
  if (!input || !output) {
    return false;
  }
  // timestamp
  output->timestamp = input->timestamp;
  // imu_data
  if (!imu_msgs__msg__IMUData__Sequence__copy(
      &(input->imu_data), &(output->imu_data)))
  {
    return false;
  }
  return true;
}

imu_msgs__msg__IMUDataArray *
imu_msgs__msg__IMUDataArray__create(void)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  imu_msgs__msg__IMUDataArray * msg = (imu_msgs__msg__IMUDataArray *)allocator.allocate(sizeof(imu_msgs__msg__IMUDataArray), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(imu_msgs__msg__IMUDataArray));
  bool success = imu_msgs__msg__IMUDataArray__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
imu_msgs__msg__IMUDataArray__destroy(imu_msgs__msg__IMUDataArray * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    imu_msgs__msg__IMUDataArray__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
imu_msgs__msg__IMUDataArray__Sequence__init(imu_msgs__msg__IMUDataArray__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  imu_msgs__msg__IMUDataArray * data = NULL;

  if (size) {
    data = (imu_msgs__msg__IMUDataArray *)allocator.zero_allocate(size, sizeof(imu_msgs__msg__IMUDataArray), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = imu_msgs__msg__IMUDataArray__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        imu_msgs__msg__IMUDataArray__fini(&data[i - 1]);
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
imu_msgs__msg__IMUDataArray__Sequence__fini(imu_msgs__msg__IMUDataArray__Sequence * array)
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
      imu_msgs__msg__IMUDataArray__fini(&array->data[i]);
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

imu_msgs__msg__IMUDataArray__Sequence *
imu_msgs__msg__IMUDataArray__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  imu_msgs__msg__IMUDataArray__Sequence * array = (imu_msgs__msg__IMUDataArray__Sequence *)allocator.allocate(sizeof(imu_msgs__msg__IMUDataArray__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = imu_msgs__msg__IMUDataArray__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
imu_msgs__msg__IMUDataArray__Sequence__destroy(imu_msgs__msg__IMUDataArray__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    imu_msgs__msg__IMUDataArray__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
imu_msgs__msg__IMUDataArray__Sequence__are_equal(const imu_msgs__msg__IMUDataArray__Sequence * lhs, const imu_msgs__msg__IMUDataArray__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!imu_msgs__msg__IMUDataArray__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
imu_msgs__msg__IMUDataArray__Sequence__copy(
  const imu_msgs__msg__IMUDataArray__Sequence * input,
  imu_msgs__msg__IMUDataArray__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(imu_msgs__msg__IMUDataArray);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    imu_msgs__msg__IMUDataArray * data =
      (imu_msgs__msg__IMUDataArray *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!imu_msgs__msg__IMUDataArray__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          imu_msgs__msg__IMUDataArray__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!imu_msgs__msg__IMUDataArray__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
