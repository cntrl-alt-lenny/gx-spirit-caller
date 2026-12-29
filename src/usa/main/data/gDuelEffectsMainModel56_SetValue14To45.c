#include "../../game/script_commands.h"
#include "../../game/script_jumps.h"

u32 gDuelEffectsMainModel56_SetValue14To45[] = {
    SC_SET(SCRIPT_SHARED_VALUES + 14, 45),
    SC_JUMP(gDuelEffectsMainModel56_Return),
};
