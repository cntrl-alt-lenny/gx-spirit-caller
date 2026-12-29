#include "../game/script_layers.h"
#include "../game/script_state.h"

/*
 * Script_ClearSharedObjects  also called when the last script closes
 * LoadQueue_Reset  final cleanup before clearing the player
 */

#include <nitro/mi.h>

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
