/* Sound_ClearListenerFlags: clear byte at global+0xef. */

#include "../game/sound_state.h"
#include "../game/sound_playback.h"

void Sound_ClearListenerFlags(void) {
    ((PlaybackState *)&gSound)->listener.flags = 0;
}
