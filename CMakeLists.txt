cmake_minimum_required(VERSION 3.20)

project(evt2log)

# Output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

# subdir
add_subdirectory("../sfc" "${CMAKE_BINARY_DIR}/sfc")
add_subdirectory(src/evtx)
add_subdirectory(src/app)
