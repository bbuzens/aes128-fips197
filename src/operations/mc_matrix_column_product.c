#include <string.h>

#include "mc_matrix_column_product.h"
#include "gmul.h"

void MCMatrixColumnProduct(uint8_t colonne[STATE_COL_SIZE])
{
    /*
     * On travaille sur une copie de la colonne : chaque nouvel octet dépend
     * des 4 octets d'origine, qu'il ne faut pas écraser en cours de calcul.
     */
    uint8_t original_column[STATE_ROW_SIZE];
    memcpy(original_column, colonne, sizeof original_column);

    /* Produit matrice x colonne : ligne de la matrice "scalaire" colonne d'origine. */
    for (int row = 0; row < STATE_ROW_SIZE; row++) {
        uint8_t sum = 0;

        for (int k = 0; k < STATE_ROW_SIZE; k++)
            sum ^= gmul(AES_MIX_COLUMNS_MATRIX[row][k], original_column[k]);

        colonne[row] = sum;
    }
}
