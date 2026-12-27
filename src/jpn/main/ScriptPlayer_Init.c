#include "../game/script_state.h"

#include <nitro/mi.h>

extern int data_020c6798[SCRIPT_TYPES];       /* default limits by object type */

int ScriptPlayer_Init(void) {
    ScriptPlayer *player = &data_02194260;
    int type;

    Fill32(0, player, sizeof(*player));
    for (type = 0; type < SCRIPT_TYPES; type++) {
        player->limits[type] = data_020c6798[type];
    }
    Script_InitShared(player->limits[0]);
    return 1;
}
