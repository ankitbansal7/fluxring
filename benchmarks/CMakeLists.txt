# Benchmarks for fluxring

add_executable(fluxring_bench_basic
  bench_basic.cpp
)

target_link_libraries(fluxring_bench_basic
  PRIVATE fluxring::fluxring
)
