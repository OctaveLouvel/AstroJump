cmake_minimum_required(VERSION 3.25)
project(Project-S)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ../bin)
set(SRCS ./src/main.cpp)

add_executable(test ${SRCS})

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -ggdb")