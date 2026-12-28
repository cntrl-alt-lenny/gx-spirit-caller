#include "../game/script_state.h"

int Script_SetRequestFlags(int request) {
    Script *script = &gScriptPlayer.slots[gScriptPlayer.current];

    script->requests |= request;
    return script->commands != 0;
}
