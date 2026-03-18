cmake_minimum_required(VERSION 3.10)
project(Project-S)

include(GNUInstallDirs)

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

if(UNIX AND NOT APPLE)
  # Permet à l'exécutable installé de retrouver les .so packagées dans ../lib
  set(CMAKE_INSTALL_RPATH "$ORIGIN/../${CMAKE_INSTALL_LIBDIR}")
endif()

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

option(BUILD_DOCUMENTATION "Générer la documentation Doxygen" OFF)
if(BUILD_DOCUMENTATION)
  find_program(DOXYGEN_PATH doxygen REQUIRED)
  add_custom_target(documentation ALL
      COMMAND doxygen doc/doxyfile
      WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
      COMMENT "Génération de la doc Doxygen"
      VERBATIM
  )
endif()

# ----------------------
# Installation / Packaging
# ----------------------
install(TARGETS astrojump
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

# Ressources nécessaires au runtime
install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/data DESTINATION .)

# Dépendances SDL runtime
set(SDL_RUNTIME_TARGETS
    SDL2::SDL2
    SDL2_ttf::SDL2_ttf
    SDL2_image::SDL2_image
    SDL2_mixer::SDL2_mixer
    SDL2_mixer
)

foreach(_dep IN LISTS SDL_RUNTIME_TARGETS)
  if(TARGET ${_dep})
    if(WIN32)
      install(FILES $<TARGET_FILE:${_dep}> DESTINATION ${CMAKE_INSTALL_BINDIR} OPTIONAL)
    else()
      install(FILES $<TARGET_FILE:${_dep}> DESTINATION ${CMAKE_INSTALL_LIBDIR} OPTIONAL)
    endif()
  endif()
endforeach()

set(CPACK_PACKAGE_NAME "astrojump")
set(CPACK_PACKAGE_VENDOR "Project-S")
set(CPACK_PACKAGE_VERSION "1.0.0")
set(CPACK_PACKAGE_FILE_NAME "${CPACK_PACKAGE_NAME}-${CMAKE_SYSTEM_NAME}-${CMAKE_SYSTEM_PROCESSOR}")
set(CPACK_GENERATOR "ZIP")
include(CPack)