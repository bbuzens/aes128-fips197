#ifndef OTHER_COLUMNS_FILL_H
#define OTHER_COLUMNS_FILL_H

#include "aes_config.h"

/*
 * OtherColumnsFill : remplit les colonnes 1 à 3 de la clé du tour `round` (1 <= round <= ROUND_COUNT).
 * C'est le cas i mod Nk != 0 de la FIPS-197 (§5.2, figure 11) : w[i] = w[i - 1] ^ w[i - Nk], soit
 *
 *     colonne c = colonne c - 1 de roundkeys[round] ^ colonne c de roundkeys[round - 1]
 *
 * La colonne 0 doit déjà avoir été remplie par ColumnFill.
 */
void OtherColumnsFill(uint8_t roundkeys[][STATE_ROW_SIZE][STATE_COL_SIZE], int round);

#endif
