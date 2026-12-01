#include "add_round_key.h"

void AddRoundKey(uint8_t state[STATE_ROW_SIZE][STATE_COL_SIZE],
                 uint8_t roundkey[STATE_ROW_SIZE][STATE_COL_SIZE])
{
    for (int row = 0; row < STATE_ROW_SIZE; row++)
        for (int column = 0; column < STATE_COL_SIZE; column++)
            state[row][column] ^= roundkey[row][column];
}
