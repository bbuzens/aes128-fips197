#ifndef ROUND_KEY_H
#define ROUND_KEY_H

#include "aes_config.h"

/*
 * GetRoundKey : recopie dans roundkey la clé du tour `round` (0 <= round <= ROUND_COUNT),
 * prise parmi les clés de tour produites par KeyGen.
 */
void GetRoundKey(uint8_t roundkey[STATE_ROW_SIZE][STATE_COL_SIZE],
                 uint8_t roundkeys[][STATE_ROW_SIZE][STATE_COL_SIZE],
                 int round);

#endif
