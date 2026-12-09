cmake_minimum_required(VERSION 3.24)

project(aoc_2026
        LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)

add_library(utils INTERFACE
        src/io_utils.hpp)


function(add_day n)
    add_executable(day_${n}
            src/day_${n}/day_${n}.cpp)

    target_link_libraries(day_${n} PRIVATE utils)

    target_compile_options(day_${n} PRIVATE -Wall -Wextra -Wpedantic)

    target_compile_definitions(day_${n} PRIVATE
            INPUT_FILE="${CMAKE_CURRENT_SOURCE_DIR}/src/day_${n}/input.txt")
endfunction()

add_day(1)
add_day(2)
add_day(3)
add_day(4)
add_day(5)
add_day(6)
add_day(7)
add_day(8)

target_include_directories(utils INTERFACE src)