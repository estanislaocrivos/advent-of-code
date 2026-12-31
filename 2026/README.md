# Advent of Code 2026

Solutions for the [Advent of Code 2026 puzzles](https://adventofcode.com/2026).

## C

The C solutions run as [Zephyr RTOS](https://zephyrproject.org/) applications on a NUCLEO-F401RE board (STM32F401RE). Each puzzle has its own Zephyr project in `c/puzzle-XX/`. The program prints the result over the serial port (115200 baud).

To build and flash a puzzle:

1. Go to the puzzle directory, for example `cd c/puzzle-01`.
2. Run `./build.sh` to build the application.
3. Run `./flash.sh` to flash the board with OpenOCD.

## Rust

There are no Rust solutions yet.

## Inputs

Put your puzzle inputs in `input/` as `puzzle_XX_input.txt`. Git ignores this directory, because the Advent of Code author asks not to share the inputs.
