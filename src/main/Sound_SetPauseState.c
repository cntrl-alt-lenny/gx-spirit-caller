#include "game/sound_playback.h"
#include "game/sound_state.h"

/* Sets the pause step of an entry; a step already planned as the next one is replaced by
 * `next`. */
void Sound_SetPauseState(SoundEntry *entry, unsigned char state, unsigned char next) {
    if (entry->nextPauseState != 0) {
        entry->nextPauseState = next;
    }
    entry->pauseState = state;
}
