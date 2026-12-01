#include <string.h>

#include "round_key.h"

void GetRoundKey(uint8_t roundkey[STATE_ROW_SIZE][STATE_COL_SIZE],
                 uint8_t roundkeys[][STATE_ROW_SIZE][STATE_COL_SIZE],
                 int round)
{
    memcpy(roundkey, roundkeys[round], sizeof roundkeys[round]);
}
