#include "../game/sound_state.h"

extern int Sound_StartLinearRamp(void *obj, int target, unsigned short frames);
extern void NNS_SndPlayerSetTrackPitch(void **handle, unsigned int trackMask, int pitch);

int Sound_SetPitch(int id, int target, unsigned short frames, int relative) {
    SoundEntry *entry = Sound_FindEntry(id);

    if (entry == 0) {
        return 0;
    }
    if (SOUND_ID_KIND(entry->id) == SOUND_KIND_STREAM) {
        return 0;
    }
    if (relative != 0) {
        target += entry->pitch;
    }
    if (frames != 0) {
        Sound_StartLinearRamp(&entry->pitchRamp, target, frames);
    } else {
        entry->pitch = target;
        if (!(entry->state & (SOUND_WAITING | SOUND_STARTING))) {
            NNS_SndPlayerSetTrackPitch(&entry->handle, 0xffff, target);
        }
    }
    return 1;
}
