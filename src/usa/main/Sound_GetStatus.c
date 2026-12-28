#include "../game/sound_state.h"

int Sound_GetStatus(int id) {
    SoundEntry *entry = Sound_FindEntry(id);
    unsigned short state;
    int result;

    if (entry == 0) {
        return 0;
    }
    state = entry->state;
    if ((state & SOUND_PAUSED) && !(state & SOUND_STOPPING)) {
        return entry->pauseState == 3 ? 0x40 : 0x20;
    }
    if (state & SOUND_WAITING) {
        return 4;
    }
    if (state & SOUND_STARTING) {
        return 8;
    }
    if (state & 0x800) {
        return 1;
    }
    result = 3;
    if (state & SOUND_STOPPING) {
        result |= 0x10;
    }
    return result;
}
