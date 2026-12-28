#include "game/script_commands.h"

extern u32 data_020fbbd4[];

u32 data_020fbc48[] = {
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(data_020fbbd4),
};
