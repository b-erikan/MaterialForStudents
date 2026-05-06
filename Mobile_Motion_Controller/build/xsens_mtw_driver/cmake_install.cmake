# Install script for directory: /home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/src/xsens_mtw_driver_ros2/xsens_mtw_driver

# Set the install prefix
if(NOT DEFINED CMAKE_INSTALL_PREFIX)
  set(CMAKE_INSTALL_PREFIX "/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/install/xsens_mtw_driver")
endif()
string(REGEX REPLACE "/$" "" CMAKE_INSTALL_PREFIX "${CMAKE_INSTALL_PREFIX}")

# Set the install configuration name.
if(NOT DEFINED CMAKE_INSTALL_CONFIG_NAME)
  if(BUILD_TYPE)
    string(REGEX REPLACE "^[^A-Za-z0-9_]+" ""
           CMAKE_INSTALL_CONFIG_NAME "${BUILD_TYPE}")
  else()
    set(CMAKE_INSTALL_CONFIG_NAME "")
  endif()
  message(STATUS "Install configuration: \"${CMAKE_INSTALL_CONFIG_NAME}\"")
endif()

# Set the component getting installed.
if(NOT CMAKE_INSTALL_COMPONENT)
  if(COMPONENT)
    message(STATUS "Install component: \"${COMPONENT}\"")
    set(CMAKE_INSTALL_COMPONENT "${COMPONENT}")
  else()
    set(CMAKE_INSTALL_COMPONENT)
  endif()
endif()

# Install shared libraries without execute permission?
if(NOT DEFINED CMAKE_INSTALL_SO_NO_EXE)
  set(CMAKE_INSTALL_SO_NO_EXE "1")
endif()

# Is this installation the result of a crosscompile?
if(NOT DEFINED CMAKE_CROSSCOMPILING)
  set(CMAKE_CROSSCOMPILING "FALSE")
endif()

# Set default install directory permissions.
if(NOT DEFINED CMAKE_OBJDUMP)
  set(CMAKE_OBJDUMP "/usr/bin/objdump")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include" TYPE DIRECTORY FILES "/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/src/xsens_mtw_driver_ros2/xsens_mtw_driver/include/")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib" TYPE DIRECTORY FILES "/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/src/xsens_mtw_driver_ros2/xsens_mtw_driver/lib/")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/xsens_mtw_driver/launch" TYPE DIRECTORY FILES "/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/src/xsens_mtw_driver_ros2/xsens_mtw_driver/launch/")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/xsens_mtw_driver/config" TYPE DIRECTORY FILES "/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/src/xsens_mtw_driver_ros2/xsens_mtw_driver/config/")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/xsens_mtw_driver/xsens_mtw_manager" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/xsens_mtw_driver/xsens_mtw_manager")
    file(RPATH_CHECK
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/xsens_mtw_driver/xsens_mtw_manager"
         RPATH "")
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/xsens_mtw_driver" TYPE EXECUTABLE FILES "/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/build/xsens_mtw_driver/xsens_mtw_manager")
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/xsens_mtw_driver/xsens_mtw_manager" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/xsens_mtw_driver/xsens_mtw_manager")
    file(RPATH_CHANGE
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/xsens_mtw_driver/xsens_mtw_manager"
         OLD_RPATH "/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/src/xsens_mtw_driver_ros2/xsens_mtw_driver/lib:/opt/ros/jazzy/lib:/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/install/imu_msgs/lib:/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/install/xsens_srvs/lib:"
         NEW_RPATH "")
    if(CMAKE_INSTALL_DO_STRIP)
      execute_process(COMMAND "/usr/bin/strip" "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/xsens_mtw_driver/xsens_mtw_manager")
    endif()
  endif()
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  include("/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/build/xsens_mtw_driver/CMakeFiles/xsens_mtw_manager.dir/install-cxx-module-bmi-noconfig.cmake" OPTIONAL)
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/xsens_mtw_driver/xsens_mtw_visualization" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/xsens_mtw_driver/xsens_mtw_visualization")
    file(RPATH_CHECK
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/xsens_mtw_driver/xsens_mtw_visualization"
         RPATH "")
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/xsens_mtw_driver" TYPE EXECUTABLE FILES "/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/build/xsens_mtw_driver/xsens_mtw_visualization")
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/xsens_mtw_driver/xsens_mtw_visualization" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/xsens_mtw_driver/xsens_mtw_visualization")
    file(RPATH_CHANGE
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/xsens_mtw_driver/xsens_mtw_visualization"
         OLD_RPATH "/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/src/xsens_mtw_driver_ros2/xsens_mtw_driver/lib:/opt/ros/jazzy/lib:/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/install/imu_msgs/lib:/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/install/xsens_srvs/lib:"
         NEW_RPATH "")
    if(CMAKE_INSTALL_DO_STRIP)
      execute_process(COMMAND "/usr/bin/strip" "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/xsens_mtw_driver/xsens_mtw_visualization")
    endif()
  endif()
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  include("/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/build/xsens_mtw_driver/CMakeFiles/xsens_mtw_visualization.dir/install-cxx-module-bmi-noconfig.cmake" OPTIONAL)
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/xsens_mtw_driver/IMU_manager" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/xsens_mtw_driver/IMU_manager")
    file(RPATH_CHECK
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/xsens_mtw_driver/IMU_manager"
         RPATH "")
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/xsens_mtw_driver" TYPE EXECUTABLE FILES "/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/build/xsens_mtw_driver/IMU_manager")
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/xsens_mtw_driver/IMU_manager" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/xsens_mtw_driver/IMU_manager")
    file(RPATH_CHANGE
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/xsens_mtw_driver/IMU_manager"
         OLD_RPATH "/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/src/xsens_mtw_driver_ros2/xsens_mtw_driver/lib:/opt/ros/jazzy/lib:/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/install/imu_msgs/lib:/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/install/xsens_srvs/lib:"
         NEW_RPATH "")
    if(CMAKE_INSTALL_DO_STRIP)
      execute_process(COMMAND "/usr/bin/strip" "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/xsens_mtw_driver/IMU_manager")
    endif()
  endif()
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  include("/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/build/xsens_mtw_driver/CMakeFiles/IMU_manager.dir/install-cxx-module-bmi-noconfig.cmake" OPTIONAL)
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/ament_index/resource_index/package_run_dependencies" TYPE FILE FILES "/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/build/xsens_mtw_driver/ament_cmake_index/share/ament_index/resource_index/package_run_dependencies/xsens_mtw_driver")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/ament_index/resource_index/parent_prefix_path" TYPE FILE FILES "/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/build/xsens_mtw_driver/ament_cmake_index/share/ament_index/resource_index/parent_prefix_path/xsens_mtw_driver")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/xsens_mtw_driver/environment" TYPE FILE FILES "/opt/ros/jazzy/share/ament_cmake_core/cmake/environment_hooks/environment/ament_prefix_path.sh")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/xsens_mtw_driver/environment" TYPE FILE FILES "/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/build/xsens_mtw_driver/ament_cmake_environment_hooks/ament_prefix_path.dsv")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/xsens_mtw_driver/environment" TYPE FILE FILES "/opt/ros/jazzy/share/ament_cmake_core/cmake/environment_hooks/environment/path.sh")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/xsens_mtw_driver/environment" TYPE FILE FILES "/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/build/xsens_mtw_driver/ament_cmake_environment_hooks/path.dsv")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/xsens_mtw_driver" TYPE FILE FILES "/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/build/xsens_mtw_driver/ament_cmake_environment_hooks/local_setup.bash")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/xsens_mtw_driver" TYPE FILE FILES "/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/build/xsens_mtw_driver/ament_cmake_environment_hooks/local_setup.sh")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/xsens_mtw_driver" TYPE FILE FILES "/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/build/xsens_mtw_driver/ament_cmake_environment_hooks/local_setup.zsh")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/xsens_mtw_driver" TYPE FILE FILES "/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/build/xsens_mtw_driver/ament_cmake_environment_hooks/local_setup.dsv")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/xsens_mtw_driver" TYPE FILE FILES "/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/build/xsens_mtw_driver/ament_cmake_environment_hooks/package.dsv")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/ament_index/resource_index/packages" TYPE FILE FILES "/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/build/xsens_mtw_driver/ament_cmake_index/share/ament_index/resource_index/packages/xsens_mtw_driver")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/xsens_mtw_driver/cmake" TYPE FILE FILES
    "/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/build/xsens_mtw_driver/ament_cmake_core/xsens_mtw_driverConfig.cmake"
    "/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/build/xsens_mtw_driver/ament_cmake_core/xsens_mtw_driverConfig-version.cmake"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/xsens_mtw_driver" TYPE FILE FILES "/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/src/xsens_mtw_driver_ros2/xsens_mtw_driver/package.xml")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for each subdirectory.
  include("/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/build/xsens_mtw_driver/gtest/cmake_install.cmake")

endif()

if(CMAKE_INSTALL_COMPONENT)
  set(CMAKE_INSTALL_MANIFEST "install_manifest_${CMAKE_INSTALL_COMPONENT}.txt")
else()
  set(CMAKE_INSTALL_MANIFEST "install_manifest.txt")
endif()

string(REPLACE ";" "\n" CMAKE_INSTALL_MANIFEST_CONTENT
       "${CMAKE_INSTALL_MANIFEST_FILES}")
file(WRITE "/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/build/xsens_mtw_driver/${CMAKE_INSTALL_MANIFEST}"
     "${CMAKE_INSTALL_MANIFEST_CONTENT}")
