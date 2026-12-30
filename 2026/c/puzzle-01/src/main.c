#include <stdint.h>
int main(void)
{
    uint16_t input[] = {0, 0, 0};

    uint16_t repeated[] = {0, 0, 0};

    for (uint16_t i = 0; i < sizeof(input) / sizeof(uint16_t); i += 1)
    {
        if (i > 0)
        {
            for (uint16_t l = 0; l < i - 1; l += 1)
            {
                if (input[i] == input[l])
                {
                    // valor ya revisado, evitar
                    continue;
                }
            }
        }

        for (uint16_t k = 0; k < sizeof(input) / sizeof(uint16_t); k += 1)
        {
            if (k == i)
            {
                continue;
            }
            if (input[i] == input[k])
            {
                repeated[i] += 1;
            }
        }
    }

    return 0;
}
