#include "../game/scene.h"
#include "../game/sound_playback.h"
#include "../game/sound_state.h"

/* Sound_CountVBlank  runs on each vertical blank */

extern char gSoundDirectory[];
extern char gSoundWorkMemory[];

void Sound_Start(void) {
    if (Sound_Init(gSoundDirectory, gSoundWorkMemory, 0x80000, 10, 24)) {
        VBlank_SetSoundCallback(Sound_CountVBlank);
    }
    Sound_SetCaptureEffect(1);
}
