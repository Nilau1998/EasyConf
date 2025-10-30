cmake_minimum_required(VERSION 3.28)

project(easyconf VERSION 1.0.0 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 23)

find_package(rclcpp REQUIRED)
find_package(ament_cmake REQUIRED)
find_package(ament_index_cpp REQUIRED)
find_package(Eigen3 REQUIRED)

# Create separate dependency libraries for better granularity
add_library(core_dependencies INTERFACE)
ament_target_dependencies(core_dependencies INTERFACE
  rclcpp
  ament_cmake
  ament_index_cpp
  Eigen3
)

add_subdirectory(src)

# Keep as INTERFACE but make it properly exportable
add_library(easyconf INTERFACE)

target_link_libraries(easyconf INTERFACE
  easyconf_lib
)

# Install the actual library (easyconf_lib) and the interface
install(TARGETS easyconf_lib easyconf core_dependencies
  EXPORT export_${PROJECT_NAME}
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION bin
)

# Install headers
install(DIRECTORY src/
  DESTINATION include/${PROJECT_NAME}
  FILES_MATCHING PATTERN "*.h" PATTERN "*.hpp"
)

# Export the targets - NOTE: INTERFACE libraries don't have HAS_LIBRARY_TARGET
ament_export_targets(export_${PROJECT_NAME})
ament_export_dependencies(rclcpp ament_cmake ament_index_cpp Eigen3)

ament_package()
