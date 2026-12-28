#include "../game/sound_state.h"

extern void Sound_SetFaderValue(SoundRamp *ramp, int value);

/* Sets an entry up for a sound. Music that was waiting keeps its other state bits and its link. */
void Sound_InitEntry(SoundEntry *entry, int id, int index) {
    unsigned int state;

    entry->streamPosition = 0;
    entry->load = 0;
    Sound_SetFaderValue(&entry->waveVolume, 127);
    entry->id = id;
    entry->requestedIndex = index;
    state = SOUND_STARTING;
    if (entry->state & SOUND_WAITING) {
        state |= entry->state & ~SOUND_WAITING;
    } else {
        entry->link = 0;
    }
    entry->unk72 = 0;
    entry->spatial = 0;
    entry->linkedMusic = -1;
    entry->fadeFrames = 0;
    entry->pitch = 0;
    entry->speed = 0;
    entry->pan = entry->appliedPan = 64;
    Sound_SetFaderValue(&entry->pitchRamp, 0);
    entry->trackParam25 = 0;
    entry->trackParam26 = 0;
    entry->volume = entry->volumeScale = entry->pauseVolume = 127;
    entry->vowData = 0;
    entry->vowElapsed = 0;
    entry->vowValue = 0;
    entry->vowPos = 1;
    entry->holdFrames = 0;
    entry->isWatched = 0;
    entry->state = state;
}
