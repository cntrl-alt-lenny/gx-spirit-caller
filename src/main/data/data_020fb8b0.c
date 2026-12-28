#include "game/script_commands.h"

extern u32 data_020fb87c[];

u32 data_020fb8b0[] = {
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(data_020fb87c),
};
