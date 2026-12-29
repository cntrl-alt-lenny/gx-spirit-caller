#include "../../game/script_commands.h"
#include "../../game/script_jumps.h"

u32 gDuelEffectsMainModel54And55_Select75[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 0, 0, gDuelEffectsMainModel54And55_Return),
    SC_SET(46, 75),
    SC_JUMP(gDuelEffectsMainModel54And55_Return),
};
