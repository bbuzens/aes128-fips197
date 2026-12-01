#include <stdio.h>
#include <string.h>

#include "other_columns_fill.h"
#include "fips197_vectors.h"
#include "test_utils.h"

/*
 * Part des clés de tour de la FIPS-197, efface les colonnes 1 à 3 de la clé du tour `round`
 * (la colonne 0 est conservée), les recalcule et compare la clé entière à l'attendu.
 */
static void check_other_columns_fill(int round)
{
    uint8_t roundkeys[ROUND_COUNT + 1][STATE_ROW_SIZE][STATE_COL_SIZE];
    uint8_t expected[ROUND_COUNT + 1][STATE_ROW_SIZE][STATE_COL_SIZE];
    char name[64];

    fips_round_keys(roundkeys);
    fips_round_keys(expected);
    for (int row = 0; row < STATE_ROW_SIZE; row++)
        for (int column = 1; column < STATE_COL_SIZE; column++)
            roundkeys[round][row][column] = 0;

    OtherColumnsFill(roundkeys, round);
    snprintf(name, sizeof name, "OtherColumnsFill : clé du tour %d (FIPS-197 A.1)", round);
    check_state(name, roundkeys[round], expected[round]);
}

int main(void)
{
    printf("== other_columns_fill ==\n");
    for (int round = 1; round <= ROUND_COUNT; round++)
        check_other_columns_fill(round);
    return test_report();
}
