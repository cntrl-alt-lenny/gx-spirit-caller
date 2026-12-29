#include "../game/sound_load.h"
#include "../game/sound_mutexes.h"

#include <nitro/os_sync.h>
#include <nitro/os_thread.h>
#include "../game/sound.h"

/* Sound_PrepareSoundResources with the load thread held off. */
SoundLoadRequest *Sound_LoadSoundData(int soundNo, int flags, int player) {
    SoundLoadRequest *request;

    gSoundLoaderMutexWanted = 1;
    OS_LockMutex(&gSoundLoaderMutex);
    request = Sound_PrepareSoundResources(soundNo, flags, player);
    OS_UnlockMutex(&gSoundLoaderMutex);
    gSoundLoaderMutexWanted = 0;
    return request;
}
