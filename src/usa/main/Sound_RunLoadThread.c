#include "../game/sound_memory.h"
#include "../game/sound_load.h"
#include <nitro/os_sync.h>
#include "../game/sound.h"

/* The load thread: works until there is nothing left, then sleeps. */
void Sound_RunLoadThread(void) {
    int result;

    for (;;) {
        if (gSound_Flags & 4) {
            gSound_Flags &= ~4;
            OS_ExitThread();
        }
        result = Sound_ProcessLoadWork();
        gSoundLoadState.isBusy = result & 1;
        if (result != 0) {
            continue;
        }
        if (gSound_LoadThreadSleepCallback != 0) {
            gSound_LoadThreadSleepCallback(gSound_LoadIdleCallbackArg);
        }
        OS_SleepThread(0);
    }
}
