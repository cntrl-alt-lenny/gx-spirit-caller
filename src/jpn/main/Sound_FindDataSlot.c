#include "../game/sound_load.h"
#include "../game/sound.h"

/* The request of a sound, searched from the last one down; 0 if there is none. */
SoundLoadRequest *Sound_FindDataSlot(int soundId) {
    int i;
    SoundLoadRequest *request = &gSoundLoadRequests[SOUND_LOAD_REQUEST_COUNT - 1];

    for (i = SOUND_LOAD_REQUEST_COUNT - 1; i >= 0; i--) {
        if (request->soundId == soundId) {
            return request;
        }
        request--;
    }
    return 0;
}
