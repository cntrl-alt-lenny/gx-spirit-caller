#include "game/script_commands.h"

extern u32 data_020f9020[];

u32 data_020f8ff4[11] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x800, 0, data_020f8ff4[7]),
    SC_CALL(data_020f9020),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xf7ff),

    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(data_020f8ff4),
    SC_RETURN,
};
