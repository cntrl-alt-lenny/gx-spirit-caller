#include "../game/sound_commands.h"
#include <nitro/os_cache.h>

#include "../game/sound_shared_work.h"

int SND_GetChannelStatus(void) {
    DC_InvalidateRange(&gSndSharedWork->channelStatus, sizeof(gSndSharedWork->channelStatus));
    return gSndSharedWork->channelStatus;
}
