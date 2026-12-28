#include <nitro/os_thread.h>
#include <nitro/os_cache.h>
#include <nitro/os_sync.h>

#include "../game/sound.h"
extern int gSoundLoaderMutexWanted;
extern void *data_0219b250;
extern OSMutex gSoundStreamMutex;
extern OSMutex gSoundLoaderMutex;

extern void *Sound_AllocateArchiveBlock(void *heap, int size, int alignment);
extern void Sound_FreeStreamBlocks(SoundStreamPlayer *p);

int Sound_CreateStream(SoundStreamPlayer **owner, int index, int id, int arg) {
    SoundStreamPlayer *o;
    SoundDef *entry = &gSoundDefs[(unsigned short)id];
    int count;
    void *buf;
    int size;

    gSoundLoaderMutexWanted = 1;
    OS_LockMutex((char *)&gSoundLoaderMutex);
    OS_LockMutex((char *)&gSoundStreamMutex);
    o = &gSoundStreamPlayers[index];
    o->header = 0;
    o->cursors = 0;
    o->waveBuffer = 0;
    o->ringBuffer = 0;
    o->extraBuffer = 0;
    o->isReady = 0;
    o->hwChannel[0] = o->hwChannel[1] = 0xff;
    o->strmNo = entry->arcNo;
    o->pos = arg;
    count = 1;
    if (entry->attr & 0x40) count = 2;
    o->channelCount = count;

    buf = Sound_AllocateArchiveBlock(data_0219b250, 0xe0, -32);
    if (!buf) goto fail;
    o->cursors = buf;
    DC_FlushRange(buf, 0xe0);

    size = (count << 11) + 0x20;
    buf = Sound_AllocateArchiveBlock(data_0219b250, size, -32);
    if (!buf) goto fail;
    o->waveBuffer = buf;
    DC_FlushRange(buf, size);

    size = (count << 12) + 0x20;
    buf = Sound_AllocateArchiveBlock(data_0219b250, size, -32);
    if (!buf) goto fail;
    o->ringBuffer = buf;
    DC_FlushRange(buf, size);

    if (entry->attr & 0x20) {
        size = (count << 10) + 0x20;
        buf = Sound_AllocateArchiveBlock(data_0219b250, size, -32);
        if (!buf) goto fail;
        o->extraBuffer = buf;
        DC_FlushRange(buf, size);
    }

    o->owner = owner;
    *owner = o;
    o->flags = 0xa000;
    OS_UnlockMutex(&gSoundStreamMutex);
    OS_UnlockMutex(&gSoundLoaderMutex);
    gSoundLoaderMutexWanted = 0;
    return 1;

fail:
    Sound_FreeStreamBlocks(o);
    OS_UnlockMutex(&gSoundStreamMutex);
    OS_UnlockMutex(&gSoundLoaderMutex);
    gSoundLoaderMutexWanted = 0;
    return 0;
}
