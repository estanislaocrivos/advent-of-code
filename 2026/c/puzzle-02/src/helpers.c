#include "helpers.h"

#include <stddef.h>
#include <stdint.h>

static const char color_natural_path[] = {'r', 'o', 'y', 'g', 'b', 'v'};

static uint8_t steps_to_color(char a, char b)
{
    if (a == b)
    {
        return (uint8_t)(sizeof(color_natural_path) / sizeof(char));
    }
    uint8_t init_idx = 0;
    uint8_t steps    = 0;
    while (color_natural_path[init_idx] != a)
    {
        init_idx += 1;
    }
    while (color_natural_path[init_idx] != b)
    {
        steps += 1;
        init_idx += 1;
        if (init_idx >= sizeof(color_natural_path) / sizeof(char))
        {
            init_idx = 0;
        }
    }
    return steps;
}

uint32_t puzzle_02_p1_solution(const char* puzzle_input, size_t input_length)
{
    uint32_t steps = 0U;

    /* First move: the robot always starts at red (r) */
    steps += steps_to_color('r', puzzle_input[0]);

    for (size_t color = 1; color < input_length; color += 1)
    {
        steps += steps_to_color(puzzle_input[color - 1], puzzle_input[color]);
    }

    return steps;
}

/* Copy every letter of the given color from the input to the output.
 * Returns the next free index in the output. */
static size_t append_color(
    char        color,
    const char* puzzle_input,
    size_t      input_length,
    char*       puzzle_output,
    size_t      output_idx)
{
    for (size_t input_idx = 0; input_idx < input_length; input_idx += 1)
    {
        if (puzzle_input[input_idx] == color)
        {
            puzzle_output[output_idx] = color;
            output_idx += 1;
        }
    }
    return output_idx;
}

static char most_far_away_color_except_own(char a)
{
    uint8_t prev_distance = 0;
    uint8_t new_distance  = 0;
    char    next_color    = a;
    for (size_t k = 0; k < sizeof(color_natural_path) / sizeof(char); k += 1)
    {
        if (a == color_natural_path[k])
        {
            continue;
        }
        new_distance = steps_to_color(a, color_natural_path[k]);
        if (new_distance > prev_distance)
        {
            prev_distance = new_distance;
            next_color    = color_natural_path[k];
        }
    }
    return next_color;
}

uint32_t puzzle_02_p2_solution(
    const char* puzzle_input, size_t input_length, char* puzzle_output)
{
    size_t output_idx = 0;

    /* First color always r: from the start (r), r costs a full loop.
     * Visit each of the colors exactly once. A missing color adds nothing. */
    char color = 'r';
    for (size_t k = 0; k < sizeof(color_natural_path) / sizeof(char); k += 1)
    {
        output_idx = append_color(
            color, puzzle_input, input_length, puzzle_output, output_idx);
        color = most_far_away_color_except_own(color);
    }

    return puzzle_02_p1_solution(puzzle_output, output_idx);
}
