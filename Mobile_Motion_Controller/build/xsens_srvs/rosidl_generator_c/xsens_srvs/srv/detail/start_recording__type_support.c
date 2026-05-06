// generated from rosidl_generator_c/resource/idl__type_support.c.em
// with input from xsens_srvs:srv/StartRecording.idl
// generated code does not contain a copyright notice

#include <string.h>

#include "rosidl_typesupport_interface/macros.h"
#include "xsens_srvs/srv/detail/start_recording__type_support.h"
#include "xsens_srvs/srv/detail/start_recording__struct.h"
#include "xsens_srvs/srv/detail/start_recording__functions.h"

#ifdef __cplusplus
extern "C"
{
#endif


void *
ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_CREATE_EVENT_MESSAGE_SYMBOL_NAME(
  rosidl_typesupport_c,
  xsens_srvs,
  srv,
  StartRecording
)(
  const rosidl_service_introspection_info_t * info,
  rcutils_allocator_t * allocator,
  const void * request_message,
  const void * response_message)
{
  if (!allocator || !info) {
    return NULL;
  }
  xsens_srvs__srv__StartRecording_Event * event_msg = (xsens_srvs__srv__StartRecording_Event *)(allocator->allocate(sizeof(xsens_srvs__srv__StartRecording_Event), allocator->state));
  if (!xsens_srvs__srv__StartRecording_Event__init(event_msg)) {
    allocator->deallocate(event_msg, allocator->state);
    return NULL;
  }

  event_msg->info.event_type = info->event_type;
  event_msg->info.sequence_number = info->sequence_number;
  event_msg->info.stamp.sec = info->stamp_sec;
  event_msg->info.stamp.nanosec = info->stamp_nanosec;
  memcpy(event_msg->info.client_gid, info->client_gid, 16);
  if (request_message) {
    xsens_srvs__srv__StartRecording_Request__Sequence__init(
      &event_msg->request,
      1);
    if (!xsens_srvs__srv__StartRecording_Request__copy((const xsens_srvs__srv__StartRecording_Request *)(request_message), event_msg->request.data)) {
      allocator->deallocate(event_msg, allocator->state);
      return NULL;
    }
  }
  if (response_message) {
    xsens_srvs__srv__StartRecording_Response__Sequence__init(
      &event_msg->response,
      1);
    if (!xsens_srvs__srv__StartRecording_Response__copy((const xsens_srvs__srv__StartRecording_Response *)(response_message), event_msg->response.data)) {
      allocator->deallocate(event_msg, allocator->state);
      return NULL;
    }
  }
  return event_msg;
}

// Forward declare the get type support functions for this type.
bool
ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_DESTROY_EVENT_MESSAGE_SYMBOL_NAME(
  rosidl_typesupport_c,
  xsens_srvs,
  srv,
  StartRecording
)(
  void * event_msg,
  rcutils_allocator_t * allocator)
{
  if (!allocator) {
    return false;
  }
  if (NULL == event_msg) {
    return false;
  }
  xsens_srvs__srv__StartRecording_Event * _event_msg = (xsens_srvs__srv__StartRecording_Event *)(event_msg);

  xsens_srvs__srv__StartRecording_Event__fini((xsens_srvs__srv__StartRecording_Event *)(_event_msg));
  if (_event_msg->request.data) {
    allocator->deallocate(_event_msg->request.data, allocator->state);
  }
  if (_event_msg->response.data) {
    allocator->deallocate(_event_msg->response.data, allocator->state);
  }
  allocator->deallocate(_event_msg, allocator->state);
  return true;
}

#ifdef __cplusplus
}
#endif
