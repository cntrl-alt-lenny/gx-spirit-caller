#include "../game/script_state.h"

#include <nitro/mi.h>

extern int Script_ClearSharedObjects(void);      /* also called when the last script closes */
extern int LoadQueue_Reset(void);      /* final cleanup before clearing the player */

int ScriptPlayer_Finish(void) {
    ScriptPlayer *player = &data_02194260;
    int i;
    Script *script = data_02194260.slots;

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
