#ifndef COLUMN_FILL_H
#define COLUMN_FILL_H

#include "aes_config.h"

/*
 * ColumnFill : remplit la première colonne de la clé du tour `round` (1 <= round <= ROUND_COUNT)
 * à partir de la clé du tour précédent. C'est le cas i mod Nk = 0 de la FIPS-197 (§5.2, figure 11),
 * le mot w[4.round] étant la colonne 0 de roundkeys[round] :
 *
 *     temp      = SubWord(RotWord(colonne 3 de roundkeys[round - 1])) ^ [rcon[round - 1], 00, 00, 00]
 *     colonne 0 = colonne 0 de roundkeys[round - 1] ^ temp
 */
void ColumnFill(uint8_t roundkeys[][STATE_ROW_SIZE][STATE_COL_SIZE], int round);

#endif
