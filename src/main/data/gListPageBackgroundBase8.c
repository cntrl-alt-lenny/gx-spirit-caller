#include "game/script_commands.h"

extern u32 data_020f90c8[];

u32 gListPageBackgroundBase8[] = {
    SC_SET(44, 8),
    SC_JUMP(data_020f90c8),
};
