# generated from rosidl_cmake/cmake/rosidl_cmake_aggregate_target-extras.cmake.in

# Create a convenience aggregate target armbot_msgs::armbot_msgs
# that links all generated interface targets, so downstream packages can use
# a single modern CMake target name instead of ${armbot_msgs_TARGETS}.
if(armbot_msgs_TARGETS AND NOT TARGET armbot_msgs::armbot_msgs)
  add_library(armbot_msgs::armbot_msgs INTERFACE IMPORTED)
  set_target_properties(armbot_msgs::armbot_msgs PROPERTIES
    INTERFACE_LINK_LIBRARIES "${armbot_msgs_TARGETS}")
endif()
