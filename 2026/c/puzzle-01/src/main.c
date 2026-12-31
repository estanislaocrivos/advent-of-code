#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <zephyr/sys/printk.h>

/* Number of most repeated values to find */
#define TOP_RANKS (3U)

int main(void)
{
    static const uint16_t puzzle_input[] = {
#include "puzzle_01_input.inc"
    };

    static uint16_t checked_values[sizeof(puzzle_input) / sizeof(uint16_t)]
        = {0};
    static uint16_t occurrences[sizeof(puzzle_input) / sizeof(uint16_t)] = {0};
    static uint16_t unique_count                                         = 0;
    static bool     already_seen = false;

    for (uint16_t input_idx = 0;
         input_idx < sizeof(puzzle_input) / sizeof(uint16_t);
         input_idx += 1)
    {
        /* Check if current puzzle_input value has been checked before */
        for (uint16_t unique_idx = 0; unique_idx < unique_count;
             unique_idx += 1)
        {
            if (puzzle_input[input_idx] == checked_values[unique_idx])
            {
                already_seen = true;
            }
        }

        if (already_seen)
        {
            already_seen = false;
            continue;
        }

        checked_values[unique_count] = puzzle_input[input_idx];
        occurrences[unique_count] += 1; /* The value appears one time, at least
                                         */

        for (uint16_t other_idx = 0;
             other_idx < sizeof(puzzle_input) / sizeof(uint16_t);
             other_idx += 1)
        {
            if (other_idx == input_idx)
            {
                continue;
            }
            if (puzzle_input[input_idx] == puzzle_input[other_idx])
            {
                occurrences[unique_count] += 1;
            }
        }
        unique_count += 1;
    }

    printk("index | puzzle input | checked | occurrences\n");
    for (size_t j = 0; j < (sizeof(puzzle_input) / sizeof(puzzle_input[0]));
         j += 1)
    {
        printk(
            "%3u | %5u | %7u | %3u\n",
            (unsigned int)j,
            (unsigned int)puzzle_input[j],
            (unsigned int)checked_values[j],
            (unsigned int)occurrences[j]);
    }

    /* Occurrences of the value at each rank, and its index in
     * checked_values. */
    uint16_t top_occurrences[TOP_RANKS] = {0};
    size_t   top_unique_idx[TOP_RANKS]  = {0};

    for (size_t rank = 0; rank < TOP_RANKS; rank += 1)
    {
        for (size_t candidate_idx = 0; candidate_idx < unique_count;
             candidate_idx += 1)
        {
            /* Skip the candidate if a higher rank already holds it */
            bool already_ranked = false;
            for (size_t prev_rank = 0; prev_rank < rank; prev_rank += 1)
            {
                if (candidate_idx == top_unique_idx[prev_rank])
                {
                    already_ranked = true;
                }
            }

            if (already_ranked)
            {
                continue;
            }

            if (occurrences[candidate_idx] > top_occurrences[rank])
            {
                top_occurrences[rank] = occurrences[candidate_idx];
                top_unique_idx[rank]  = candidate_idx;
            }
        }
    }

    uint32_t product = 1U;

    printk("rank | value | occurrences\n");
    for (size_t rank = 0; rank < TOP_RANKS; rank += 1)
    {
        uint16_t value = checked_values[top_unique_idx[rank]];

        printk(
            "%4u | %5u | %11u\n",
            (unsigned int)(rank + 1U),
            (unsigned int)value,
            (unsigned int)top_occurrences[rank]);

        product *= (uint32_t)value;
    }

    printk("product: %u\n", (unsigned int)product);

    return 0;
}
