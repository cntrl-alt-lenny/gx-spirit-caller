#include "game/sound_stream.h"
#include "game/sound_mutexes.h"

#include <nitro/os_thread.h>
#include <nitro/os_cache.h>
#include <nitro/os_sync.h>

#include "game/sound.h"

int Sound_CreateStream(SoundStreamPlayer **owner, int playerNo, int id, int position) {
    SoundStreamPlayer *player;
    SoundDef *def = &gSoundDefs[(unsigned short)id];
    int channelCount;
    void *buffer;
    int size;

    gSoundLoaderMutexWanted = 1;
    OS_LockMutex(&gSoundLoaderMutex);
    OS_LockMutex(&gSoundStreamMutex);
    player = &gSoundStreamPlayers[playerNo];
    player->header = 0;
    player->cursors = 0;
    player->waveBuffer = 0;
    player->ringBuffer = 0;
    player->extraBuffer = 0;
    player->isReady = 0;
    player->hwChannel[0] = player->hwChannel[1] = 0xff;
    player->strmNo = def->number;
    player->pos = position;
    channelCount = 1;
    if (def->flags & SOUND_DEF_STEREO) {
        channelCount = 2;
    }
    player->channelCount = channelCount;

    /* The state, then for each channel 0x800 bytes of wave buffer, 0x1000 of ring buffer and, for
     * ADPCM, 0x400 of blocks; each of the three buffers has 0x20 bytes more. */
    buffer = Sound_AllocateArchiveBlock(gSoundArchiveHeap, 0xe0, -32);
    if (!buffer) {
        goto freeStreamBlocks;
    }
    player->cursors = buffer;
    DC_FlushRange(buffer, 0xe0);

    size = (channelCount << 11) + 0x20;
    buffer = Sound_AllocateArchiveBlock(gSoundArchiveHeap, size, -32);
    if (!buffer) {
        goto freeStreamBlocks;
    }
    player->waveBuffer = buffer;
    DC_FlushRange(buffer, size);

    size = (channelCount << 12) + 0x20;
    buffer = Sound_AllocateArchiveBlock(gSoundArchiveHeap, size, -32);
    if (!buffer) {
        goto freeStreamBlocks;
    }
    player->ringBuffer = buffer;
    DC_FlushRange(buffer, size);

    if (def->flags & SOUND_DEF_ADPCM) {
        size = (channelCount << 10) + 0x20;
        buffer = Sound_AllocateArchiveBlock(gSoundArchiveHeap, size, -32);
        if (!buffer) {
            goto freeStreamBlocks;
        }
        player->extraBuffer = buffer;
        DC_FlushRange(buffer, size);
    }

    player->owner = owner;
    *owner = player;
    player->flags = SOUND_STREAM_IN_USE | SOUND_STREAM_NOT_STARTED;
    OS_UnlockMutex(&gSoundStreamMutex);
    OS_UnlockMutex(&gSoundLoaderMutex);
    gSoundLoaderMutexWanted = 0;
    return 1;

freeStreamBlocks:
    Sound_FreeStreamBlocks(player);
    OS_UnlockMutex(&gSoundStreamMutex);
    OS_UnlockMutex(&gSoundLoaderMutex);
    gSoundLoaderMutexWanted = 0;
    return 0;
}
