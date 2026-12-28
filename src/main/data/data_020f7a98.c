#include "game/script_commands.h"

extern unsigned char data_020f7ad8[];
extern u32 data_020f7af4[];

u32 data_020f7a98[16] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 2, 0, 0, data_020f7a98[9]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 2, 1, 0, data_020f7ad8),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 2, 2, 0, data_020f7af4),

    SC_SET_TARGET(OPERAND_NUMBER, 32, 40, -48),
    SC_SET_EYE(OPERAND_NUMBER, 32, 40, 64),
    SC_RETURN,
};
