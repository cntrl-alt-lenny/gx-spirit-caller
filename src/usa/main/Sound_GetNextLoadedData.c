#include "../game/sound_load.h"
#include "../game/sound.h"

extern char data_0219cf88[];    /* other data; here only the address after the last request */

/* The next request in use after prev, or the first one when prev is 0; 0 when there is none. */
SoundLoadRequest *Sound_GetNextLoadedData(SoundLoadRequest *prev) {
    if (prev == 0) {
        prev = gSoundLoadRequests;
    } else {
        prev++;
    }
    for (;;) {
        if (prev >= (SoundLoadRequest *)data_0219cf88) {
            break;
        }
        if (prev->soundId != 0) {
            return prev;
        }
        prev++;
    }
    return 0;
}
