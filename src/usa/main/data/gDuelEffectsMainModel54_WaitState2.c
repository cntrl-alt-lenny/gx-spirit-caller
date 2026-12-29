#include "../../game/script_commands.h"

extern u32 gDuelEffectsMainModel54_State2[];

u32 gDuelEffectsMainModel54_WaitState2[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 2, 2, 0, gDuelEffectsMainModel54_State2),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(gDuelEffectsMainModel54_WaitState2),
};
