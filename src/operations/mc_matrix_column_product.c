#include <string.h>

#include "mc_matrix_column_product.h"
#include "gmul.h"

void MCMatrixColumnProduct(uint8_t colonne[AES_ROWS])
{
    /*
     * On travaille sur une copie de la colonne : chaque nouvel octet dépend
     * des 4 octets d'origine, qu'il ne faut pas écraser en cours de calcul.
     */
    uint8_t original_column[AES_ROWS];
    memcpy(original_column, colonne, sizeof original_column);

    /* Produit matrice x colonne : ligne de la matrice "scalaire" colonne d'origine. */
    for (int row = 0; row < AES_ROWS; row++) {
        uint8_t sum = 0;

        for (int k = 0; k < AES_ROWS; k++)
            sum ^= gmul(AES_MIX_COLUMNS_MATRIX[row][k], original_column[k]);

        colonne[row] = sum;
    }
}
