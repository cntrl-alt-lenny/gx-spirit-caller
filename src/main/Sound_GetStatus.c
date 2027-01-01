#include "game/sound_state.h"

/* 0: no such sound; 3: it plays, with 0x10 while it fades out to stop; 4: waiting music; 8: still to
 * be started; 1: SOUND_UNK_800; 0x40: held by a pause; 0x20: paused, but in another step. */
int Sound_GetStatus(int id) {
    SoundEntry *entry = Sound_FindEntry(id);
    unsigned short state;
    int result;

    if (entry == 0) {
        return 0;
    }
    state = entry->flags;
    if ((state & SOUND_PAUSED) && !(state & SOUND_STOPPING)) {
        return entry->pauseState == PAUSE_HELD ? 0x40 : 0x20;
    }
    if (state & SOUND_WAITING) {
        return 4;
    }
    if (state & SOUND_STARTING) {
        return 8;
    }
    if (state & SOUND_UNK_800) {
        return 1;
    }
    result = 3;
    if (state & SOUND_STOPPING) {
        result |= 0x10;
    }
    return result;
}
