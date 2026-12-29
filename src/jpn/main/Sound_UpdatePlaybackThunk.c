/* Sound_UpdatePlaybackThunk: calls Sound_UpdatePlayback, one step of the sound. */

#include "../game/sound_playback.h"

/* Sound_UpdatePlayback  update active sounds and their playback times */

void Sound_UpdatePlaybackThunk(void) {
    Sound_UpdatePlayback();
}
