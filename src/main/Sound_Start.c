#include "game/sound_memory.h"
#include "game/scene.h"
#include "game/sound_playback.h"
#include "game/sound_state.h"

/* Starts the sound with its work memory; Sound_CountVBlank then runs on each vertical blank. */
void Sound_Start(void) {
    if (Sound_Init(gSoundDirectory, gSoundWorkMemory, sizeof(gSoundWorkMemory), 10, 24)) {
        VBlank_SetSoundCallback(Sound_CountVBlank);
    }
    Sound_SetCaptureEffect(1);
}
