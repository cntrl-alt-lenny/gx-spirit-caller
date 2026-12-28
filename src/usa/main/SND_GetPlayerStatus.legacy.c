#include <nitro/os_cache.h>

typedef struct {
    int finishedTag;
    int playerStatus;
    unsigned short channelStatus;
} SoundSharedWork;

extern SoundSharedWork *gSndSharedWork;

int SND_GetPlayerStatus(void) {
    DC_InvalidateRange(&gSndSharedWork->playerStatus, sizeof(gSndSharedWork->playerStatus));
    return gSndSharedWork->playerStatus;
}
