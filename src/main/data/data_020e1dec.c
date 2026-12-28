#include "game/script_commands.h"

extern u32 gDuelEffectsMainModel51Commands[];

u32 data_020e1dec[] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_EQ, 3, 1),
    SC_UNLOAD_MODEL,
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_NE, 2, 2),
    SC_JUMP(gDuelEffectsMainModel51Commands),
};
