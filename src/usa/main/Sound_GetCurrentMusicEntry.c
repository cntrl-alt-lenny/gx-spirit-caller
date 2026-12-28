#include "../game/sound_state.h"

/* The entry of the current music channel, or null. */
SoundEntry *Sound_GetCurrentMusicEntry(void) {
    int channel = gSound.currentMusic;
    SoundEntry *entry;
    if (channel < 0) {
        goto none;
    }
    entry = gSound_MusicEntries[channel];
    if (entry != 0) {
        return entry;
    }
none:
    return 0;
}
