#include "game/script_commands.h"

extern u32 data_020fbdc4[];

u32 data_020fbe24[] = {
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(data_020fbdc4),
};
