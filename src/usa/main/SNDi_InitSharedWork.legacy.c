#include <nitro/os_cache.h>

#include "../game/sound_shared_work.h"

void SNDi_InitSharedWork(SoundSharedWork *t) {
    int i, j;

    t->playerStatus = 0;
    t->channelStatus = 0;
    t->unk0a = 0;
    t->finishedTag = 0;
    for (i = 0; i < 16; i++) {
        t->players[i].count = 0;
        for (j = 0; j < 16; j++) {
            t->players[i].slots[j] = -1;
        }
    }
    for (j = 0; j < 16; j++) {
        t->tail[j] = -1;
    }
    DC_FlushRange(t, 0x280);
}
