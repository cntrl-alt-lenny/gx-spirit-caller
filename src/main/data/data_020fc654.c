#include "game/script_commands.h"

extern u32 data_020fc5e4[];

u32 data_020fc654[] = {
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(data_020fc5e4),
};
