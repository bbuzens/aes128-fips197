#include <stdio.h>
#include <string.h>

#include "aes_encrypt.h"
#include "fips197_vectors.h"
#include "test_utils.h"

/* Chiffre le bloc et compare au chiffré attendu (copies locales : l'interface n'a pas de const). */
static void check_encryption(const char *name,
                             const uint8_t key_bytes[DATA_SIZE],
                             const uint8_t plaintext_bytes[DATA_SIZE],
                             const uint8_t expected[DATA_SIZE])
{
    uint8_t key[DATA_SIZE];
    uint8_t plaintext[DATA_SIZE];
    uint8_t ciphertext[DATA_SIZE];

    memcpy(key, key_bytes, DATA_SIZE);
    memcpy(plaintext, plaintext_bytes, DATA_SIZE);
    AESEncrypt(ciphertext, plaintext, key);
    check_bytes(name, ciphertext, expected, DATA_SIZE);
}

/* FIPS-197 annexe B : le vecteur suivi pas à pas depuis le début du projet. */
static void test_aes_encrypt_fips_appendix_b(void)
{
    check_encryption("AESEncrypt : FIPS-197 annexe B",
                     FIPS_KEY_BYTES, FIPS_PLAINTEXT_BYTES, FIPS_CIPHERTEXT_BYTES);
}

/* FIPS-197 annexe C.1 : un second vecteur officiel, indépendant du premier. */
static void test_aes_encrypt_fips_appendix_c1(void)
{
    check_encryption("AESEncrypt : FIPS-197 annexe C.1",
                     FIPS_C1_KEY_BYTES, FIPS_C1_PLAINTEXT_BYTES, FIPS_C1_CIPHERTEXT_BYTES);
}

/* Clé nulle et clair nul : valeur de référence obtenue avec OpenSSL (aes-128-ecb). */
static void test_aes_encrypt_all_zero(void)
{
    static const uint8_t zero[DATA_SIZE] = { 0 };
    static const uint8_t expected[DATA_SIZE] = {
        0x66, 0xe9, 0x4b, 0xd4, 0xef, 0x8a, 0x2c, 0x3b,
        0x88, 0x4c, 0xfa, 0x59, 0xca, 0x34, 0x2b, 0x2e,
    };

    check_encryption("AESEncrypt : clé nulle, clair nul", zero, zero, expected);
}

/* Le clair et la clé ne doivent pas être modifiés par le chiffrement. */
static void test_aes_encrypt_does_not_modify_inputs(void)
{
    uint8_t key[DATA_SIZE];
    uint8_t plaintext[DATA_SIZE];
    uint8_t ciphertext[DATA_SIZE];

    memcpy(key, FIPS_KEY_BYTES, DATA_SIZE);
    memcpy(plaintext, FIPS_PLAINTEXT_BYTES, DATA_SIZE);
    AESEncrypt(ciphertext, plaintext, key);
    check_bytes("AESEncrypt : clair inchangé", plaintext, FIPS_PLAINTEXT_BYTES, DATA_SIZE);
    check_bytes("AESEncrypt : clé inchangée", key, FIPS_KEY_BYTES, DATA_SIZE);
}

int main(void)
{
    printf("== aes_encrypt ==\n");
    test_aes_encrypt_fips_appendix_b();
    test_aes_encrypt_fips_appendix_c1();
    test_aes_encrypt_all_zero();
    test_aes_encrypt_does_not_modify_inputs();
    return test_report();
}
