# Build all example executables in this folder

add_executable(fluxring_example_basic
  example_basic.cpp
)

target_link_libraries(fluxring_example_basic
  PRIVATE fluxring::fluxring
)
