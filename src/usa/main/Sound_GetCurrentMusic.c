#include "../game/sound_playback.h"
#include "../game/sound_state.h"

int Sound_GetCurrentMusic(void) {
    SoundEntry *entry = Sound_GetCurrentMusicEntry();

    if (!entry) {
        return -1;
    }
    return entry->id & 0xffff;
}
