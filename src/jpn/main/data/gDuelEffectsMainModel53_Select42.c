#include "../../game/script_commands.h"
#include "../../game/script_jumps.h"

u32 gDuelEffectsMainModel53_Select42[] = {
    SC_SET(SCRIPT_SHARED_VALUES + 14, 42),
    SC_JUMP(gDuelEffectsMainModel53_Return),
};
