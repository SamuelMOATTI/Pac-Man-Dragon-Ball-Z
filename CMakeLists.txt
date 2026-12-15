
cmake_minimum_required(VERSION 3.20)

project(PacManDragonBallZ C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Find pkg-config
find_package(PkgConfig REQUIRED)

# Find SDL2 and its extensions
pkg_check_modules(SDL2 REQUIRED IMPORTED_TARGET sdl2)
pkg_check_modules(SDL2_IMAGE REQUIRED IMPORTED_TARGET SDL2_image)
pkg_check_modules(SDL2_TTF REQUIRED IMPORTED_TARGET SDL2_ttf)

# Source files
add_executable(PacManDragonBallZ
        main.c
        menu.c
        map.c
)

# Link libraries
target_link_libraries(PacManDragonBallZ PRIVATE
        PkgConfig::SDL2
        PkgConfig::SDL2_IMAGE
        PkgConfig::SDL2_TTF
)

# Copy assets next to the executable
add_custom_command(TARGET PacManDragonBallZ POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:PacManDragonBallZ>/assets"
)
