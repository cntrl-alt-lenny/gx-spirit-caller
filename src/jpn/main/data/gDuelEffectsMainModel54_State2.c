#include "../../game/duel_scripts.h"
#include "../../game/script_commands.h"

u32 gDuelEffectsMainModel54_State2[] = {
    SC_CALL(gDuelEffectsMainModelVisibilityCommands),
    SC_JUMP(gDuelEffectsMainModel54_WaitState2),
};
