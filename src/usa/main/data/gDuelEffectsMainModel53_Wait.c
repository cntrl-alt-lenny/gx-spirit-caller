#include "../../game/script_commands.h"
#include "../../game/script_jumps.h"

extern u32 gDuelEffectsMainModel53_State2[];

u32 gDuelEffectsMainModel53_Wait[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 2, 2, 0, gDuelEffectsMainModel53_State2),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(gDuelEffectsMainModel53_Wait),
};
