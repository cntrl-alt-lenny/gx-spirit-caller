#include "../game/sound_memory.h"
#include "../game/sound_load.h"
#include "../game/sound.h"

/* The next request in use after prev, or the first one when prev is 0; 0 when there is none. */
SoundLoadRequest *Sound_GetNextLoadRequest(SoundLoadRequest *prev) {
    if (prev == 0) {
        prev = gSoundLoadRequests;
    } else {
        prev++;
    }
    for (;;) {
        if (prev >= (SoundLoadRequest *)&gSoundStreamWork) {
            break;
        }
        if (prev->soundId != 0) {
            return prev;
        }
        prev++;
    }
    return 0;
}
