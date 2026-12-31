#include "helpers.h"

#include <stddef.h>
#include <stdint.h>
#include <zephyr/sys/printk.h>

int main(void)
{
    /* One character per element, without a NUL terminator: this is not a
     * string. */
    static const char puzzle_input[] = {
#include "puzzle_02_input.inc"
    };

    printk(
        "puzzle 02: %u letters, first '%c', last '%c'\n",
        (unsigned int)(sizeof(puzzle_input) / sizeof(puzzle_input[0])),
        puzzle_input[0],
        puzzle_input[(sizeof(puzzle_input) / sizeof(puzzle_input[0])) - 1U]);

    printk(
        "steps: %u\n",
        (unsigned int)puzzle_02_p1_solution(
            puzzle_input, sizeof(puzzle_input) / sizeof(puzzle_input[0])));

    /* Same size as the input: the rearrangement only moves letters */
    static char rearranged[sizeof(puzzle_input) / sizeof(puzzle_input[0])];

    printk(
        "p2 steps: %u\n",
        (unsigned int)puzzle_02_p2_solution(
            puzzle_input,
            sizeof(puzzle_input) / sizeof(puzzle_input[0]),
            rearranged));

    return 0;
}
