cmake_minimum_required(VERSION 3.20.0)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(puzzle_01)

file(GLOB app_sources src/*.c)
target_sources(app PRIVATE ${app_sources})

# Convert the puzzle input (one number per line) into a C initializer list.
# The input is not committed: put it in 2026/input/ before you build.
set(PUZZLE_INPUT ${CMAKE_CURRENT_SOURCE_DIR}/../../input/puzzle_01_input.txt)
set(GENERATED_DIR ${CMAKE_CURRENT_BINARY_DIR}/generated)

if(NOT EXISTS ${PUZZLE_INPUT})
  message(FATAL_ERROR "Puzzle input not found: ${PUZZLE_INPUT}")
endif()

file(STRINGS ${PUZZLE_INPUT} input_lines REGEX "^[0-9]+$")
list(JOIN input_lines ",\n" input_values)
file(CONFIGURE
  OUTPUT ${GENERATED_DIR}/puzzle_01_input.inc
  CONTENT "${input_values}\n"
)

# Run CMake again when the input file changes.
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${PUZZLE_INPUT})

target_include_directories(app PRIVATE ${GENERATED_DIR})
