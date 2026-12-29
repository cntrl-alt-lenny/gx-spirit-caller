#include "../../game/script_commands.h"
#include "../../game/script_jumps.h"

u32 gDuelEffectsMainModel53_Row103[] = {
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 9, 9, 9),
    SC_FLAG5(OPERAND_NUMBER, 0),
    SC_FLAG6(OPERAND_NUMBER, 1),
    SC_JUMP(gDuelEffectsMainModel53_Wait),
};
