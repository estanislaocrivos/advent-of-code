#include "helpers.h"
#include "puzzle_03_dims.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <zephyr/sys/printk.h>

bool are_there_two_trees_in_row(
    const char* row, size_t land_piece, size_t distance_between_trees)
{
    if (row[land_piece] == '#'
        && row[land_piece + distance_between_trees] == '#')
    {
        return true;
    }
    return false;
}

int main(void)
{
    /* One cell per element: '#' (tree) or '.' (ground). */
    static const char grid[GRID_ROWS][GRID_COLS] = {
#include "puzzle_03_input.inc"
    };

    printk(
        "puzzle 03: %u rows, %u columns, first cell '%c'\n",
        (unsigned int)GRID_ROWS,
        (unsigned int)GRID_COLS,
        grid[0][0]);

    size_t   land_piece           = 0;
    size_t   first_square_corner  = 0;
    size_t   second_square_corner = 0;
    uint32_t squares              = 0;

    for (size_t row = 0; row < GRID_ROWS; row += 1)
    {
        bool did_not_found_trees = false;
        while (grid[row][land_piece] != '#')
        {
            land_piece += 1;
            if (land_piece >= GRID_COLS)
            {
                land_piece          = 0;
                did_not_found_trees = true;
                break;
            }
        }
        if (did_not_found_trees)
        {
            did_not_found_trees = false;
            land_piece          = 0;
            continue;
        }
        first_square_corner = land_piece;

        land_piece += 1;
        if (land_piece >= GRID_COLS)
        {
            land_piece = 0;
            continue;
        }

        while (grid[row][land_piece] != '#')
        {
            land_piece += 1;
            if (land_piece >= GRID_COLS)
            {
                land_piece          = 0;
                did_not_found_trees = true;
                break;
            }
        }
        if (did_not_found_trees)
        {
            did_not_found_trees = false;
            land_piece          = 0;
            continue;
        }
        second_square_corner = land_piece;

        size_t distance_between_corners = second_square_corner
                                          - first_square_corner;

        if ((row + distance_between_corners) >= GRID_ROWS)
        {
            land_piece = 0;
            continue;
        }

        if (are_there_two_trees_in_row(
                grid[row + distance_between_corners],
                land_piece,
                distance_between_corners))
        {
            squares += 1;
        }

        land_piece = 0;
    }

    printk("squares: %u\n", (unsigned int)squares);

    return 0;
}
