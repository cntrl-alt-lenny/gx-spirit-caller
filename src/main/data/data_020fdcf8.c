#include "game/script_commands.h"
#include "game/script_jumps.h"

u32 data_020fdcf8[34] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 0, 0x40, 0, data_020fdcf8[17]),
    SC_ANIMATION_MODES(OPERAND_VALUE, 0, 45, 0),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 45, 1),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 40, 0, data_020fdcf8[28]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_LT, 45, 370, 0, data_020fdcf8),
    SC_SET(45, 70),
    SC_JUMP(data_020fdcf8),

    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_MOVE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 4, 0),
    SC_ANIMATION_MODES(OPERAND_NUMBER, 2, 0, 0),
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 0, 0x40),
    SC_SHOW_MODEL(OPERAND_NUMBER, 1),
    SC_JUMP(data_020fdcd0),

    SC_MOVE(OPERAND_NUMBER, SC_ASYNC, 30, 54, 4, 0),
    SC_JUMP(data_020fdcf8),
    0, /* Unexplained trailing word. */
};
