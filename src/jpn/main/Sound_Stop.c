#include "../game/scene.h"
#include "../game/sound_load.h"
#include "../game/sound_playback.h"

/* Sound_RequestShutdown  last sound call before detaching the callback */

void Sound_Stop(void) {
    Sound_RequestShutdown(1);
    VBlank_SetSoundCallback(0);
}
