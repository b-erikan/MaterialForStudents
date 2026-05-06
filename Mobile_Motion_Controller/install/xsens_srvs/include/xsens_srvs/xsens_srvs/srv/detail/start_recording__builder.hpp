// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from xsens_srvs:srv/StartRecording.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "xsens_srvs/srv/start_recording.hpp"


#ifndef XSENS_SRVS__SRV__DETAIL__START_RECORDING__BUILDER_HPP_
#define XSENS_SRVS__SRV__DETAIL__START_RECORDING__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "xsens_srvs/srv/detail/start_recording__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace xsens_srvs
{

namespace srv
{

namespace builder
{

class Init_StartRecording_Request_id
{
public:
  Init_StartRecording_Request_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  ::xsens_srvs::srv::StartRecording_Request id(::xsens_srvs::srv::StartRecording_Request::_id_type arg)
  {
    msg_.id = std::move(arg);
    return std::move(msg_);
  }

private:
  ::xsens_srvs::srv::StartRecording_Request msg_;
};

}  // namespace builder

}  // namespace srv

template<typename MessageType>
auto build();

template<>
inline
auto build<::xsens_srvs::srv::StartRecording_Request>()
{
  return xsens_srvs::srv::builder::Init_StartRecording_Request_id();
}

}  // namespace xsens_srvs


namespace xsens_srvs
{

namespace srv
{

namespace builder
{

class Init_StartRecording_Response_hardware_status
{
public:
  Init_StartRecording_Response_hardware_status()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  ::xsens_srvs::srv::StartRecording_Response hardware_status(::xsens_srvs::srv::StartRecording_Response::_hardware_status_type arg)
  {
    msg_.hardware_status = std::move(arg);
    return std::move(msg_);
  }

private:
  ::xsens_srvs::srv::StartRecording_Response msg_;
};

}  // namespace builder

}  // namespace srv

template<typename MessageType>
auto build();

template<>
inline
auto build<::xsens_srvs::srv::StartRecording_Response>()
{
  return xsens_srvs::srv::builder::Init_StartRecording_Response_hardware_status();
}

}  // namespace xsens_srvs


namespace xsens_srvs
{

namespace srv
{

namespace builder
{

class Init_StartRecording_Event_response
{
public:
  explicit Init_StartRecording_Event_response(::xsens_srvs::srv::StartRecording_Event & msg)
  : msg_(msg)
  {}
  ::xsens_srvs::srv::StartRecording_Event response(::xsens_srvs::srv::StartRecording_Event::_response_type arg)
  {
    msg_.response = std::move(arg);
    return std::move(msg_);
  }

private:
  ::xsens_srvs::srv::StartRecording_Event msg_;
};

class Init_StartRecording_Event_request
{
public:
  explicit Init_StartRecording_Event_request(::xsens_srvs::srv::StartRecording_Event & msg)
  : msg_(msg)
  {}
  Init_StartRecording_Event_response request(::xsens_srvs::srv::StartRecording_Event::_request_type arg)
  {
    msg_.request = std::move(arg);
    return Init_StartRecording_Event_response(msg_);
  }

private:
  ::xsens_srvs::srv::StartRecording_Event msg_;
};

class Init_StartRecording_Event_info
{
public:
  Init_StartRecording_Event_info()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_StartRecording_Event_request info(::xsens_srvs::srv::StartRecording_Event::_info_type arg)
  {
    msg_.info = std::move(arg);
    return Init_StartRecording_Event_request(msg_);
  }

private:
  ::xsens_srvs::srv::StartRecording_Event msg_;
};

}  // namespace builder

}  // namespace srv

template<typename MessageType>
auto build();

template<>
inline
auto build<::xsens_srvs::srv::StartRecording_Event>()
{
  return xsens_srvs::srv::builder::Init_StartRecording_Event_info();
}

}  // namespace xsens_srvs

#endif  // XSENS_SRVS__SRV__DETAIL__START_RECORDING__BUILDER_HPP_
