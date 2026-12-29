#include "../../game/duel_scripts.h"
#include "../../game/script_commands.h"
#include "../../game/script_jumps.h"

u32 gDuelEffectsMainModel57To60_State20[] = {
    SC_CALL(gDuelEffectsMainVisibilityState20),
    SC_JUMP(gDuelEffectsMainModel57To60_Scale),
};
