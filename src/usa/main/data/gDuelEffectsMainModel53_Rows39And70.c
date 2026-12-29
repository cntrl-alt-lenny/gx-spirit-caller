#include "../../game/script_commands.h"
#include "../../game/script_jumps.h"

u32 gDuelEffectsMainModel53_Rows39And70[] = {
    SC_LIGHTS(OPERAND_NUMBER, OPERAND_NUMBER, -1, 0),
    SC_LIGHTS(OPERAND_NUMBER, OPERAND_NUMBER, 1, 1),
    SC_FLAG5(OPERAND_NUMBER, 0),
    SC_FLAG6(OPERAND_NUMBER, 1),
    SC_JUMP(gDuelEffectsMainModel53_Wait),
};
