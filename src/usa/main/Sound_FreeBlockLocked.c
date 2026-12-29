#include "../game/sound.h"
#include "../game/sound_mutexes.h"

/* Sound_FreeBlockLocked - set guard flag, lock, call inner (discard), unlock, clear flag */

#include <nitro/os_sync.h>
#include <nitro/os_thread.h>

struct SoundArcBlock;

void Sound_FreeBlockLocked(struct SoundArcBlock *block)
{
    gSoundLoaderMutexWanted = 1;
    OS_LockMutex(&gSoundLoaderMutex);
    Sound_ReleaseArchiveBlock(block);
    OS_UnlockMutex(&gSoundLoaderMutex);
    gSoundLoaderMutexWanted = 0;
}
