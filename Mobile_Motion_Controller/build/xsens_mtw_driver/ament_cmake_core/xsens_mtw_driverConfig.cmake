# generated from ament/cmake/core/templates/nameConfig.cmake.in

# prevent multiple inclusion
if(_xsens_mtw_driver_CONFIG_INCLUDED)
  # ensure to keep the found flag the same
  if(NOT DEFINED xsens_mtw_driver_FOUND)
    # explicitly set it to FALSE, otherwise CMake will set it to TRUE
    set(xsens_mtw_driver_FOUND FALSE)
  elseif(NOT xsens_mtw_driver_FOUND)
    # use separate condition to avoid uninitialized variable warning
    set(xsens_mtw_driver_FOUND FALSE)
  endif()
  return()
endif()
set(_xsens_mtw_driver_CONFIG_INCLUDED TRUE)

# output package information
if(NOT xsens_mtw_driver_FIND_QUIETLY)
  message(STATUS "Found xsens_mtw_driver: 1.2.0 (${xsens_mtw_driver_DIR})")
endif()

# warn when using a deprecated package
if(NOT "" STREQUAL "")
  set(_msg "Package 'xsens_mtw_driver' is deprecated")
  # append custom deprecation text if available
  if(NOT "" STREQUAL "TRUE")
    set(_msg "${_msg} ()")
  endif()
  # optionally quiet the deprecation message
  if(NOT xsens_mtw_driver_DEPRECATED_QUIET)
    message(DEPRECATION "${_msg}")
  endif()
endif()

# flag package as ament-based to distinguish it after being find_package()-ed
set(xsens_mtw_driver_FOUND_AMENT_PACKAGE TRUE)

# include all config extra files
set(_extras "")
foreach(_extra ${_extras})
  include("${xsens_mtw_driver_DIR}/${_extra}")
endforeach()
