#include "game/sound_load.h"
#include "game/sound_playback.h"
#include "game/sound_state.h"

/* Drops the entry's reference to its data. The last sound that holds the music down lets it up. */
void Sound_ReleaseEntryData(SoundEntry *entry) {
    SoundState *sound = &gSound;
    int index;
    int ducking;

    index = (unsigned short)entry->id;
    ducking = sound->defs[index].kind >> 4;
    if (ducking != 0) {
        sound->duckCount = sound->duckCount - 1;
        if (sound->duckCount <= 0) {
            sound->duckCount = 0;
            Sound_FadeCategoryVolume(0, SOUND_VOLUME_MAX, 8);
        }
    }
    Sound_ReleaseBlockReferences(entry->load);
}
