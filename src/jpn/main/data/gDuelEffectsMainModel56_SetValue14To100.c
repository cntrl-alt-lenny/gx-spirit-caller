#include "../../game/script_commands.h"
#include "../../game/script_jumps.h"

u32 gDuelEffectsMainModel56_SetValue14To100[] = {
    SC_SET(SCRIPT_SHARED_VALUES + 14, 100),
    SC_JUMP(gDuelEffectsMainModel56_Return),
};
