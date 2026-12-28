/* Snd_LockMutex: locks the mutex gSndMutex. */
#include <nitro/os_sync.h>

extern char gSndMutex[];

void Snd_LockMutex(void) {
    OS_LockMutex(gSndMutex);
}
