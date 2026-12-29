#include "../game/sound_load.h"
#include "../game/sound_playback.h"
#include <nitro/os_sync.h>

extern struct OSThread gSoundLoaderThread;

int Sound_WakeAndCheckLoadOrLowBuffer(int lock) {
    int r;

    if (lock != 0) {
        OS_WakeupThreadDirect(&gSoundLoaderThread);
    }
    r = Sound_GetPendingWork();
    if (r != 0) {
        if (r & 1) {
            return 1;
        }
        if ((unsigned int)Sound_GetStreamShortageLevel() >= 3) {
            return 1;
        }
    }
    return 0;
}
