/* Bit 0 reports loading activity and bit 1 reports at least one stream in use. */

#include "../game/sound.h"
#include "../game/sound_memory.h"
#include "../game/sound_load.h"
#include "../game/sound_playback.h"

int Sound_GetPendingWork(void) {
    int flags = 0;
    if ((int)(gSoundLoadState.requestFlags | gSoundLoadState_IsBusy) > 0) {
        flags = 1;
    }
    if (Sound_GetStreamShortageLevel() != 0) {
        flags |= 2;
    }
    return flags;
}
