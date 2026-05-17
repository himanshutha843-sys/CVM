cmake_minimum_required(VERSION 3.10)
project(cvm_plus_plus VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Gather all source files except main.cpp
file(GLOB_RECURSE SRC_FILES src/*.cpp)
list(REMOVE_ITEM SRC_FILES "${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp")

# Core library for the language
add_library(cvmlib ${SRC_FILES})
target_include_directories(cvmlib PUBLIC src)

# Main executable (REPL & Runner)
add_executable(cvm src/main.cpp)
target_link_libraries(cvm PRIVATE cvmlib)

# Test executable
file(GLOB_RECURSE TEST_FILES tests/*.cpp)
add_executable(cvm_tests ${TEST_FILES})
target_link_libraries(cvm_tests PRIVATE cvmlib)
target_include_directories(cvm_tests PRIVATE tests)
