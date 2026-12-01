#include "column_fill.h"
#include "rot_word.h"
#include "sub_word.h"
#include "tables.h"

void ColumnFill(uint8_t roundkeys[][STATE_ROW_SIZE][STATE_COL_SIZE], int round)
{
    uint8_t temp[AES_WORD_SIZE];

    /* Dernière colonne de la clé du tour précédent. */
    for (int row = 0; row < STATE_ROW_SIZE; row++)
        temp[row] = roundkeys[round - 1][row][STATE_COL_SIZE - 1];

    RotWord(temp);
    SubWord(temp);
    temp[0] ^= rcon[round - 1]; /* Rcon n'agit que sur le premier octet du mot */

    for (int row = 0; row < STATE_ROW_SIZE; row++)
        roundkeys[round][row][0] = roundkeys[round - 1][row][0] ^ temp[row];
}
