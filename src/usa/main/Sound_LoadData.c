#include <nitro/os_sync.h>
#include <nitro/os_thread.h>
#include "../game/sound.h"

extern OSMutex gSoundLoaderMutex;       /* the mutex of loading */

/* Sound_PrepareSoundResources for a sound that is no stream, with the load thread held off. */
SoundLoadRequest *Sound_LoadData(int soundNo, int flags) {
    SoundLoadRequest *request;

    gSoundLoaderMutexWanted = 1;
    OS_LockMutex(&gSoundLoaderMutex);
    request = Sound_PrepareSoundResources(soundNo, flags, 0);
    OS_UnlockMutex(&gSoundLoaderMutex);
    gSoundLoaderMutexWanted = 0;
    return request;
}
