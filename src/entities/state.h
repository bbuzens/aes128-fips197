#ifndef STATE_H
#define STATE_H

#include "aes_config.h"

/* Range un bloc de 16 octets dans l'état, colonne par colonne (FIPS-197 §3.4) : message[r + 4c] -> state[r][c]. */
void MessageToState(uint8_t state[STATE_ROW_SIZE][STATE_COL_SIZE], uint8_t message[DATA_SIZE]);

/* Opération inverse : relit l'état colonne par colonne vers un bloc de 16 octets. */
void StateToMessage(uint8_t message[DATA_SIZE], uint8_t state[STATE_ROW_SIZE][STATE_COL_SIZE]);

#endif
