#include "aes_encrypt.h"
#include "add_round_key.h"
#include "key_gen.h"
#include "mix_columns.h"
#include "shift_rows.h"
#include "state.h"
#include "sub_bytes.h"

/* Défini pour satisfaire l'interface du TP ; pas encore utilisé (voir aes_encrypt.h). */
uint8_t targeted_round = 0;

void AESEncrypt(uint8_t ciphertext[DATA_SIZE], uint8_t plaintext[DATA_SIZE], uint8_t key[DATA_SIZE])
{
    uint8_t state[STATE_ROW_SIZE][STATE_COL_SIZE];
    uint8_t master_key[STATE_ROW_SIZE][STATE_COL_SIZE];
    uint8_t roundkeys[ROUND_COUNT + 1][STATE_ROW_SIZE][STATE_COL_SIZE];

    MessageToState(state, plaintext);
    MessageToState(master_key, key);
    KeyGen(roundkeys, master_key);

    /* Tour 0 : uniquement l'ajout de la clé initiale. */
    AddRoundKey(state, roundkeys[0]);

    /* Tours 1 à ROUND_COUNT-1 : les quatre transformations. */
    for (int round = 1; round < ROUND_COUNT; round++) {
        SubBytes(state);
        ShiftRows(state);
        MixColumns(state);
        AddRoundKey(state, roundkeys[round]);
    }

    /* Dernier tour : sans MixColumns. */
    SubBytes(state);
    ShiftRows(state);
    AddRoundKey(state, roundkeys[ROUND_COUNT]);

    StateToMessage(ciphertext, state);
}
