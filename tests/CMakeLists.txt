include(FetchContent)
FetchContent_Declare(doctest
  GIT_REPOSITORY https://github.com/doctest/doctest.git
  GIT_TAG        v2.4.11
  GIT_SHALLOW    TRUE
)
# doctest 2.4.11's CMakeLists.txt declares cmake_minimum_required(VERSION 2.8.12),
# which newer CMake (>=4.0) refuses to configure. Allow it explicitly for this dep only.
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)
FetchContent_MakeAvailable(doctest)
unset(CMAKE_POLICY_VERSION_MINIMUM)

add_executable(pixelart_core_tests
  test_downsample.cpp
  test_palette.cpp
  test_dither.cpp
)
target_link_libraries(pixelart_core_tests PRIVATE pixelart_core doctest::doctest)

add_test(NAME pixelart_core_tests COMMAND pixelart_core_tests)
