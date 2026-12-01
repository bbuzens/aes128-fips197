#include <string.h>

#include "shift_rows.h"

void ShiftRows(uint8_t state[STATE_ROW_SIZE][STATE_COL_SIZE])
{
    for (int row = 0; row < STATE_ROW_SIZE; row++) {
        /*
         * On travaille sur une copie de la ligne : en écrivant directement dans l'état,
         * on écraserait des octets qui n'ont pas encore été déplacés.
         */
        uint8_t original_row[STATE_COL_SIZE];
        memcpy(original_row, state[row], sizeof original_row);

        int shift = row; /* la ligne r est décalée de r cases */

        for (int column = 0; column < STATE_COL_SIZE; column++)
            state[row][column] = original_row[(column + shift) % STATE_COL_SIZE];
    }
}
