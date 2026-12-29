#include "../game/sound_commands.h"
#include "../game/sound_mutexes.h"

/* Snd_UnlockMutex: unlocks the mutex gSndMutex. */
#include <nitro/os_sync.h>

void Snd_UnlockMutex(void) {
    OS_UnlockMutex(&gSndMutex);
}
