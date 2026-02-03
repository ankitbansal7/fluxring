# CMakeList.txt : CMake project for fluxring, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 3.8)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("fluxring")

# ----------------------------
# Options
# ----------------------------
option(FLUXRING_BUILD_EXAMPLES   "Build examples"   ON)
option(FLUXRING_BUILD_TESTS      "Build tests"      OFF)
option(FLUXRING_BUILD_BENCHMARKS "Build benchmarks" OFF)

# ----------------------------
# Library target: fluxring
# ----------------------------
# Visual Studio template created an executable from fluxring.cpp/fluxring.h.
# Convert to a library with sources under src/ and public headers under include/.
file(GLOB_RECURSE FLUXRING_SOURCES CONFIGURE_DEPENDS
  "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cc"
  "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cxx"
)

if (FLUXRING_SOURCES STREQUAL "")
  message(FATAL_ERROR
    "No source files found under 'src/'.\n"
    "Move your implementation files into src/ (e.g., src/fluxring.cpp), or add at least one .cpp there."
  )
endif()

add_library(fluxring ${FLUXRING_SOURCES})
add_library(fluxring::fluxring ALIAS fluxring)

target_include_directories(fluxring
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# Keep the project's original C++ standard intent (VS template was setting CXX_STANDARD 20).
if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET fluxring PROPERTY CXX_STANDARD 20)
  set_property(TARGET fluxring PROPERTY CXX_STANDARD_REQUIRED YES)
  set_property(TARGET fluxring PROPERTY CXX_EXTENSIONS NO)
endif()

# ----------------------------
# Subdirectories
# ----------------------------
if (FLUXRING_BUILD_EXAMPLES)
  add_subdirectory(examples)
endif()

if (FLUXRING_BUILD_TESTS)
  include(CTest) # defines BUILD_TESTING option
  if (BUILD_TESTING)
    add_subdirectory(tests)
  endif()
endif()

if (FLUXRING_BUILD_BENCHMARKS)
  add_subdirectory(benchmarks)
endif()

# TODO: Add install/export targets if needed.
