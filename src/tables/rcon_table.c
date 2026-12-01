#include "tables.h"

/*
 * Constantes de tour (FIPS-197 §5.2) : rcon[i] = x^i, puissances de x = {02} dans GF(2^8).
 * La clé du tour r (r = 1..10) utilise rcon[r - 1].
 */
const uint8_t rcon[10] = { 0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80, 0x1b, 0x36 };
