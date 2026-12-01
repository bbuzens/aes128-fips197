#include "mix_columns.h"
#include "mc_matrix_column_product.h"

void MixColumns(uint8_t state[AES_ROWS][AES_COLUMNS])
{
    for (int column = 0; column < AES_COLUMNS; column++) {
        /* L'état est rangé par lignes : la colonne est extraite, transformée, puis réécrite. */
        uint8_t colonne[AES_ROWS];

        for (int row = 0; row < AES_ROWS; row++)
            colonne[row] = state[row][column];

        MCMatrixColumnProduct(colonne);

        for (int row = 0; row < AES_ROWS; row++)
            state[row][column] = colonne[row];
    }
}
