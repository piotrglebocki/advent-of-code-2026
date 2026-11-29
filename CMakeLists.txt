cmake_minimum_required(VERSION 3.16)
project(aoc_2026 VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Header-only shared helpers: #include "utils/<header>.h"
add_library(aoc_utils INTERFACE)
target_include_directories(aoc_utils INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})

add_subdirectory(days)
