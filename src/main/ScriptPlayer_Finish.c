#include "game/script_layers.h"
#include "game/script_state.h"

#include <nitro/mi.h>

/* Closes every open script, empties the load queue and the shared objects, and clears the
 * player. */
int ScriptPlayer_Finish(void) {
    ScriptPlayer *player = &gScriptPlayer;
    int i;
    Script *script = gScriptPlayer.slots;

    for (i = 0; i < SCRIPT_SLOTS; i++) {
        if (script->commands != 0) {
            Script_Close(script);
        }
        script++;
    }
    LoadQueue_Reset();
    Script_ClearSharedObjects();
    Fill32(0, player, sizeof(*player));
    return 1;
}
