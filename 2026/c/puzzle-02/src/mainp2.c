#include <stddef.h>
#include <stdint.h>
#include <zephyr/sys/printk.h>

static const char char_natural_path[] = {'r', 'o', 'y', 'g', 'b', 'v'};

static uint8_t steps_to_character(char a, char b)
{
    if (a == b)
    {
        return (uint8_t)(sizeof(char_natural_path) / sizeof(char));
    }
    uint8_t init_idx = 0;
    uint8_t steps    = 0;
    while (char_natural_path[init_idx] != a)
    {
        init_idx += 1;
    }
    while (char_natural_path[init_idx] != b)
    {
        steps += 1;
        init_idx += 1;
        if (init_idx >= sizeof(char_natural_path) / sizeof(char))
        {
            init_idx = 0;
        }
    }
    return steps;
}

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

    uint16_t steps = 0U;

    uint16_t char_appearance_counter[sizeof(char_natural_path) / sizeof(char)]
        = {};

    /* First move: the robot always starts at red (r) */
    steps += steps_to_character('r', puzzle_input[0]);

    for (uint16_t character = 1;
         character < sizeof(puzzle_input) / sizeof(char);
         character += 1)
    {
        switch (character)
        {
            case 'r':
                char_appearance_counter[0] += 1;
                break;
            case 'o':
                char_appearance_counter[1] += 1;
                break;
            case 'y':
                char_appearance_counter[2] += 1;
                break;
            case 'g':
                char_appearance_counter[3] += 1;
                break;
            case 'b':
                char_appearance_counter[4] += 1;
                break;
            case 'v':
                char_appearance_counter[5] += 1;
                break;
            default:
                break;
        }
    }

    steps += (char_appearance_counter[0] - 1) * 6
             + (char_appearance_counter[1] - 1) * 6
             + (char_appearance_counter[2] - 1) * 6
             + (char_appearance_counter[3] - 1) * 6
             + (char_appearance_counter[4] - 1) * 6
             + (char_appearance_counter[5] - 1) * 6;

    for (uint8_t charac = 1;
         charac < sizeof(char_appearance_counter) / sizeof(uint16_t);
         charac += 1)
    {
        if (char_appearance_counter[charac - 1] != 0)
        {
            steps += steps_to_character();
        }
    }

    printk("steps: %u\n", (unsigned int)steps);

    return 0;
}
