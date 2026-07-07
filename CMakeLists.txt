# CMakeLists.txt : top-level build for fluxring (header-only lock-free ring buffer lib)
cmake_minimum_required(VERSION 3.14)   # FetchContent_MakeAvailable, and modern target features

if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project("fluxring" VERSION 0.1.0 LANGUAGES CXX)

# Detect top-level vs used-via-add_subdirectory (PROJECT_IS_TOP_LEVEL is 3.21+, compute manually).
if (CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_SOURCE_DIR)
  set(FLUXRING_IS_TOP_LEVEL ON)
else()
  set(FLUXRING_IS_TOP_LEVEL OFF)
endif()

# ----------------------------
# Options (set once, cover everything the roadmap will need)
# ----------------------------
option(FLUXRING_BUILD_EXAMPLES   "Build examples"                      ${FLUXRING_IS_TOP_LEVEL})
option(FLUXRING_BUILD_TESTS      "Build tests"                         ${FLUXRING_IS_TOP_LEVEL})
option(FLUXRING_BUILD_BENCHMARKS "Build benchmarks"                    OFF)
option(FLUXRING_INSTALL          "Generate install/export rules"       ${FLUXRING_IS_TOP_LEVEL})
option(FLUXRING_WARNINGS         "Enable warnings on fluxring's own targets (tests/examples/benchmarks)" ON)

# Sanitizer options — consumed in tests/CMakeLists.txt to build extra test binaries.
# Kept as top-level options so you flip them at configure time and never touch CMake again.
option(FLUXRING_TESTS_TSAN "Also build a ThreadSanitizer test binary" OFF)
option(FLUXRING_TESTS_ASAN "Also build an Address+UB Sanitizer test binary" OFF)

# ----------------------------
# The library: header-only INTERFACE target
# ----------------------------
add_library(fluxring INTERFACE)
add_library(fluxring::fluxring ALIAS fluxring)

target_include_directories(fluxring
  INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# Propagates C++20 to every target that links fluxring — tests/examples/benchmarks inherit it.
target_compile_features(fluxring INTERFACE cxx_std_20)

# ----------------------------
# Shared "project options" target for OUR OWN targets only (not exported to consumers).
# Tests/examples/benchmarks link this to pick up warnings consistently.
# ----------------------------
add_library(fluxring_project_options INTERFACE)
if (FLUXRING_WARNINGS)
  if (MSVC)
    target_compile_options(fluxring_project_options INTERFACE /W4 /permissive-)
  else()
    target_compile_options(fluxring_project_options INTERFACE
      -Wall -Wextra -Wpedantic -Wshadow -Wconversion)
  endif()
endif()

# ----------------------------
# Subdirectories
# ----------------------------
if (FLUXRING_BUILD_EXAMPLES)
  add_subdirectory(examples)
endif()

if (FLUXRING_BUILD_TESTS)
  enable_testing()               # do this in the top-level dir so ctest works from the build root
  add_subdirectory(tests)
endif()

if (FLUXRING_BUILD_BENCHMARKS)
  add_subdirectory(benchmarks)
endif()

# ----------------------------
# Install / export (header-only) — resolves the old TODO so you never revisit this.
# ----------------------------
if (FLUXRING_INSTALL)
  include(GNUInstallDirs)
  include(CMakePackageConfigHelpers)

  install(TARGETS fluxring EXPORT fluxringTargets)
  install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/include/
          DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

  install(EXPORT fluxringTargets
          FILE fluxringTargets.cmake
          NAMESPACE fluxring::
          DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/fluxring)

  write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/fluxringConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
    ARCH_INDEPENDENT)   # header-only: no ABI, any arch matches

  # Minimal config file generated inline (no separate .cmake.in needed for a header-only lib).
  file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/fluxringConfig.cmake"
    "include(\"\${CMAKE_CURRENT_LIST_DIR}/fluxringTargets.cmake\")\n")

  install(FILES
      "${CMAKE_CURRENT_BINARY_DIR}/fluxringConfig.cmake"
      "${CMAKE_CURRENT_BINARY_DIR}/fluxringConfigVersion.cmake"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/fluxring)
endif()
