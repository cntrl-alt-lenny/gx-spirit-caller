/* Both counters advance only while bit 15 is set. */

#include "../game/sound_playback.h"
#include "../game/sound_state.h"

void Sound_CountVBlank(void) {
    if ((gSound.flags & SOUND_STATE_RUNNING) == 0) {
        return;
    }
    gSound.pendingFrames++;
    gSound.frameCount++;
}
