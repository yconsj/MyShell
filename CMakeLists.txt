cmake_minimum_required(VERSION 3.23)

project(myShell)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/obj)

file(GLOB_RECURSE sources src/*.c src/*.h)

add_executable(fsh ${sources})