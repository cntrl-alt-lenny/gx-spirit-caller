#include "game/scene.h"
#include "game/sound_load.h"
#include "game/sound_playback.h"

/* Shuts the sound down, then takes its callback off the vertical blank. */
void Sound_Stop(void) {
    Sound_RequestShutdown(1);
    VBlank_SetSoundCallback(0);
}
