cmake_minimum_required(VERSION 3.5)
project(Project-S)

find_package(SDL2 REQUIRED)
find_package(SDL2_ttf REQUIRED)
find_package(SDL2_image REQUIRED)
find_package(SDL2_mixer REQUIRED)

include(FetchContent)

FetchContent_Declare(
  json
  GIT_REPOSITORY https://github.com/nlohmann/json.git
  GIT_TAG v3.11.2
)

FetchContent_MakeAvailable(json)

include_directories(${SDL_INCLUDE_DIRS} ${SDL2_TTF_INCLUDE_DIRS} ${SDL2_IMG_INCLUDE_DIRS})

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ../bin)
set(SRCS_TXT ./src/affichageTxt.cpp ./src/mainTxt.cpp ./src/jeu.cpp ./src/joueur.cpp ./src/planete.cpp ./src/oxygene.cpp)
set(SRCS_SDL ./src/affichageSDL.cpp ./src/mainSdl.cpp ./src/jeu.cpp ./src/joueur.cpp ./src/planete.cpp ./src/oxygene.cpp)
set(SRCS_TEST ./src/jeu.cpp ./src/joueur.cpp ./src/oxygene.cpp ./src/planete.cpp ./src/mainTestRegression.cpp)


add_executable(astrojump_txt ${SRCS_TXT})
add_executable(astrojump ${SRCS_SDL})
add_executable(astrojump_test ${SRCS_TEST})

target_link_libraries(astrojump_txt nlohmann_json::nlohmann_json)

target_link_libraries(astrojump SDL2::SDL2 SDL2_ttf::SDL2_ttf SDL2_image::SDL2_image SDL2_mixer nlohmann_json::nlohmann_json)

target_link_libraries(astrojump_test nlohmann_json::nlohmann_json)

# Set default build type to Release if not specified
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE "Release" CACHE STRING "Choose the type of build." FORCE)
endif()

# Set the possible values of build type for cmake-gui
set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS
  "Debug" "Release" "MinSizeRel" "RelWithDebInfo")

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_definitions(-DDEBUG)
endif()

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -ggdb")

# Pas besoin car page web mais remetre pour les erreurs de doc
find_program(DOXYGEN_PATH doxygen REQUIRED)
add_custom_target(documentation ALL
    COMMAND doxygen doc/doxyfile
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Génération de la doc Doxygen"
    VERBATIM
)