cmake_minimum_required(VERSION 3.25)
project(Project-S)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ../bin)
set(SRCS ./src/main.cpp)

add_executable(test ${SRCS})

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -ggdb")


find_program(DOXYGEN_PATH doxygen REQUIRED)
add_custom_target(documentation ALL
    COMMAND doxygen doc/doxyfile
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Génération de la doc Doxygen"
    VERBATIM
)