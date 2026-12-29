#include "../../game/script_commands.h"
#include "../../game/script_jumps.h"

u32 gDuelEffectsMainModel61To64_Wait[] = {
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(gDuelEffectsMainModel61To64_Scale),
};
