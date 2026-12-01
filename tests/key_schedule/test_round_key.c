#include <stdio.h>

#include "round_key.h"
#include "fips197_vectors.h"
#include "test_utils.h"

/* Extrait la clé du tour `round` des clés de tour de la FIPS-197 et la compare à l'attendu. */
static void check_round_key(const char *name, int round, const uint8_t expected[STATE_ROW_SIZE][STATE_COL_SIZE])
{
    uint8_t roundkeys[ROUND_COUNT + 1][STATE_ROW_SIZE][STATE_COL_SIZE];
    uint8_t roundkey[STATE_ROW_SIZE][STATE_COL_SIZE];

    fips_round_keys(roundkeys);
    GetRoundKey(roundkey, roundkeys, round);
    check_state(name, roundkey, expected);
}

int main(void)
{
    printf("== round_key ==\n");
    check_round_key("GetRoundKey : tour 0 = clé (FIPS-197 B)", 0, FIPS_KEY_STATE);
    check_round_key("GetRoundKey : tour 1 (FIPS-197 B)", 1, FIPS_ROUND1_KEY_STATE);
    check_round_key("GetRoundKey : tour 10 (FIPS-197 B)", ROUND_COUNT, FIPS_ROUND10_KEY_STATE);
    return test_report();
}
