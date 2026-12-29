/* Bit 0 reports loading activity and bit 1 reports a stream shortage. */

#include "../game/sound_load.h"
#include "../game/sound_playback.h"

extern unsigned short gSoundLoadState;
extern unsigned short gSoundLoadState_IsBusy;

int Sound_GetPendingWork(void) {
    int flags = 0;
    if ((int)(gSoundLoadState | gSoundLoadState_IsBusy) > 0) flags = 1;
    if (Sound_GetStreamShortageLevel() != 0) flags |= 2;
    return flags;
}
