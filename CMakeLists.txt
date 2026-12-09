cmake_minimum_required(VERSION 3.25)
project(ecs CXX)

find_package(GTest CONFIG REQUIRED)

add_library(ecs_core src/ecs.cpp)
target_include_directories(ecs_core PUBLIC include)
target_compile_features(ecs_core PRIVATE cxx_std_20)

add_executable(ecs_demo src/main.cpp)
target_link_libraries(ecs_demo PRIVATE ecs_core)

enable_testing()
add_executable(ecs_tests tests/ecs_tests.cpp)
target_link_libraries(ecs_tests PRIVATE ecs_core GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(ecs_tests)