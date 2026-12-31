#include "../game/sound.h"
#include "../game/sound_load.h"
#include "../game/sound_mutexes.h"

#include <nitro/os_sync.h>

int Sound_UnlockForWaitingLoad(void) {
    if (gSoundLoaderMutexWanted == 0) {
        return 0;
    }
    OS_UnlockMutex(&gSoundLoaderMutex);
    return 1;
}
