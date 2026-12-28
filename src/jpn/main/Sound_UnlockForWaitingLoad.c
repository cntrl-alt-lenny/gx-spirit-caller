#include "../game/sound_mutexes.h"

/* Sound_UnlockForWaitingLoad: global check + helper + return 1.
 *
 *     push {r3, lr}
 *     ldr r0, [pool0]; ldr r0, [r0]
 *     cmp r0, #0; moveq r0, #0; popeq
 *     ldr r0, [pool1]; bl OS_UnlockMutex(&data2)
 *     mov r0, #1; pop
 *
 * data1: int at pool0; data2: array ptr at pool1.
 */
#include <nitro/os_sync.h>

extern int gSoundLoaderMutexWanted;

int Sound_UnlockForWaitingLoad(void) {
    if (gSoundLoaderMutexWanted == 0) return 0;
    OS_UnlockMutex(&gSoundLoaderMutex);
    return 1;
}
