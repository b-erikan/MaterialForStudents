// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from xsens_srvs:srv/StartRecording.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "xsens_srvs/srv/start_recording.hpp"


#ifndef XSENS_SRVS__SRV__DETAIL__START_RECORDING__STRUCT_HPP_
#define XSENS_SRVS__SRV__DETAIL__START_RECORDING__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__xsens_srvs__srv__StartRecording_Request __attribute__((deprecated))
#else
# define DEPRECATED__xsens_srvs__srv__StartRecording_Request __declspec(deprecated)
#endif

namespace xsens_srvs
{

namespace srv
{

// message struct
template<class ContainerAllocator>
struct StartRecording_Request_
{
  using Type = StartRecording_Request_<ContainerAllocator>;

  explicit StartRecording_Request_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->id = 0ll;
    }
  }

  explicit StartRecording_Request_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->id = 0ll;
    }
  }

  // field types and members
  using _id_type =
    int64_t;
  _id_type id;

  // setters for named parameter idiom
  Type & set__id(
    const int64_t & _arg)
  {
    this->id = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    xsens_srvs::srv::StartRecording_Request_<ContainerAllocator> *;
  using ConstRawPtr =
    const xsens_srvs::srv::StartRecording_Request_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<xsens_srvs::srv::StartRecording_Request_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<xsens_srvs::srv::StartRecording_Request_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      xsens_srvs::srv::StartRecording_Request_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<xsens_srvs::srv::StartRecording_Request_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      xsens_srvs::srv::StartRecording_Request_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<xsens_srvs::srv::StartRecording_Request_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<xsens_srvs::srv::StartRecording_Request_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<xsens_srvs::srv::StartRecording_Request_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__xsens_srvs__srv__StartRecording_Request
    std::shared_ptr<xsens_srvs::srv::StartRecording_Request_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__xsens_srvs__srv__StartRecording_Request
    std::shared_ptr<xsens_srvs::srv::StartRecording_Request_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const StartRecording_Request_ & other) const
  {
    if (this->id != other.id) {
      return false;
    }
    return true;
  }
  bool operator!=(const StartRecording_Request_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct StartRecording_Request_

// alias to use template instance with default allocator
using StartRecording_Request =
  xsens_srvs::srv::StartRecording_Request_<std::allocator<void>>;

// constant definitions

}  // namespace srv

}  // namespace xsens_srvs


#ifndef _WIN32
# define DEPRECATED__xsens_srvs__srv__StartRecording_Response __attribute__((deprecated))
#else
# define DEPRECATED__xsens_srvs__srv__StartRecording_Response __declspec(deprecated)
#endif

namespace xsens_srvs
{

namespace srv
{

// message struct
template<class ContainerAllocator>
struct StartRecording_Response_
{
  using Type = StartRecording_Response_<ContainerAllocator>;

  explicit StartRecording_Response_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->hardware_status = 0;
    }
  }

  explicit StartRecording_Response_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->hardware_status = 0;
    }
  }

  // field types and members
  using _hardware_status_type =
    int8_t;
  _hardware_status_type hardware_status;

  // setters for named parameter idiom
  Type & set__hardware_status(
    const int8_t & _arg)
  {
    this->hardware_status = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    xsens_srvs::srv::StartRecording_Response_<ContainerAllocator> *;
  using ConstRawPtr =
    const xsens_srvs::srv::StartRecording_Response_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<xsens_srvs::srv::StartRecording_Response_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<xsens_srvs::srv::StartRecording_Response_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      xsens_srvs::srv::StartRecording_Response_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<xsens_srvs::srv::StartRecording_Response_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      xsens_srvs::srv::StartRecording_Response_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<xsens_srvs::srv::StartRecording_Response_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<xsens_srvs::srv::StartRecording_Response_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<xsens_srvs::srv::StartRecording_Response_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__xsens_srvs__srv__StartRecording_Response
    std::shared_ptr<xsens_srvs::srv::StartRecording_Response_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__xsens_srvs__srv__StartRecording_Response
    std::shared_ptr<xsens_srvs::srv::StartRecording_Response_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const StartRecording_Response_ & other) const
  {
    if (this->hardware_status != other.hardware_status) {
      return false;
    }
    return true;
  }
  bool operator!=(const StartRecording_Response_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct StartRecording_Response_

// alias to use template instance with default allocator
using StartRecording_Response =
  xsens_srvs::srv::StartRecording_Response_<std::allocator<void>>;

// constant definitions

}  // namespace srv

}  // namespace xsens_srvs


// Include directives for member types
// Member 'info'
#include "service_msgs/msg/detail/service_event_info__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__xsens_srvs__srv__StartRecording_Event __attribute__((deprecated))
#else
# define DEPRECATED__xsens_srvs__srv__StartRecording_Event __declspec(deprecated)
#endif

namespace xsens_srvs
{

namespace srv
{

// message struct
template<class ContainerAllocator>
struct StartRecording_Event_
{
  using Type = StartRecording_Event_<ContainerAllocator>;

  explicit StartRecording_Event_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : info(_init)
  {
    (void)_init;
  }

  explicit StartRecording_Event_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : info(_alloc, _init)
  {
    (void)_init;
  }

  // field types and members
  using _info_type =
    service_msgs::msg::ServiceEventInfo_<ContainerAllocator>;
  _info_type info;
  using _request_type =
    rosidl_runtime_cpp::BoundedVector<xsens_srvs::srv::StartRecording_Request_<ContainerAllocator>, 1, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<xsens_srvs::srv::StartRecording_Request_<ContainerAllocator>>>;
  _request_type request;
  using _response_type =
    rosidl_runtime_cpp::BoundedVector<xsens_srvs::srv::StartRecording_Response_<ContainerAllocator>, 1, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<xsens_srvs::srv::StartRecording_Response_<ContainerAllocator>>>;
  _response_type response;

  // setters for named parameter idiom
  Type & set__info(
    const service_msgs::msg::ServiceEventInfo_<ContainerAllocator> & _arg)
  {
    this->info = _arg;
    return *this;
  }
  Type & set__request(
    const rosidl_runtime_cpp::BoundedVector<xsens_srvs::srv::StartRecording_Request_<ContainerAllocator>, 1, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<xsens_srvs::srv::StartRecording_Request_<ContainerAllocator>>> & _arg)
  {
    this->request = _arg;
    return *this;
  }
  Type & set__response(
    const rosidl_runtime_cpp::BoundedVector<xsens_srvs::srv::StartRecording_Response_<ContainerAllocator>, 1, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<xsens_srvs::srv::StartRecording_Response_<ContainerAllocator>>> & _arg)
  {
    this->response = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    xsens_srvs::srv::StartRecording_Event_<ContainerAllocator> *;
  using ConstRawPtr =
    const xsens_srvs::srv::StartRecording_Event_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<xsens_srvs::srv::StartRecording_Event_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<xsens_srvs::srv::StartRecording_Event_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      xsens_srvs::srv::StartRecording_Event_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<xsens_srvs::srv::StartRecording_Event_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      xsens_srvs::srv::StartRecording_Event_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<xsens_srvs::srv::StartRecording_Event_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<xsens_srvs::srv::StartRecording_Event_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<xsens_srvs::srv::StartRecording_Event_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__xsens_srvs__srv__StartRecording_Event
    std::shared_ptr<xsens_srvs::srv::StartRecording_Event_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__xsens_srvs__srv__StartRecording_Event
    std::shared_ptr<xsens_srvs::srv::StartRecording_Event_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const StartRecording_Event_ & other) const
  {
    if (this->info != other.info) {
      return false;
    }
    if (this->request != other.request) {
      return false;
    }
    if (this->response != other.response) {
      return false;
    }
    return true;
  }
  bool operator!=(const StartRecording_Event_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct StartRecording_Event_

// alias to use template instance with default allocator
using StartRecording_Event =
  xsens_srvs::srv::StartRecording_Event_<std::allocator<void>>;

// constant definitions

}  // namespace srv

}  // namespace xsens_srvs

namespace xsens_srvs
{

namespace srv
{

struct StartRecording
{
  using Request = xsens_srvs::srv::StartRecording_Request;
  using Response = xsens_srvs::srv::StartRecording_Response;
  using Event = xsens_srvs::srv::StartRecording_Event;
};

}  // namespace srv

}  // namespace xsens_srvs

#endif  // XSENS_SRVS__SRV__DETAIL__START_RECORDING__STRUCT_HPP_
