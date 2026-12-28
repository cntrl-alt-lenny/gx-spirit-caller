#include "game/script_commands.h"

extern int data_020d4d50;
extern u32 data_020d4fc8[];
extern u32 data_020d5078[];

u32 data_020d4cec[] = {
    SC_CALL(data_020d4fc8),
    SC_CALL(data_020d5078),
    SC_SET_POSITION(OPERAND_VALUE, 38, 39, 40),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 49, 1),
    SC_JUMP_IF(OPERAND_VALUE, SC_GE, 49, 44, 0, data_020d4d50),
    SC_COPY(24, 44),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 24, -120),
    SC_JUMP_IF(OPERAND_VALUE, SC_EQ, 49, 24, 0, data_020d4cec[21]),
    SC_JUMP(data_020d4cec),

    /* data_020d4d40 */
    SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 180, 0),
    SC_JUMP(data_020d4cec),
};
