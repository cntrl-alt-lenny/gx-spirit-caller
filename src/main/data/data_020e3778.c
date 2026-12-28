#include "game/script_commands.h"
#include "game/script_jumps.h"

extern u32 data_020e3798[];

u32 data_020e3778[] = {
    SC_CALL(data_020e3798),
    SC_JUMP(data_020e3674),
};
