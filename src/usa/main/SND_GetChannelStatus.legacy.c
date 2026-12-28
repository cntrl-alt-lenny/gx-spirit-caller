#include <nitro/os_cache.h>

typedef struct {
    int finishedTag;
    int playerStatus;
    unsigned short channelStatus;
} SoundSharedWork;

extern SoundSharedWork *gSndSharedWork;

int SND_GetChannelStatus(void) {
    DC_InvalidateRange(&gSndSharedWork->channelStatus, sizeof(gSndSharedWork->channelStatus));
    return gSndSharedWork->channelStatus;
}
