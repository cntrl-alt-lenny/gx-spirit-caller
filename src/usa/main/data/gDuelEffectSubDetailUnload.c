#include "../../game/script_commands.h"
#include "../../game/script_fragments.h"

u32 gDuelEffectSubDetailUnload[5] = {
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 1, -2),
    SC_UNLOAD_MODEL,
    SC_WAIT(OPERAND_NUMBER, 3),
    SC_RETURN,
};
