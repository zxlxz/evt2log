cmake_minimum_required(VERSION 3.20)

project(evt2log)

# environment
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

# config c++
include_directories(${CMAKE_CURRENT_LIST_DIR})

# subdir
add_subdirectory(src/evtx)
add_subdirectory(src/app)
