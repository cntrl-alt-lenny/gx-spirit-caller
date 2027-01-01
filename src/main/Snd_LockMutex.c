#include "game/sound_commands.h"
#include "game/sound_mutexes.h"

#include <nitro/os_sync.h>

void Snd_LockMutex(void) {
    OS_LockMutex(&gSndMutex);
}
