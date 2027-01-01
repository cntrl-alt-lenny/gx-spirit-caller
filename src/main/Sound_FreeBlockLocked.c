#include "game/sound.h"
#include "game/sound_mutexes.h"

#include <nitro/os_sync.h>
#include <nitro/os_thread.h>

struct SoundArcBlock;

/* Sound_ReleaseArchiveBlock with the load thread held off. */
void Sound_FreeBlockLocked(struct SoundArcBlock *block) {
    gSoundLoaderMutexWanted = 1;
    OS_LockMutex(&gSoundLoaderMutex);
    Sound_ReleaseArchiveBlock(block);
    OS_UnlockMutex(&gSoundLoaderMutex);
    gSoundLoaderMutexWanted = 0;
}
