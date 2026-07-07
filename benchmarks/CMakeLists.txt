# benchmarks/CMakeLists.txt : one benchmark executable per source file, via Google Benchmark.

include(FetchContent)

FetchContent_Declare(
  benchmark
  GIT_REPOSITORY https://github.com/google/benchmark.git
  GIT_TAG        v1.9.4)          # pinned; bump deliberately
set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)   # don't build benchmark's own gtest suite
FetchContent_MakeAvailable(benchmark)

find_package(Threads REQUIRED)

file(GLOB FLUXRING_BENCH_SOURCES CONFIGURE_DEPENDS
  "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

foreach(bench_src IN LISTS FLUXRING_BENCH_SOURCES)
  get_filename_component(bench_name "${bench_src}" NAME_WE)
  add_executable(${bench_name} "${bench_src}")
  target_link_libraries(${bench_name}
    PRIVATE
      fluxring::fluxring
      fluxring_project_options
      benchmark::benchmark
      Threads::Threads)
endforeach()
