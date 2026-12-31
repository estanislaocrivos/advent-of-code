cmake_minimum_required(VERSION 3.20.0)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(puzzle_02)

# List the sources explicitly. src/mainp2.c also defines main(), so it is not
# part of this build.
target_sources(app PRIVATE
  src/main.c
  src/helpers.c
)
target_include_directories(app PRIVATE include)

# Convert the puzzle input (a sequence of letters) into a C initializer list of
# character constants, one per letter: 'o', 'r', 'o', ...
# The list has no NUL terminator, so the array holds only the letters.
# The input is not committed: put it in 2026/input/ before you build.
set(PUZZLE_INPUT ${CMAKE_CURRENT_SOURCE_DIR}/../../input/puzzle_02_input.txt)
set(GENERATED_DIR ${CMAKE_CURRENT_BINARY_DIR}/generated)

if(NOT EXISTS ${PUZZLE_INPUT})
  message(FATAL_ERROR "Puzzle input not found: ${PUZZLE_INPUT}")
endif()

file(READ ${PUZZLE_INPUT} input_text)

# Ignore whitespace (line breaks included). Stop on any other character.
string(REGEX REPLACE "[ \t\r\n]" "" input_letters "${input_text}")
if(input_letters STREQUAL "")
  message(FATAL_ERROR "Puzzle input is empty: ${PUZZLE_INPUT}")
endif()
if(NOT input_letters MATCHES "^[a-zA-Z]+$")
  message(FATAL_ERROR "Puzzle input has characters that are not letters: ${PUZZLE_INPUT}")
endif()

# Put each letter between single quotes.
string(REGEX REPLACE "([a-zA-Z])" "'\\1', " input_values "${input_letters}")
file(CONFIGURE
  OUTPUT ${GENERATED_DIR}/puzzle_02_input.inc
  CONTENT "${input_values}\n"
)

# Run CMake again when the input file changes.
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${PUZZLE_INPUT})

target_include_directories(app PRIVATE ${GENERATED_DIR})
