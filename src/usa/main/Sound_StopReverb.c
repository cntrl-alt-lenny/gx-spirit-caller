#include "../game/sound_capture.h"
#include "../game/sound_state.h"

/* Ends the reverb. */
void Sound_StopReverb(int frames) {
    gSound.unk02 = 0;
    gSound.unk0e = -1;
    gSound.unk10 = -1;
    NNS_SndCaptureStopReverb(frames);
}
