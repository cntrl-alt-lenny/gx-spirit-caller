#include "../game/script_state.h"

#include <nitro/mi.h>

extern int gScriptDefaultLimits[SCRIPT_TYPES];       /* default limits by object type */

int ScriptPlayer_Init(void) {
    ScriptPlayer *player = &gScriptPlayer;
    int type;

    Fill32(0, player, sizeof(*player));
    for (type = 0; type < SCRIPT_TYPES; type++) {
        player->limits[type] = gScriptDefaultLimits[type];
    }
    Script_InitShared(player->limits[0]);
    return 1;
}
