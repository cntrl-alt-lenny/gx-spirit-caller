#include "../game/sound_load.h"
#include <nitro/os_sync.h>
#include <nitro/os_thread.h>
#include "../game/sound.h"

extern OSThread gSoundLoaderThread;

OSThread *Sound_StartLoaderThread(char *stack, int size, int priority) {
    gSound.flags |= 2;
    OS_CreateThread(&gSoundLoaderThread, Sound_RunLoadThread, 0, stack + size, size, priority);
    OS_WakeupThreadDirect(&gSoundLoaderThread);
    return &gSoundLoaderThread;
}
