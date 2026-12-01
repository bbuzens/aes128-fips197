#ifndef MC_MATRIX_COLUMN_PRODUCT_H
#define MC_MATRIX_COLUMN_PRODUCT_H

#include "aes_config.h"

/*
 * MCMatrixColumnProduct (FIPS-197 §5.1.3, équation 5.6) : remplace une colonne
 * par son produit avec la matrice de MixColumns, dans GF(2^8) :
 *
 *     | c'0 |   | 02 03 01 01 |   | c0 |
 *     | c'1 | = | 01 02 03 01 | . | c1 |
 *     | c'2 |   | 01 01 02 03 |   | c2 |
 *     | c'3 |   | 03 01 01 02 |   | c3 |
 *
 * Par exemple : c'0 = ({02} • c0) ^ ({03} • c1) ^ c2 ^ c3.
 */
/* La taille STATE_COL_SIZE vient de aes.h ; une colonne contient en fait STATE_ROW_SIZE octets (4 = 4). */
void MCMatrixColumnProduct(uint8_t colonne[STATE_COL_SIZE]);

#endif
