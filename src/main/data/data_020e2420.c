#include "game/script_commands.h"
#include "game/script_jumps.h"

extern u32 data_020e2430[];

u32 data_020e2420[] = {
    SC_CALL(data_020e2430),
    SC_JUMP(data_020e2404),
};
