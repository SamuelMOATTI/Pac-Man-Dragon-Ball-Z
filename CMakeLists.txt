cmake_minimum_required(VERSION 3.20)

project(PacManDragonBallZ C)

set(CMAKE_C_STANDARD 11)

find_package(SDL2 REQUIRED CONFIG)

add_executable(PacManDragonBallZ
        main.c
)

target_link_libraries(PacManDragonBallZ PRIVATE SDL2::SDL2)