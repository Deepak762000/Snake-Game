cmake_minimum_required(VERSION 3.15)
project(SnakeGame)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_TOOLCHAIN_FILE "C:/vcpkg/scripts/buildsystems/vcpkg.cmake"
    CACHE STRING "Vcpkg toolchain file")

find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System)

add_executable(SnakeGame
    src/main.cpp
    src/Game.cpp
    src/Snake.cpp
    src/Food.cpp
)

target_sources(SnakeGame PRIVATE
    include/Game.h
    include/Snake.h
    include/Food.h
)

target_include_directories(SnakeGame PRIVATE include)

target_link_libraries(SnakeGame PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
)

set_target_properties(SnakeGame PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
)