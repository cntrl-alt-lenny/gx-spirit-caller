#include "game/script_commands.h"

extern u32 data_020f9948[];

u32 data_020f99f4[] = {
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(data_020f9948),
};
