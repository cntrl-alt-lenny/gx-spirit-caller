#include "game/sound_load.h"
#include "game/sound_mutexes.h"

#include <nitro/os_sync.h>
#include <nitro/os_thread.h>
#include "game/sound.h"

/* Sound_ReleaseArchiveBlocks with the load thread held off. */
void Sound_ReleaseBlockReferences(struct SoundLoadRequest *load) {
    gSoundLoaderMutexWanted = 1;
    OS_LockMutex(&gSoundLoaderMutex);
    Sound_ReleaseArchiveBlocks(load);
    OS_UnlockMutex(&gSoundLoaderMutex);
    gSoundLoaderMutexWanted = 0;
}
