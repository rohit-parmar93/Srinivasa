cmake_minimum_required(VERSION 3.20)
project(srinivasa VERSION 0.0.3 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SDL3 REQUIRED CONFIG)
find_package(PkgConfig REQUIRED)
pkg_check_modules(CAIRO REQUIRED IMPORTED_TARGET cairo)

add_library(srinivasa
    src/color.cpp
    src/point.cpp
    src/pixelPoint.cpp
    src/screenConfig.cpp
    src/screen.cpp
    src/internal/cairo.cpp
    src/internal/sdl.cpp
    src/internal/renderer.cpp
)

target_compile_options(srinivasa PRIVATE -Wall -Wextra)

target_include_directories(srinivasa PUBLIC include)
target_include_directories(srinivasa PRIVATE src)
target_link_libraries(srinivasa PRIVATE SDL3::SDL3 PkgConfig::CAIRO)

add_executable(app examples/main.cpp)
target_link_libraries(app PRIVATE srinivasa)