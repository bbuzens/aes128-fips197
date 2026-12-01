#include "sub_bytes.h"
#include "tables.h"

/* La S-box est lue dans la table sboxtab, imposée par l'interface du TP. */
void SubBytes(uint8_t state[AES_ROWS][AES_COLUMNS])
{
    for (int row = 0; row < AES_ROWS; row++)
        for (int column = 0; column < AES_COLUMNS; column++)
            state[row][column] = sboxtab[state[row][column]];
}
