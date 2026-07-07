# examples/CMakeLists.txt : one executable per example source file.

find_package(Threads REQUIRED)

file(GLOB FLUXRING_EXAMPLE_SOURCES CONFIGURE_DEPENDS
  "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

foreach(example_src IN LISTS FLUXRING_EXAMPLE_SOURCES)
  get_filename_component(example_name "${example_src}" NAME_WE)
  add_executable(${example_name} "${example_src}")
  target_link_libraries(${example_name}
    PRIVATE
      fluxring::fluxring
      fluxring_project_options
      Threads::Threads)
endforeach()
