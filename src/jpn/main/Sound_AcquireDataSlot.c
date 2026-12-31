#include "../game/sound.h"

/* The request of a sound with one more reference, or a free one set up; 0 if there is neither.
 * The new one's soundId is left for the caller to set. */
SoundLoadRequest *Sound_AcquireDataSlot(int soundId, int unused) {
    int i;
    SoundLoadRequest *request = &gSoundLoadRequests[SOUND_LOAD_REQUEST_COUNT - 1];
    SoundLoadRequest *found = 0;

    for (i = SOUND_LOAD_REQUEST_COUNT - 1; i >= 0; request--, i--) {
        if (request->soundId == soundId) {
            request->refCount++;
            return request;
        }
        if (request->soundId == 0) {
            found = request;
        }
    }
    if (found != 0) {
        found->refCount = 1;
        found->loadFlags = 0;
        found->isKept = 0;
        found->bankWork = 0;
        found->unkc = 0;
        found->retries = 8;
        found->droppedMask = 0;
    }
    return found;
}
