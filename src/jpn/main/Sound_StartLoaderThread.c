#include "../game/sound_threads.h"
#include "../game/sound_load.h"
#include <nitro/os_sync.h>
#include <nitro/os_thread.h>
#include "../game/sound_state.h"

OSThread *Sound_StartLoaderThread(char *stack, int size, int priority) {
    gSound.flags |= SOUND_STATE_LOAD_THREAD;
    OS_CreateThread(&gSoundLoaderThread, Sound_RunLoadThread, 0, stack + size, size, priority);
    OS_WakeupThreadDirect(&gSoundLoaderThread);
    return &gSoundLoaderThread;
}
