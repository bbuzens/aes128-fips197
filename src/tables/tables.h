#ifndef TABLES_H
#define TABLES_H

#include "aes_config.h"

/*
 * Tables précalculées exigées par l'interface du TP (aes.h).
 * Elles sont écrites en dur ; les tests vérifient qu'elles coïncident avec
 * les valeurs calculées (SBox, Rcon), qui restent la référence.
 */

/* sboxtab[b] = S(b) (FIPS-197 §5.1.1, figure 7). */
extern const uint8_t sboxtab[256];

/* invsbox[b] = S^-1(b) (FIPS-197 §5.3.2, figure 14) : invsbox[sboxtab[b]] = b. */
extern const uint8_t invsbox[256];

/* rcon[i] = x^i dans GF(2^8) : premier octet de Rcon(i + 1) (FIPS-197 §5.2). */
extern const uint8_t rcon[10];

#endif
