#include "game/script_commands.h"

extern u32 data_020e2974[];

u32 data_020e2958[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 2, 2, 0, data_020e2974),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(data_020e2958),
};
