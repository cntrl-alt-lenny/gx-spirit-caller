/* Notes in bit 1 of f12 that the loader runs, creates and wakes the thread Sound_RunLoadThread and
 * returns it. */

#include <nitro/os_sync.h>

typedef struct {
    char           _pad_00[0x12];
    unsigned short f12;   /* +0x12 */
} Mgr;

typedef void (*Cb)(void);

extern Mgr gSound;
extern int gSoundLoaderThread;   /* opaque handle object; address is passed */
extern void Sound_RunLoadThread(void);

int *Sound_StartLoaderThread(int a, int b, int c) {
    gSound.f12 |= 2;
    OS_CreateThread(&gSoundLoaderThread, Sound_RunLoadThread, 0, a + b, b, c);
    OS_WakeupThreadDirect(&gSoundLoaderThread);
    return &gSoundLoaderThread;
}
