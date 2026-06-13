cmake_minimum_required(VERSION 3.16)
project(SnakeGame LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(SnakeGame
    src/main.cpp
    src/Game.cpp
)

target_include_directories(SnakeGame PRIVATE include)

if(UNIX)
    target_compile_definitions(SnakeGame PRIVATE PLATFORM_UNIX)
endif()

install(TARGETS SnakeGame DESTINATION bin)
