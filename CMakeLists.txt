cmake_minimum_required(VERSION 3.24)

project(aoc_2026
        LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)

add_library(utils INTERFACE
        src/io_utils.hpp)

add_executable(day_1
        src/day_1/day_1.cpp
        src/day_1/input.txt
)

target_compile_definitions(day_1 PRIVATE
        INPUT_FILE="${CMAKE_CURRENT_SOURCE_DIR}/src/day_1/input.txt")

target_link_libraries(day_1 PRIVATE utils)