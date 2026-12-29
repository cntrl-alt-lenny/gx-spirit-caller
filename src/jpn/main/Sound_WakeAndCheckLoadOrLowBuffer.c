#include "../game/sound_threads.h"
#include "../game/sound_load.h"
#include "../game/sound_playback.h"
#include <nitro/os_sync.h>

int Sound_WakeAndCheckLoadOrLowBuffer(int wakeLoader) {
    int r;

    if (wakeLoader != 0) {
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
