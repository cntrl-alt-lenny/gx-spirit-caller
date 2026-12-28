#include "game/script_commands.h"

extern u32 data_020fe384[];

u32 data_020fe3f8[] = {
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(data_020fe384),
};
