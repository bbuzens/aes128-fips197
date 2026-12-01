#include <string.h>

#include "key_gen.h"
#include "column_fill.h"
#include "other_columns_fill.h"

void KeyGen(uint8_t roundkeys[][STATE_ROW_SIZE][STATE_COL_SIZE],
            uint8_t master_key[STATE_ROW_SIZE][STATE_COL_SIZE])
{
    /* La clé du tour 0 est la clé maître. */
    memcpy(roundkeys[0], master_key, sizeof roundkeys[0]);

    /* Chaque clé de tour se déduit de la précédente. */
    for (int round = 1; round <= ROUND_COUNT; round++) {
        ColumnFill(roundkeys, round);
        OtherColumnsFill(roundkeys, round);
    }
}
