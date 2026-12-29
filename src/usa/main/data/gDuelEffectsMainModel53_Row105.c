#include "../../game/script_commands.h"
#include "../../game/script_jumps.h"

u32 gDuelEffectsMainModel53_Row105[] = {
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 9, 9, 9),
    SC_FLAG5(OPERAND_NUMBER, 0),
    SC_JUMP(gDuelEffectsMainModel53_Wait),
};
