#include "../game/sound_playback.h"
#include "../game/sound_state.h"

/* Stops the music that plays as the partner of another. */
void Sound_StopFlaggedMusic(int a) {
    int i;

    for (i = 0; i < SOUND_MUSIC_ENTRIES; i++) {
        SoundEntry *e = gSound_MusicEntries[i];
        if (e == 0) {
            continue;
        }
        if (e->number < 0) {
            continue;
        }
        if ((e->state & SOUND_IS_LINK) == 0) {
            continue;
        }
        Sound_StopLinkedEntries(e, a);
    }
}
