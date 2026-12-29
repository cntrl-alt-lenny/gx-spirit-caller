/* Combine the load queue result with the stream shortage flag. */
#include "../game/sound.h"
#include "../game/sound_load.h"

int Sound_ProcessLoadWork(void) {
    int r = 0;

    if ((gSoundLoadState.requestFlags | gSoundLoadState.isBusy) != 0) {
        if (Sound_ProcessLoadQueue() == 1) {
            r = 1;
        }
    }
    if (Sound_GetStreamShortageLevel() >= 3) {
        Sound_FillStreamBuffers(r);
        r |= 0x80;
    }
    return r;
}
