#include "game/script_commands.h"
#include "game/script_jumps.h"

extern u32 data_020e2420[];

u32 data_020e2404[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 2, 2, 0, data_020e2420),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(data_020e2404),
};
