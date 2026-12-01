#include <stdio.h>
#include <string.h>

#include "column_fill.h"
#include "fips197_vectors.h"
#include "test_utils.h"

/*
 * Part des clés de tour de la FIPS-197, efface la clé du tour `round`, la recalcule
 * avec ColumnFill et compare sa colonne 0 au mot w[4.round] de l'annexe A.1.
 */
static void check_column_fill(int round)
{
    uint8_t roundkeys[ROUND_COUNT + 1][STATE_ROW_SIZE][STATE_COL_SIZE];
    uint8_t column[STATE_ROW_SIZE];
    char name[64];

    fips_round_keys(roundkeys);
    memset(roundkeys[round], 0, sizeof roundkeys[round]);
    ColumnFill(roundkeys, round);

    for (int row = 0; row < STATE_ROW_SIZE; row++)
        column[row] = roundkeys[round][row][0];

    snprintf(name, sizeof name, "ColumnFill : tour %d, colonne 0 = w[%d] (FIPS-197 A.1)", round, AES_NB * round);
    check_bytes(name, column, FIPS_EXPANDED_KEY[AES_NB * round], STATE_ROW_SIZE);
}

/* ColumnFill ne touche que la colonne 0 : les colonnes 1 à 3 restent telles quelles. */
static void test_column_fill_only_first_column(void)
{
    uint8_t roundkeys[ROUND_COUNT + 1][STATE_ROW_SIZE][STATE_COL_SIZE];
    bool untouched = true;

    fips_round_keys(roundkeys);
    memset(roundkeys[1], 0xaa, sizeof roundkeys[1]);
    ColumnFill(roundkeys, 1);

    for (int row = 0; row < STATE_ROW_SIZE; row++)
        for (int column = 1; column < STATE_COL_SIZE; column++)
            untouched &= roundkeys[1][row][column] == 0xaa;

    check_true("ColumnFill : colonnes 1 à 3 inchangées", untouched);
}

int main(void)
{
    printf("== column_fill ==\n");
    for (int round = 1; round <= ROUND_COUNT; round++)
        check_column_fill(round);
    test_column_fill_only_first_column();
    return test_report();
}
