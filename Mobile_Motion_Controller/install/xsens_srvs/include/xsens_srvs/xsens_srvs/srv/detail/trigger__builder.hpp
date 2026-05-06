// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from xsens_srvs:srv/Trigger.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "xsens_srvs/srv/trigger.hpp"


#ifndef XSENS_SRVS__SRV__DETAIL__TRIGGER__BUILDER_HPP_
#define XSENS_SRVS__SRV__DETAIL__TRIGGER__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "xsens_srvs/srv/detail/trigger__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace xsens_srvs
{

namespace srv
{


}  // namespace srv

template<typename MessageType>
auto build();

template<>
inline
auto build<::xsens_srvs::srv::Trigger_Request>()
{
  return ::xsens_srvs::srv::Trigger_Request(rosidl_runtime_cpp::MessageInitialization::ZERO);
}

}  // namespace xsens_srvs


namespace xsens_srvs
{

namespace srv
{

namespace builder
{

class Init_Trigger_Response_hardware_status
{
public:
  Init_Trigger_Response_hardware_status()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  ::xsens_srvs::srv::Trigger_Response hardware_status(::xsens_srvs::srv::Trigger_Response::_hardware_status_type arg)
  {
    msg_.hardware_status = std::move(arg);
    return std::move(msg_);
  }

private:
  ::xsens_srvs::srv::Trigger_Response msg_;
};

}  // namespace builder

}  // namespace srv

template<typename MessageType>
auto build();

template<>
inline
auto build<::xsens_srvs::srv::Trigger_Response>()
{
  return xsens_srvs::srv::builder::Init_Trigger_Response_hardware_status();
}

}  // namespace xsens_srvs


namespace xsens_srvs
{

namespace srv
{

namespace builder
{

class Init_Trigger_Event_response
{
public:
  explicit Init_Trigger_Event_response(::xsens_srvs::srv::Trigger_Event & msg)
  : msg_(msg)
  {}
  ::xsens_srvs::srv::Trigger_Event response(::xsens_srvs::srv::Trigger_Event::_response_type arg)
  {
    msg_.response = std::move(arg);
    return std::move(msg_);
  }

private:
  ::xsens_srvs::srv::Trigger_Event msg_;
};

class Init_Trigger_Event_request
{
public:
  explicit Init_Trigger_Event_request(::xsens_srvs::srv::Trigger_Event & msg)
  : msg_(msg)
  {}
  Init_Trigger_Event_response request(::xsens_srvs::srv::Trigger_Event::_request_type arg)
  {
    msg_.request = std::move(arg);
    return Init_Trigger_Event_response(msg_);
  }

private:
  ::xsens_srvs::srv::Trigger_Event msg_;
};

class Init_Trigger_Event_info
{
public:
  Init_Trigger_Event_info()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_Trigger_Event_request info(::xsens_srvs::srv::Trigger_Event::_info_type arg)
  {
    msg_.info = std::move(arg);
    return Init_Trigger_Event_request(msg_);
  }

private:
  ::xsens_srvs::srv::Trigger_Event msg_;
};

}  // namespace builder

}  // namespace srv

template<typename MessageType>
auto build();

template<>
inline
auto build<::xsens_srvs::srv::Trigger_Event>()
{
  return xsens_srvs::srv::builder::Init_Trigger_Event_info();
}

}  // namespace xsens_srvs

#endif  // XSENS_SRVS__SRV__DETAIL__TRIGGER__BUILDER_HPP_
