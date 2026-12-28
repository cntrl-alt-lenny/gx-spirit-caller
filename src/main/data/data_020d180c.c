#include "game/script_commands.h"

extern int data_020d1870;
extern u32 data_020d1ae8[];
extern u32 data_020d1b98[];

u32 data_020d180c[] = {
    SC_CALL(data_020d1ae8),
    SC_CALL(data_020d1b98),
    SC_SET_POSITION(OPERAND_VALUE, 38, 39, 40),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 49, 1),
    SC_JUMP_IF(OPERAND_VALUE, SC_GE, 49, 44, 0, data_020d1870),
    SC_COPY(24, 44),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 24, -120),
    SC_JUMP_IF(OPERAND_VALUE, SC_EQ, 49, 24, 0, data_020d180c[21]),
    SC_JUMP(data_020d180c),

    /* data_020d1860 */
    SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 180, 0),
    SC_JUMP(data_020d180c),
};
