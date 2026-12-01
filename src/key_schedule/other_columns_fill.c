#include "other_columns_fill.h"

void OtherColumnsFill(uint8_t roundkeys[][STATE_ROW_SIZE][STATE_COL_SIZE], int round)
{
    /* De gauche à droite : chaque colonne utilise celle que l'on vient de calculer. */
    for (int column = 1; column < STATE_COL_SIZE; column++)
        for (int row = 0; row < STATE_ROW_SIZE; row++)
            roundkeys[round][row][column] = roundkeys[round][row][column - 1]
                                          ^ roundkeys[round - 1][row][column];
}
