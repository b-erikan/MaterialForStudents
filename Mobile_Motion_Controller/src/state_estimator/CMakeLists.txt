cmake_minimum_required(VERSION 3.8)
project(state_estimator)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# 1. Find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(nav_msgs REQUIRED)
find_package(tf2 REQUIRED)
find_package(tf2_ros REQUIRED)
find_package(tf2_geometry_msgs REQUIRED)
find_package(imu_msgs REQUIRED) # Ensure your custom message package is found

# 2. Find Eigen3 (Essential for Kalman Filter math)
find_package(Eigen3 REQUIRED)

# 3. Define the executables
add_executable(mecanum_odometry src/mecanum_odometry.cpp)
add_executable(Kalman_Filter src/Kalman_Filter.cpp)

# 4. Add include directories for Eigen
target_include_directories(Kalman_Filter PUBLIC 
  ${EIGEN3_INCLUDE_DIRS}
)

# 5. Link libraries for mecanum_odometry
ament_target_dependencies(mecanum_odometry
  rclcpp
  sensor_msgs
  nav_msgs
  tf2
  tf2_ros
  tf2_geometry_msgs
)

# 6. Link libraries for Kalman_Filter
# Note: Added imu_msgs here
ament_target_dependencies(Kalman_Filter
  rclcpp
  sensor_msgs
  nav_msgs
  tf2
  tf2_ros
  tf2_geometry_msgs
  imu_msgs
)

# 7. Install both executables
install(TARGETS
  mecanum_odometry
  Kalman_Filter
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()