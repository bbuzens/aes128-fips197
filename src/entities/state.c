#include "state.h"

void MessageToState(uint8_t state[STATE_ROW_SIZE][STATE_COL_SIZE], uint8_t message[DATA_SIZE])
{
    for (int column = 0; column < STATE_COL_SIZE; column++)
        for (int row = 0; row < STATE_ROW_SIZE; row++)
            state[row][column] = message[row + STATE_ROW_SIZE * column];
}

void StateToMessage(uint8_t message[DATA_SIZE], uint8_t state[STATE_ROW_SIZE][STATE_COL_SIZE])
{
    for (int column = 0; column < STATE_COL_SIZE; column++)
        for (int row = 0; row < STATE_ROW_SIZE; row++)
            message[row + STATE_ROW_SIZE * column] = state[row][column];
}
