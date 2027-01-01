#include "game/sound_playback.h"

/* Calls Sound_UpdatePlayback, one step of the sound. */
void Sound_UpdatePlaybackThunk(void) {
    Sound_UpdatePlayback();
}
