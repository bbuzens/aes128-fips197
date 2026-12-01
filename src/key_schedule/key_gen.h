#ifndef KEY_GEN_H
#define KEY_GEN_H

#include "aes_config.h"

/*
 * KeyGen (FIPS-197 §5.2, KeyExpansion) : calcule les ROUND_COUNT + 1 = 11 clés de tour,
 * chacune sous forme d'état 4x4 (le mot w[4r + c] est la colonne c de roundkeys[r]).
 *
 *   - roundkeys[0] : la clé maître, recopiée ;
 *   - pour round = 1 .. ROUND_COUNT : ColumnFill puis OtherColumnsFill.
 *
 * master_key est la clé déjà rangée en état (voir MessageToState).
 * roundkeys doit pouvoir contenir ROUND_COUNT + 1 états.
 *
 * Limite : seul le cas AES-128 (Nk = 4, une clé de tour = Nk mots) est implémenté.
 */
void KeyGen(uint8_t roundkeys[][STATE_ROW_SIZE][STATE_COL_SIZE],
            uint8_t master_key[STATE_ROW_SIZE][STATE_COL_SIZE]);

#endif
