// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from xsens_srvs:srv/StartRecording.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "xsens_srvs/srv/start_recording.hpp"


#ifndef XSENS_SRVS__SRV__DETAIL__START_RECORDING__TRAITS_HPP_
#define XSENS_SRVS__SRV__DETAIL__START_RECORDING__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "xsens_srvs/srv/detail/start_recording__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

namespace xsens_srvs
{

namespace srv
{

inline void to_flow_style_yaml(
  const StartRecording_Request & msg,
  std::ostream & out)
{
  out << "{";
  // member: id
  {
    out << "id: ";
    rosidl_generator_traits::value_to_yaml(msg.id, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const StartRecording_Request & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: id
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "id: ";
    rosidl_generator_traits::value_to_yaml(msg.id, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const StartRecording_Request & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace srv

}  // namespace xsens_srvs

namespace rosidl_generator_traits
{

[[deprecated("use xsens_srvs::srv::to_block_style_yaml() instead")]]
inline void to_yaml(
  const xsens_srvs::srv::StartRecording_Request & msg,
  std::ostream & out, size_t indentation = 0)
{
  xsens_srvs::srv::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use xsens_srvs::srv::to_yaml() instead")]]
inline std::string to_yaml(const xsens_srvs::srv::StartRecording_Request & msg)
{
  return xsens_srvs::srv::to_yaml(msg);
}

template<>
inline const char * data_type<xsens_srvs::srv::StartRecording_Request>()
{
  return "xsens_srvs::srv::StartRecording_Request";
}

template<>
inline const char * name<xsens_srvs::srv::StartRecording_Request>()
{
  return "xsens_srvs/srv/StartRecording_Request";
}

template<>
struct has_fixed_size<xsens_srvs::srv::StartRecording_Request>
  : std::integral_constant<bool, true> {};

template<>
struct has_bounded_size<xsens_srvs::srv::StartRecording_Request>
  : std::integral_constant<bool, true> {};

template<>
struct is_message<xsens_srvs::srv::StartRecording_Request>
  : std::true_type {};

}  // namespace rosidl_generator_traits

namespace xsens_srvs
{

namespace srv
{

inline void to_flow_style_yaml(
  const StartRecording_Response & msg,
  std::ostream & out)
{
  out << "{";
  // member: hardware_status
  {
    out << "hardware_status: ";
    rosidl_generator_traits::value_to_yaml(msg.hardware_status, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const StartRecording_Response & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: hardware_status
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "hardware_status: ";
    rosidl_generator_traits::value_to_yaml(msg.hardware_status, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const StartRecording_Response & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace srv

}  // namespace xsens_srvs

namespace rosidl_generator_traits
{

[[deprecated("use xsens_srvs::srv::to_block_style_yaml() instead")]]
inline void to_yaml(
  const xsens_srvs::srv::StartRecording_Response & msg,
  std::ostream & out, size_t indentation = 0)
{
  xsens_srvs::srv::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use xsens_srvs::srv::to_yaml() instead")]]
inline std::string to_yaml(const xsens_srvs::srv::StartRecording_Response & msg)
{
  return xsens_srvs::srv::to_yaml(msg);
}

template<>
inline const char * data_type<xsens_srvs::srv::StartRecording_Response>()
{
  return "xsens_srvs::srv::StartRecording_Response";
}

template<>
inline const char * name<xsens_srvs::srv::StartRecording_Response>()
{
  return "xsens_srvs/srv/StartRecording_Response";
}

template<>
struct has_fixed_size<xsens_srvs::srv::StartRecording_Response>
  : std::integral_constant<bool, true> {};

template<>
struct has_bounded_size<xsens_srvs::srv::StartRecording_Response>
  : std::integral_constant<bool, true> {};

template<>
struct is_message<xsens_srvs::srv::StartRecording_Response>
  : std::true_type {};

}  // namespace rosidl_generator_traits

// Include directives for member types
// Member 'info'
#include "service_msgs/msg/detail/service_event_info__traits.hpp"

namespace xsens_srvs
{

namespace srv
{

inline void to_flow_style_yaml(
  const StartRecording_Event & msg,
  std::ostream & out)
{
  out << "{";
  // member: info
  {
    out << "info: ";
    to_flow_style_yaml(msg.info, out);
    out << ", ";
  }

  // member: request
  {
    if (msg.request.size() == 0) {
      out << "request: []";
    } else {
      out << "request: [";
      size_t pending_items = msg.request.size();
      for (auto item : msg.request) {
        to_flow_style_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: response
  {
    if (msg.response.size() == 0) {
      out << "response: []";
    } else {
      out << "response: [";
      size_t pending_items = msg.response.size();
      for (auto item : msg.response) {
        to_flow_style_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const StartRecording_Event & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: info
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "info:\n";
    to_block_style_yaml(msg.info, out, indentation + 2);
  }

  // member: request
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.request.size() == 0) {
      out << "request: []\n";
    } else {
      out << "request:\n";
      for (auto item : msg.request) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "-\n";
        to_block_style_yaml(item, out, indentation + 2);
      }
    }
  }

  // member: response
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.response.size() == 0) {
      out << "response: []\n";
    } else {
      out << "response:\n";
      for (auto item : msg.response) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "-\n";
        to_block_style_yaml(item, out, indentation + 2);
      }
    }
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const StartRecording_Event & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace srv

}  // namespace xsens_srvs

namespace rosidl_generator_traits
{

[[deprecated("use xsens_srvs::srv::to_block_style_yaml() instead")]]
inline void to_yaml(
  const xsens_srvs::srv::StartRecording_Event & msg,
  std::ostream & out, size_t indentation = 0)
{
  xsens_srvs::srv::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use xsens_srvs::srv::to_yaml() instead")]]
inline std::string to_yaml(const xsens_srvs::srv::StartRecording_Event & msg)
{
  return xsens_srvs::srv::to_yaml(msg);
}

template<>
inline const char * data_type<xsens_srvs::srv::StartRecording_Event>()
{
  return "xsens_srvs::srv::StartRecording_Event";
}

template<>
inline const char * name<xsens_srvs::srv::StartRecording_Event>()
{
  return "xsens_srvs/srv/StartRecording_Event";
}

template<>
struct has_fixed_size<xsens_srvs::srv::StartRecording_Event>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<xsens_srvs::srv::StartRecording_Event>
  : std::integral_constant<bool, has_bounded_size<service_msgs::msg::ServiceEventInfo>::value && has_bounded_size<xsens_srvs::srv::StartRecording_Request>::value && has_bounded_size<xsens_srvs::srv::StartRecording_Response>::value> {};

template<>
struct is_message<xsens_srvs::srv::StartRecording_Event>
  : std::true_type {};

}  // namespace rosidl_generator_traits

namespace rosidl_generator_traits
{

template<>
inline const char * data_type<xsens_srvs::srv::StartRecording>()
{
  return "xsens_srvs::srv::StartRecording";
}

template<>
inline const char * name<xsens_srvs::srv::StartRecording>()
{
  return "xsens_srvs/srv/StartRecording";
}

template<>
struct has_fixed_size<xsens_srvs::srv::StartRecording>
  : std::integral_constant<
    bool,
    has_fixed_size<xsens_srvs::srv::StartRecording_Request>::value &&
    has_fixed_size<xsens_srvs::srv::StartRecording_Response>::value
  >
{
};

template<>
struct has_bounded_size<xsens_srvs::srv::StartRecording>
  : std::integral_constant<
    bool,
    has_bounded_size<xsens_srvs::srv::StartRecording_Request>::value &&
    has_bounded_size<xsens_srvs::srv::StartRecording_Response>::value
  >
{
};

template<>
struct is_service<xsens_srvs::srv::StartRecording>
  : std::true_type
{
};

template<>
struct is_service_request<xsens_srvs::srv::StartRecording_Request>
  : std::true_type
{
};

template<>
struct is_service_response<xsens_srvs::srv::StartRecording_Response>
  : std::true_type
{
};

}  // namespace rosidl_generator_traits

#endif  // XSENS_SRVS__SRV__DETAIL__START_RECORDING__TRAITS_HPP_
