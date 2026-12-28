#include "game/script_commands.h"

extern u32 data_020e2430[];
extern u32 data_020e2958[];

u32 data_020e2974[] = {
    SC_CALL(data_020e2430),
    SC_JUMP(data_020e2958),
};
