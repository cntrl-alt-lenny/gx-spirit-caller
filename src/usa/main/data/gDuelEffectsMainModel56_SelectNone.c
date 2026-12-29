#include "../../game/script_commands.h"
#include "../../game/script_jumps.h"

u32 gDuelEffectsMainModel56_SelectNone[] = {
    SC_SET(SCRIPT_SHARED_VALUES + 14, -1),
    SC_JUMP(gDuelEffectsMainModel56_Return),
};
