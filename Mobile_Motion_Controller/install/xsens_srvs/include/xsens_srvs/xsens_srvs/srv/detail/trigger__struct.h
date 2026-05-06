// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from xsens_srvs:srv/Trigger.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "xsens_srvs/srv/trigger.h"


#ifndef XSENS_SRVS__SRV__DETAIL__TRIGGER__STRUCT_H_
#define XSENS_SRVS__SRV__DETAIL__TRIGGER__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Struct defined in srv/Trigger in the package xsens_srvs.
typedef struct xsens_srvs__srv__Trigger_Request
{
  uint8_t structure_needs_at_least_one_member;
} xsens_srvs__srv__Trigger_Request;

// Struct for a sequence of xsens_srvs__srv__Trigger_Request.
typedef struct xsens_srvs__srv__Trigger_Request__Sequence
{
  xsens_srvs__srv__Trigger_Request * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} xsens_srvs__srv__Trigger_Request__Sequence;

// Constants defined in the message

/// Struct defined in srv/Trigger in the package xsens_srvs.
typedef struct xsens_srvs__srv__Trigger_Response
{
  int8_t hardware_status;
} xsens_srvs__srv__Trigger_Response;

// Struct for a sequence of xsens_srvs__srv__Trigger_Response.
typedef struct xsens_srvs__srv__Trigger_Response__Sequence
{
  xsens_srvs__srv__Trigger_Response * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} xsens_srvs__srv__Trigger_Response__Sequence;

// Constants defined in the message

// Include directives for member types
// Member 'info'
#include "service_msgs/msg/detail/service_event_info__struct.h"

// constants for array fields with an upper bound
// request
enum
{
  xsens_srvs__srv__Trigger_Event__request__MAX_SIZE = 1
};
// response
enum
{
  xsens_srvs__srv__Trigger_Event__response__MAX_SIZE = 1
};

/// Struct defined in srv/Trigger in the package xsens_srvs.
typedef struct xsens_srvs__srv__Trigger_Event
{
  service_msgs__msg__ServiceEventInfo info;
  xsens_srvs__srv__Trigger_Request__Sequence request;
  xsens_srvs__srv__Trigger_Response__Sequence response;
} xsens_srvs__srv__Trigger_Event;

// Struct for a sequence of xsens_srvs__srv__Trigger_Event.
typedef struct xsens_srvs__srv__Trigger_Event__Sequence
{
  xsens_srvs__srv__Trigger_Event * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} xsens_srvs__srv__Trigger_Event__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // XSENS_SRVS__SRV__DETAIL__TRIGGER__STRUCT_H_
