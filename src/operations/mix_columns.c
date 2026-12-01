#include "mix_columns.h"
#include "mc_matrix_column_product.h"

void MixColumns(uint8_t state[STATE_ROW_SIZE][STATE_COL_SIZE])
{
    for (int column = 0; column < STATE_COL_SIZE; column++) {
        /* L'état est rangé par lignes : la colonne est extraite, transformée, puis réécrite. */
        uint8_t colonne[STATE_ROW_SIZE];

        for (int row = 0; row < STATE_ROW_SIZE; row++)
            colonne[row] = state[row][column];

        MCMatrixColumnProduct(colonne);

        for (int row = 0; row < STATE_ROW_SIZE; row++)
            state[row][column] = colonne[row];
    }
}
