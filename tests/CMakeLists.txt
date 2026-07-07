# tests/CMakeLists.txt : GoogleTest suites for fluxring, plus optional sanitizer builds.

include(FetchContent)

FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG        v1.17.0          # pinned for reproducibility; bump deliberately
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)   # match MSVC dynamic CRT
FetchContent_MakeAvailable(googletest)

include(GoogleTest)
find_package(Threads REQUIRED)

# Auto-discover every *_test.cpp. Drop a new variant's test file in this folder and
# it's picked up on the next build — no edits here. CONFIGURE_DEPENDS re-globs on change.
file(GLOB FLUXRING_TEST_SOURCES CONFIGURE_DEPENDS
  "${CMAKE_CURRENT_SOURCE_DIR}/*_test.cpp")

if (NOT FLUXRING_TEST_SOURCES)
  message(WARNING "No *_test.cpp files found in tests/ yet — no test targets created.")
  return()
endif()

# Helper: build one test binary from the shared source list.
#   target_name : executable/target name
#   test_prefix : label prefix so ctest can tell plain/tsan/asan cases apart
#   ARGN        : extra compile+link options (sanitizer flags)
function(fluxring_add_test_binary target_name test_prefix)
  add_executable(${target_name} ${FLUXRING_TEST_SOURCES})
  target_link_libraries(${target_name}
    PRIVATE
      fluxring::fluxring
      fluxring_project_options
      GTest::gtest_main
      Threads::Threads)
  if (ARGN)
    target_compile_options(${target_name} PRIVATE ${ARGN})
    target_link_options(${target_name}    PRIVATE ${ARGN})
  endif()
  gtest_discover_tests(${target_name}
    TEST_PREFIX "${test_prefix}"
    # Sanitizer runs are slower; give them headroom.
    PROPERTIES TIMEOUT 300)
endfunction()

# 1) Plain build — always.
fluxring_add_test_binary(fluxring_tests "" )

# 2) ThreadSanitizer — the one that matters most for the lock-free variants.
#    Not supported on MSVC; ASan and TSan are mutually exclusive, hence separate binaries.
if (FLUXRING_TESTS_TSAN)
  if (MSVC)
    message(WARNING "FLUXRING_TESTS_TSAN ignored: ThreadSanitizer is not supported on MSVC.")
  else()
    fluxring_add_test_binary(fluxring_tests_tsan "tsan." -fsanitize=thread -g -O1)
  endif()
endif()

# 3) Address + UndefinedBehavior sanitizer — catches wraparound / lifetime bugs.
if (FLUXRING_TESTS_ASAN)
  if (MSVC)
    message(WARNING "FLUXRING_TESTS_ASAN ignored on MSVC (use /fsanitize=address manually if needed).")
  else()
    fluxring_add_test_binary(fluxring_tests_asan "asan."
      -fsanitize=address,undefined -fno-omit-frame-pointer -g -O1)
  endif()
endif()
