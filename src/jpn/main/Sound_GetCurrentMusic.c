#include "../game/sound_state.h"

extern SoundEntry *Sound_GetCurrentMusicEntry(void);

int Sound_GetCurrentMusic(void) {
    SoundEntry *entry = Sound_GetCurrentMusicEntry();

    if (!entry) {
        return -1;
    }
    return entry->id & 0xffff;
}
