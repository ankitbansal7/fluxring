# Tests for fluxring

add_executable(fluxring_tests
  test_basic.cpp
)

target_link_libraries(fluxring_tests
  PRIVATE fluxring::fluxring
)

# Register with CTest
add_test(
  NAME fluxring_tests
  COMMAND fluxring_tests
)
