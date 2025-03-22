cmake_minimum_required(VERSION 3.25)
project(Project-S)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ../bin)
set(SRCS_TXT ./src/affichageTxt.cpp ./src/main.cpp ./src/jeu.cpp ./src/joueur.cpp ./src/planete.cpp)
set(SRCS_SDL ./src/affichageSDL.cpp ./src/main.cpp ./src/jeu.cpp ./src/joueur.cpp ./src/planete.cpp)


add_executable(debug_txt ${SRCS_TXT})
#add_executable(debug_sdl ${SRCS_SDL})
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_definitions(-DDEBUG) # Définit la macro DEBUG pour le code C++
endif()
#add_definitions(-DDEBUG) # Définit la macro DEBUG pour le code C++
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -ggdb")

# Pas besoin car page web mais remetre pour les erreurs de doc
# find_program(DOXYGEN_PATH doxygen REQUIRED)
# add_custom_target(documentation ALL
#     COMMAND doxygen doc/doxyfile
#     WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
#     COMMENT "Génération de la doc Doxygen"
#     VERBATIM
# )