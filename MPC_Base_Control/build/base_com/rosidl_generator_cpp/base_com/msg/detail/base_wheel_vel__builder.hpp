// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from base_com:msg/BaseWheelVel.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "base_com/msg/base_wheel_vel.hpp"


#ifndef BASE_COM__MSG__DETAIL__BASE_WHEEL_VEL__BUILDER_HPP_
#define BASE_COM__MSG__DETAIL__BASE_WHEEL_VEL__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "base_com/msg/detail/base_wheel_vel__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace base_com
{

namespace msg
{

namespace builder
{

class Init_BaseWheelVel_w4
{
public:
  explicit Init_BaseWheelVel_w4(::base_com::msg::BaseWheelVel & msg)
  : msg_(msg)
  {}
  ::base_com::msg::BaseWheelVel w4(::base_com::msg::BaseWheelVel::_w4_type arg)
  {
    msg_.w4 = std::move(arg);
    return std::move(msg_);
  }

private:
  ::base_com::msg::BaseWheelVel msg_;
};

class Init_BaseWheelVel_w3
{
public:
  explicit Init_BaseWheelVel_w3(::base_com::msg::BaseWheelVel & msg)
  : msg_(msg)
  {}
  Init_BaseWheelVel_w4 w3(::base_com::msg::BaseWheelVel::_w3_type arg)
  {
    msg_.w3 = std::move(arg);
    return Init_BaseWheelVel_w4(msg_);
  }

private:
  ::base_com::msg::BaseWheelVel msg_;
};

class Init_BaseWheelVel_w2
{
public:
  explicit Init_BaseWheelVel_w2(::base_com::msg::BaseWheelVel & msg)
  : msg_(msg)
  {}
  Init_BaseWheelVel_w3 w2(::base_com::msg::BaseWheelVel::_w2_type arg)
  {
    msg_.w2 = std::move(arg);
    return Init_BaseWheelVel_w3(msg_);
  }

private:
  ::base_com::msg::BaseWheelVel msg_;
};

class Init_BaseWheelVel_w1
{
public:
  Init_BaseWheelVel_w1()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_BaseWheelVel_w2 w1(::base_com::msg::BaseWheelVel::_w1_type arg)
  {
    msg_.w1 = std::move(arg);
    return Init_BaseWheelVel_w2(msg_);
  }

private:
  ::base_com::msg::BaseWheelVel msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::base_com::msg::BaseWheelVel>()
{
  return base_com::msg::builder::Init_BaseWheelVel_w1();
}

}  // namespace base_com

#endif  // BASE_COM__MSG__DETAIL__BASE_WHEEL_VEL__BUILDER_HPP_
