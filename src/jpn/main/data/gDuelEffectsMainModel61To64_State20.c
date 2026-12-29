#include "../../game/duel_scripts.h"
#include "../../game/script_commands.h"
#include "../../game/script_jumps.h"

u32 gDuelEffectsMainModel61To64_State20[] = {
    SC_CALL(gDuelEffectsMainVisibilityState20),
    SC_JUMP(gDuelEffectsMainModel61To64_Scale),
};
