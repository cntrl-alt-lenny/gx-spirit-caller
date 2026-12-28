#include <nitro/os_sync.h>
#include <nitro/os_thread.h>

#include "../game/sound.h"

extern OSMutex gSoundStreamMutex;
extern SoundStreamPlayer gSoundStreamPlayers[];
extern int Sound_GetStreamReserveLevel(SoundStreamPlayer *p);

int Sound_GetStreamShortageLevel(void) {
    int i;
    int min;
    int count;
    SoundStreamPlayer *o = gSoundStreamPlayers;
    int r;

    OS_LockMutex(&gSoundStreamMutex);
    count = 0;
    min = 0x10000;
    for (i = 0; i < 8; i++, o++) {
        if (o->flags & 0x8000) {
            r = Sound_GetStreamReserveLevel(o);
            if (r < min) {
                min = r;
            }
            count++;
        }
    }
    OS_UnlockMutex(&gSoundStreamMutex);
    if (count == 0) {
        return 0;
    }
    if (min <= 0) {
        return 4;
    }
    if (min > 4) {
        return 1;
    }
    if (min > 2) {
        return 2;
    }
    return 3;
}
