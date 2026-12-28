#include "../game/sound_state.h"

extern void NNS_SndCaptureStopReverb(int frames);

/* Ends the reverb. */
void Sound_StopReverb(int frames) {
    gSound.unk02 = 0;
    gSound.unk0e = -1;
    gSound.unk10 = -1;
    NNS_SndCaptureStopReverb(frames);
}
