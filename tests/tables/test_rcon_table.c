#include <stdio.h>

#include "tables.h"
#include "rcon.h"
#include "test_utils.h"

/* rcon[i] doit être le premier octet de Rcon(i + 1), calculé par puissances de x. */
static void test_rcon_table_matches_computed_rcon(void)
{
    for (int i = 0; i < 10; i++) {
        uint8_t word[AES_WORD_SIZE];
        char name[64];

        Rcon(i + 1, word);
        snprintf(name, sizeof name, "rcon[%d] = Rcon(%d) = %02x", i, i + 1, word[0]);
        check_byte(name, rcon[i], word[0]);
    }
}

int main(void)
{
    printf("== rcon_table ==\n");
    test_rcon_table_matches_computed_rcon();
    return test_report();
}
