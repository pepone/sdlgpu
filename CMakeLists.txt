cmake_minimum_required(VERSION 3.16)
project(GamePrototype LANGUAGES CXX)

# Require C++20
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Add warnings
add_compile_options(-Wall -Wextra -pedantic -O2)

# Find SDL3
find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL3 REQUIRED IMPORTED_TARGET sdl3)
pkg_check_modules(SDL3_IMAGE REQUIRED IMPORTED_TARGET sdl3-image)

# Source files
file(GLOB SRC_FILES CONFIGURE_DEPENDS src/*.cpp)

# Define executable
add_executable(game ${SRC_FILES})

# Link libraries
target_link_libraries(game PRIVATE
    PkgConfig::SDL3
    PkgConfig::SDL3_IMAGE
)

# Include directories (usually already handled by PkgConfig:: targets, but in case)
target_include_directories(game PRIVATE
    ${SDL3_INCLUDE_DIRS}
    ${SDL3_IMAGE_INCLUDE_DIRS}
)

# Output directories
set_target_properties(game PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)
