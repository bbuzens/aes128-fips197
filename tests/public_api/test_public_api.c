/*
 * Test de l'interface du TP, écrit comme un programme utilisateur :
 * il n'inclut que "aes.h", est compilé avec -Iinclude seulement et lié à libaes.a.
 * Il n'utilise donc pas test_utils (qui dépend des en-têtes internes).
 * Chaque fonction et chaque table déclarée dans aes.h y est utilisée au moins une fois,
 * ce qui garantit qu'elle est bien définie dans la bibliothèque.
 */
#include <stdio.h>
#include <string.h>

#include "aes.h"

static int failures = 0;

static void check(const char *name, int condition)
{
    if (condition) {
        printf("[OK]   %s\n", name);
        return;
    }
    failures++;
    printf("[FAIL] %s\n", name);
}

/* FIPS-197 annexe B. */
static uint8_t key_b[DATA_SIZE] = {
    0x2b, 0x7e, 0x15, 0x16, 0x28, 0xae, 0xd2, 0xa6,
    0xab, 0xf7, 0x15, 0x88, 0x09, 0xcf, 0x4f, 0x3c,
};
static uint8_t plaintext_b[DATA_SIZE] = {
    0x32, 0x43, 0xf6, 0xa8, 0x88, 0x5a, 0x30, 0x8d,
    0x31, 0x31, 0x98, 0xa2, 0xe0, 0x37, 0x07, 0x34,
};
static const uint8_t ciphertext_b[DATA_SIZE] = {
    0x39, 0x25, 0x84, 0x1d, 0x02, 0xdc, 0x09, 0xfb,
    0xdc, 0x11, 0x85, 0x97, 0x19, 0x6a, 0x0b, 0x32,
};

static void test_aes_encrypt(void)
{
    /* FIPS-197 annexe C.1. */
    uint8_t key_c1[DATA_SIZE] = {
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
        0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f,
    };
    uint8_t plaintext_c1[DATA_SIZE] = {
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77,
        0x88, 0x99, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff,
    };
    static const uint8_t ciphertext_c1[DATA_SIZE] = {
        0x69, 0xc4, 0xe0, 0xd8, 0x6a, 0x7b, 0x04, 0x30,
        0xd8, 0xcd, 0xb7, 0x80, 0x70, 0xb4, 0xc5, 0x5a,
    };
    uint8_t ciphertext[DATA_SIZE];

    AESEncrypt(ciphertext, plaintext_b, key_b);
    check("AESEncrypt : FIPS-197 annexe B", memcmp(ciphertext, ciphertext_b, DATA_SIZE) == 0);

    AESEncrypt(ciphertext, plaintext_c1, key_c1);
    check("AESEncrypt : FIPS-197 annexe C.1", memcmp(ciphertext, ciphertext_c1, DATA_SIZE) == 0);
}

/* Les tours enchaînés à la main avec les fonctions de aes.h donnent le même chiffré qu'AESEncrypt. */
static void test_rounds_by_hand(void)
{
    uint8_t state[STATE_ROW_SIZE][STATE_COL_SIZE];
    uint8_t master_key[STATE_ROW_SIZE][STATE_COL_SIZE];
    uint8_t roundkeys[ROUND_COUNT + 1][STATE_ROW_SIZE][STATE_COL_SIZE];
    uint8_t roundkey[STATE_ROW_SIZE][STATE_COL_SIZE];
    uint8_t ciphertext[DATA_SIZE];

    MessageToState(state, plaintext_b);
    MessageToState(master_key, key_b);
    KeyGen(roundkeys, master_key);

    GetRoundKey(roundkey, roundkeys, 0);
    AddRoundKey(state, roundkey);
    for (int round = 1; round <= ROUND_COUNT; round++) {
        SubBytes(state);
        ShiftRows(state);
        if (round != ROUND_COUNT)
            MixColumns(state);
        GetRoundKey(roundkey, roundkeys, round);
        AddRoundKey(state, roundkey);
    }
    StateToMessage(ciphertext, state);

    check("Tours enchaînés avec les fonctions de aes.h = FIPS-197 annexe B",
          memcmp(ciphertext, ciphertext_b, DATA_SIZE) == 0);
}

/* KeyGen se décompose en ColumnFill puis OtherColumnsFill, tour par tour. */
static void test_key_gen_by_hand(void)
{
    uint8_t master_key[STATE_ROW_SIZE][STATE_COL_SIZE];
    uint8_t expected[ROUND_COUNT + 1][STATE_ROW_SIZE][STATE_COL_SIZE];
    uint8_t roundkeys[ROUND_COUNT + 1][STATE_ROW_SIZE][STATE_COL_SIZE];

    MessageToState(master_key, key_b);
    KeyGen(expected, master_key);

    memcpy(roundkeys[0], master_key, sizeof roundkeys[0]);
    for (int round = 1; round <= ROUND_COUNT; round++) {
        ColumnFill(roundkeys, round);
        OtherColumnsFill(roundkeys, round);
    }

    check("ColumnFill + OtherColumnsFill = KeyGen", memcmp(roundkeys, expected, sizeof expected) == 0);
    /* FIPS-197 annexe A.1 : w[43] = b6630ca6, dernière colonne de la clé du tour 10. */
    check("KeyGen : w[43] = b6630ca6 (FIPS-197 A.1)",
          expected[ROUND_COUNT][0][3] == 0xb6 && expected[ROUND_COUNT][1][3] == 0x63 &&
          expected[ROUND_COUNT][2][3] == 0x0c && expected[ROUND_COUNT][3][3] == 0xa6);
}

static void test_tables_and_gmul(void)
{
    uint8_t colonne[STATE_COL_SIZE] = { 0xd4, 0xbf, 0x5d, 0x30 };

    check("sboxtab[{53}] = {ed}", sboxtab[0x53] == 0xed);
    check("invsbox[{ed}] = {53}", invsbox[0xed] == 0x53);
    check("rcon[9] = {36}", rcon[9] == 0x36);
    check("gmul({57}, {83}) = {c1}", gmul(0x57, 0x83) == 0xc1);

    MCMatrixColumnProduct(colonne);
    check("MCMatrixColumnProduct(d4bf5d30) = 046681e5",
          colonne[0] == 0x04 && colonne[1] == 0x66 && colonne[2] == 0x81 && colonne[3] == 0xe5);
}

/* targeted_round est déclarée par aes.h : elle doit exister dans la bibliothèque. */
static void test_targeted_round(void)
{
    uint8_t saved = targeted_round;

    targeted_round = 5;
    check("targeted_round : variable définie et modifiable", targeted_round == 5);
    targeted_round = saved;
}

int main(void)
{
    printf("== public_api (aes.h + libaes.a) ==\n");
    test_aes_encrypt();
    test_rounds_by_hand();
    test_key_gen_by_hand();
    test_tables_and_gmul();
    test_targeted_round();

    if (failures) {
        printf("%d test(s) en échec\n\n", failures);
        return 1;
    }
    printf("Tous les tests passent\n\n");
    return 0;
}
