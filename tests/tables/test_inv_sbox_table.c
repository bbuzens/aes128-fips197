#include <stdio.h>

#include "tables.h"
#include "sbox.h"
#include "test_utils.h"

/* FIPS-197 §5.3.2, figure 14 : quelques valeurs de la S-box inverse. */
static void test_inv_sbox_table_examples(void)
{
    check_byte("invsbox[{ed}] = {53}", invsbox[0xed], 0x53);
    check_byte("invsbox[{63}] = {00}", invsbox[0x63], 0x00);
    check_byte("invsbox[{00}] = {52}", invsbox[0x00], 0x52);
    check_byte("invsbox[{ff}] = {7d}", invsbox[0xff], 0x7d);
}

/* invsbox est la réciproque de la S-box, dans les deux sens. */
static void test_inv_sbox_table_is_inverse(void)
{
    bool inverse_after = true;
    bool inverse_before = true;

    for (int b = 0; b < 256; b++) {
        inverse_after  &= invsbox[SBox(b)] == b;
        inverse_before &= SBox(invsbox[b]) == b;
    }

    check_true("invsbox[S(b)] = b, pour tout b", inverse_after);
    check_true("S(invsbox[b]) = b, pour tout b", inverse_before);
}

int main(void)
{
    printf("== inv_sbox_table ==\n");
    test_inv_sbox_table_examples();
    test_inv_sbox_table_is_inverse();
    return test_report();
}
