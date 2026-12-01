#ifndef AES_ENCRYPT_H
#define AES_ENCRYPT_H

#include "aes_config.h"

/*
 * AESEncrypt (FIPS-197 §5.1, Cipher) : chiffre un bloc de 16 octets avec une clé de 16 octets.
 *
 *     state = plaintext, master_key = key (rangés en états)
 *     KeyGen(roundkeys, master_key)
 *     AddRoundKey(state, roundkeys[0])
 *     pour round = 1 .. ROUND_COUNT-1 :
 *         SubBytes, ShiftRows, MixColumns, AddRoundKey(roundkeys[round])
 *     dernier tour (round = ROUND_COUNT), sans MixColumns :
 *         SubBytes, ShiftRows, AddRoundKey(roundkeys[ROUND_COUNT])
 *     ciphertext = state
 *
 * plaintext et key ne sont pas modifiés.
 */
void AESEncrypt(uint8_t ciphertext[DATA_SIZE], uint8_t plaintext[DATA_SIZE], uint8_t key[DATA_SIZE]);

/*
 * Tour visé par le déclenchement (trigger), déclaré par l'interface du TP.
 * Son usage n'est pas encore connu : il est défini mais pas utilisé par AESEncrypt.
 */
extern uint8_t targeted_round;

#endif
