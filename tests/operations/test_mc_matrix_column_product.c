#include <stdio.h>

#include "mc_matrix_column_product.h"
#include "test_utils.h"

/* Calcule le produit d'une colonne et le compare à la colonne attendue. */
static void check_column(const char *name, const uint8_t input[STATE_ROW_SIZE], const uint8_t expected[STATE_ROW_SIZE])
{
    uint8_t colonne[STATE_ROW_SIZE];

    for (int row = 0; row < STATE_ROW_SIZE; row++)
        colonne[row] = input[row];

    MCMatrixColumnProduct(colonne);
    check_bytes(name, colonne, expected, STATE_ROW_SIZE);
}

/* FIPS-197 annexe B, tour 1 : première colonne avant et après MixColumns. */
static void test_mc_column_fips_round1(void)
{
    static const uint8_t input[STATE_ROW_SIZE] = { 0xd4, 0xbf, 0x5d, 0x30 };
    static const uint8_t expected[STATE_ROW_SIZE] = { 0x04, 0x66, 0x81, 0xe5 };

    check_column("MCMatrixColumnProduct : d4bf5d30 -> 046681e5 (FIPS-197 B)", input, expected);
}

/* Colonnes de test classiques. */
static void test_mc_column_known_columns(void)
{
    static const uint8_t input1[STATE_ROW_SIZE] = { 0xdb, 0x13, 0x53, 0x45 };
    static const uint8_t expected1[STATE_ROW_SIZE] = { 0x8e, 0x4d, 0xa1, 0xbc };
    static const uint8_t input2[STATE_ROW_SIZE] = { 0xf2, 0x0a, 0x22, 0x5c };
    static const uint8_t expected2[STATE_ROW_SIZE] = { 0x9f, 0xdc, 0x58, 0x9d };

    check_column("MCMatrixColumnProduct : db135345 -> 8e4da1bc", input1, expected1);
    check_column("MCMatrixColumnProduct : f20a225c -> 9fdc589d", input2, expected2);
}

/* Une colonne de 4 octets identiques est inchangée ({02} ^ {03} ^ {01} ^ {01} = {01}). */
static void test_mc_column_constant(void)
{
    static const uint8_t column[STATE_ROW_SIZE] = { 0xc6, 0xc6, 0xc6, 0xc6 };

    check_column("MCMatrixColumnProduct : colonne constante inchangée", column, column);
}

int main(void)
{
    printf("== mc_matrix_column_product ==\n");
    test_mc_column_fips_round1();
    test_mc_column_known_columns();
    test_mc_column_constant();
    return test_report();
}
