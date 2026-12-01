#include <stdio.h>

#include "tables.h"
#include "sbox.h"
#include "fips197_vectors.h"
#include "test_utils.h"

/* FIPS-197 §5.1.1 : exemple du texte et valeurs remarquables. */
static void test_sbox_table_examples(void)
{
    check_byte("sboxtab[{53}] = {ed}", sboxtab[0x53], 0xed);
    check_byte("sboxtab[{00}] = {63}", sboxtab[0x00], 0x63);
    check_byte("sboxtab[{ff}] = {16}", sboxtab[0xff], 0x16);
}

/* La table écrite en dur doit être identique à la figure 7 de la FIPS-197. */
static void test_sbox_table_matches_fips_figure(void)
{
    bool same = true;

    for (int x = 0; x < 16; x++)
        for (int y = 0; y < 16; y++)
            same &= sboxtab[x << 4 | y] == FIPS_SBOX[x][y];

    check_true("sboxtab identique à la figure 7 (256 valeurs)", same);
}

/* ... et à la S-box calculée (inverse dans GF(2^8) puis transformation affine). */
static void test_sbox_table_matches_computed_sbox(void)
{
    bool same = true;

    for (int b = 0; b < 256; b++)
        same &= sboxtab[b] == SBox(b);

    check_true("sboxtab[b] = SBox(b), pour tout b", same);
}

int main(void)
{
    printf("== sbox_table ==\n");
    test_sbox_table_examples();
    test_sbox_table_matches_fips_figure();
    test_sbox_table_matches_computed_sbox();
    return test_report();
}
