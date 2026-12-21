cmake_minimum_required(VERSION 4.3)
project(FruitFall)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(FruitFall main.cpp
        src/gfx/SpriteSheet.cpp
        src/gfx/SpriteSheet.hpp
        src/core/Config.hpp
        src/gfx/AssetManager.cpp
        src/gfx/AssetManager.hpp)

target_include_directories(FruitFall PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

include(FetchContent)

find_package(SFML 3.1.0 QUIET COMPONENTS Graphics Window System)

if(NOT SFML_FOUND)
    FetchContent_Declare(
            SFML
            GIT_REPOSITORY https://github.com/SFML/SFML.git
            GIT_TAG 3.1.0
            GIT_SHALLOW ON
            EXCLUDE_FROM_ALL
            SYSTEM
    )

    FetchContent_MakeAvailable(SFML)
endif()

if(MINGW)
    target_link_libraries(FruitFall PRIVATE stdc++exp)
endif()

file(
        COPY ${CMAKE_CURRENT_SOURCE_DIR}/assets
        DESTINATION ${CMAKE_BINARY_DIR}
)

target_link_libraries(FruitFall PRIVATE SFML::Graphics)

find_package(Doxygen QUIET)
if(Doxygen_FOUND)
    add_custom_target(
            docs
            COMMAND ${DOXYGEN_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile
            WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
            COMMENT "Generating API documentation with Doxygen"
            VERBATIM
    )
endif()