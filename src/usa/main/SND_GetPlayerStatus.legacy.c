#include "../game/sound_commands.h"
#include <nitro/os_cache.h>

#include "../game/sound_shared_work.h"

int SND_GetPlayerStatus(void) {
    DC_InvalidateRange(&gSndSharedWork->playerStatus, sizeof(gSndSharedWork->playerStatus));
    return gSndSharedWork->playerStatus;
}
