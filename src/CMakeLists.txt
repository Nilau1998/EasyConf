add_library(easyconf_lib STATIC
  easyconf.cpp
)

target_include_directories(easyconf_lib PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
  $<INSTALL_INTERFACE:include/${PROJECT_NAME}>
)

target_link_libraries(easyconf_lib PUBLIC
  core_dependencies
)
