#include "../game/sound_playback.h"
#include "../game/sound_state.h"

/* Is any entry but this one playing? Paused, suspended and waiting ones do not count. */
int Sound_IsOtherEntryActive(SoundEntry *self) {
    SoundEntry *e = gSoundEntries;
    int i;

    for (i = 0; i < SOUND_ENTRIES; i++, e++) {
        if (e->number < 0) {
            continue;
        }
        if (e->state & (SOUND_PAUSED | SOUND_UNK_2 | SOUND_SUSPENDED | SOUND_WAITING)) {
            continue;
        }
        if (e != self) {
            return 1;
        }
    }
    return 0;
}
