cmake_minimum_required(VERSION 3.25)
project(Project-S)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ../bin)
set(SRCST ./src/main.cpp ./src/joueur.cpp ./src/planete.cpp)

add_executable(test ${SRCST})

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -ggdb")


find_program(DOXYGEN_PATH doxygen REQUIRED)
add_custom_target(documentation ALL
    COMMAND doxygen doc/doxyfile
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Génération de la doc Doxygen"
    VERBATIM
)