#include <stdio.h>
#include <string.h>

#include "key_gen.h"
#include "fips197_vectors.h"
#include "test_utils.h"

/* Calcule les clés de tour à partir de la clé de la FIPS-197 (annexes A.1 et B). */
static void fips_key_gen(uint8_t roundkeys[ROUND_COUNT + 1][STATE_ROW_SIZE][STATE_COL_SIZE])
{
    uint8_t master_key[STATE_ROW_SIZE][STATE_COL_SIZE];

    memcpy(master_key, FIPS_KEY_STATE, sizeof master_key);
    KeyGen(roundkeys, master_key);
}

/* Exemples de l'annexe B : clés des tours 0, 1 et 10. */
static void test_key_gen_fips_examples(void)
{
    uint8_t roundkeys[ROUND_COUNT + 1][STATE_ROW_SIZE][STATE_COL_SIZE];

    fips_key_gen(roundkeys);
    check_state("KeyGen : tour 0 = clé maître (FIPS-197 B)", roundkeys[0], FIPS_KEY_STATE);
    check_state("KeyGen : tour 1 (FIPS-197 B)", roundkeys[1], FIPS_ROUND1_KEY_STATE);
    check_state("KeyGen : tour 10 (FIPS-197 B)", roundkeys[ROUND_COUNT], FIPS_ROUND10_KEY_STATE);
}

/* Annexe A.1 : les 11 clés de tour, comparées une par une pour localiser une erreur éventuelle. */
static void test_key_gen_all_rounds(void)
{
    uint8_t roundkeys[ROUND_COUNT + 1][STATE_ROW_SIZE][STATE_COL_SIZE];
    uint8_t expected[ROUND_COUNT + 1][STATE_ROW_SIZE][STATE_COL_SIZE];

    fips_key_gen(roundkeys);
    fips_round_keys(expected);
    for (int round = 0; round <= ROUND_COUNT; round++) {
        char name[64];
        snprintf(name, sizeof name, "KeyGen : clé du tour %d (FIPS-197 A.1)", round);
        check_state(name, roundkeys[round], expected[round]);
    }
}

/* La clé maître ne doit pas être modifiée. */
static void test_key_gen_does_not_modify_master_key(void)
{
    uint8_t roundkeys[ROUND_COUNT + 1][STATE_ROW_SIZE][STATE_COL_SIZE];
    uint8_t master_key[STATE_ROW_SIZE][STATE_COL_SIZE];

    memcpy(master_key, FIPS_KEY_STATE, sizeof master_key);
    KeyGen(roundkeys, master_key);
    check_state("KeyGen : clé maître inchangée", master_key, FIPS_KEY_STATE);
}

int main(void)
{
    printf("== key_gen ==\n");
    test_key_gen_fips_examples();
    test_key_gen_all_rounds();
    test_key_gen_does_not_modify_master_key();
    return test_report();
}
