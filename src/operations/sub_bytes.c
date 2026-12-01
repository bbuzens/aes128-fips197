#include "sub_bytes.h"
#include "tables.h"

/* La S-box est lue dans la table sboxtab, imposée par l'interface du TP. */
void SubBytes(uint8_t state[STATE_ROW_SIZE][STATE_COL_SIZE])
{
    for (int row = 0; row < STATE_ROW_SIZE; row++)
        for (int column = 0; column < STATE_COL_SIZE; column++)
            state[row][column] = sboxtab[state[row][column]];
}
