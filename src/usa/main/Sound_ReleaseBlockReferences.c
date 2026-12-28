/* Sound_ReleaseBlockReferences - identical wrapper to Sound_FreeBlockLocked around Sound_ReleaseArchiveBlocks */

#include <nitro/os_sync.h>
#include <nitro/os_thread.h>
#include "../game/sound.h"

extern OSMutex gSoundLoaderMutex;

void Sound_ReleaseBlockReferences(struct SoundLoadRequest *load)
{
    gSoundLoaderMutexWanted = 1;
    OS_LockMutex(&gSoundLoaderMutex);
    Sound_ReleaseArchiveBlocks(load);
    OS_UnlockMutex(&gSoundLoaderMutex);
    gSoundLoaderMutexWanted = 0;
}
