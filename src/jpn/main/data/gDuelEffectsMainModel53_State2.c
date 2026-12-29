#include "../../game/duel_scripts.h"
#include "../../game/script_commands.h"
#include "../../game/script_jumps.h"

u32 gDuelEffectsMainModel53_State2[] = {
    SC_CALL(gDuelEffectsMainModelVisibilityCommands),
    SC_JUMP(gDuelEffectsMainModel53_Wait),
};
