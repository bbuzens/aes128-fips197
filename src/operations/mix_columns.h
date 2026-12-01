#ifndef MIX_COLUMNS_H
#define MIX_COLUMNS_H

#include "aes_config.h"

/*
 * MixColumns (FIPS-197 §5.1.3) : chaque colonne de l'état est multipliée par une matrice fixe,
 * les additions étant des XOR et les multiplications des produits dans GF(2^8) :
 *
 *     | s'0 |   | 02 03 01 01 |   | s0 |
 *     | s'1 | = | 01 02 03 01 | . | s1 |
 *     | s'2 |   | 01 01 02 03 |   | s2 |
 *     | s'3 |   | 03 01 01 02 |   | s3 |
 *
 * Chaque colonne est transformée par MCMatrixColumnProduct.
 */
void MixColumns(uint8_t state[STATE_ROW_SIZE][STATE_COL_SIZE]);

#endif
