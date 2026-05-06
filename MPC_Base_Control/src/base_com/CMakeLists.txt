cmake_minimum_required(VERSION 3.8)
project(base_com)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(rosidl_default_generators REQUIRED)

# Generate messages
rosidl_generate_interfaces(${PROJECT_NAME}
  "msg/BaseWheelVel.msg"
)

add_executable(start_com
  src/start_com.cpp
)

ament_target_dependencies(start_com
  rclcpp
  sensor_msgs
)

rosidl_get_typesupport_target(cpp_typesupport_target
  ${PROJECT_NAME} rosidl_typesupport_cpp)

target_link_libraries(start_com
  "${cpp_typesupport_target}"
)

install(TARGETS start_com
  DESTINATION lib/${PROJECT_NAME}
)

install(PROGRAMS
  scripts/base_keyboard_control.py
  DESTINATION lib/${PROJECT_NAME}
)


install(DIRECTORY launch
  DESTINATION share/${PROJECT_NAME}
)

ament_package()