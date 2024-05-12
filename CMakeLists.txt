cmake_minimum_required(VERSION 3.22)

project(i8080-core)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_subdirectory(${PROJECT_SOURCE_DIR}/unity)

add_subdirectory(src_new)

enable_testing()

add_subdirectory(test_new)