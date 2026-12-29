#include "../../game/script_commands.h"
#include "../../game/script_jumps.h"

u32 gDuelEffectsMainModel57To60_Wait[] = {
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(gDuelEffectsMainModel57To60_Scale),
};
