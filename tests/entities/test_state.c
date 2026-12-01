#include <stdio.h>
#include <string.h>

#include "state.h"
#include "fips197_vectors.h"
#include "test_utils.h"

/* Le bloc doit être rangé colonne par colonne : message[r + 4c] -> state[r][c]. */
static void test_message_to_state(void)
{
    uint8_t message[DATA_SIZE];
    uint8_t state[STATE_ROW_SIZE][STATE_COL_SIZE];

    memcpy(message, FIPS_PLAINTEXT_BYTES, sizeof message);
    MessageToState(state, message);
    check_state("MessageToState : clair FIPS-197 B", state, FIPS_PLAINTEXT_STATE);
}

static void test_state_to_message(void)
{
    uint8_t state[STATE_ROW_SIZE][STATE_COL_SIZE];
    uint8_t message[DATA_SIZE];

    memcpy(state, FIPS_PLAINTEXT_STATE, sizeof state);
    StateToMessage(message, state);
    check_bytes("StateToMessage : clair FIPS-197 B", message, FIPS_PLAINTEXT_BYTES, DATA_SIZE);
}

/* Les deux conversions sont inverses l'une de l'autre. */
static void test_round_trip(void)
{
    uint8_t message[DATA_SIZE];
    uint8_t state[STATE_ROW_SIZE][STATE_COL_SIZE];
    uint8_t out[DATA_SIZE];

    memcpy(message, FIPS_PLAINTEXT_BYTES, sizeof message);
    MessageToState(state, message);
    StateToMessage(out, state);
    check_bytes("MessageToState puis StateToMessage : aller-retour", out, FIPS_PLAINTEXT_BYTES, DATA_SIZE);
}

int main(void)
{
    printf("== state ==\n");
    test_message_to_state();
    test_state_to_message();
    test_round_trip();
    return test_report();
}
