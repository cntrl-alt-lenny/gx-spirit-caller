#include "../game/sound_state.h"
#include "../game/sound_playback.h"

/* Positions of sounds are no longer followed. */
void Sound_ClearListenerFlags(void) {
    PLAYBACK_STATE->listener.flags = 0;
}
