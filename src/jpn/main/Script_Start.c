#include "../game/script_state.h"

int Script_Start(Script *script) {
    ScriptPlayer *player = &gScriptPlayer;

    if (script->commands == 0) {
        return 0;
    }
    script->flags &= ~1;
    player->state = PLAYER_RUNNING;
    return 1;
}
