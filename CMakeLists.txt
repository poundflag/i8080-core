cmake_minimum_required(VERSION 3.22)

project(i8080-core)

add_subdirectory(${PROJECT_SOURCE_DIR}/unity)

add_subdirectory(src_new)

enable_testing()

add_subdirectory(test_new)