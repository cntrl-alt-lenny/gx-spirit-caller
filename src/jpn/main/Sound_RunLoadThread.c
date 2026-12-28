#include <nitro/os_sync.h>
#include "../game/sound.h"

extern unsigned short gSound_Flags;            /* gSound.flags; 4: the thread is to end */
extern void (*gSound_LoadThreadSleepCallback)(void *);           /* called before the thread sleeps */
extern void *gSound_LoadIdleCallbackArg;                     /* its argument */

extern int Sound_ProcessLoadWork(void);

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
