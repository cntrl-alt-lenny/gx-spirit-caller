/* Snd_UnlockMutex: unlocks the mutex gSndMutex. */
#include <nitro/os_sync.h>

extern char gSndMutex[];

void Snd_UnlockMutex(void) {
    OS_UnlockMutex(gSndMutex);
}
