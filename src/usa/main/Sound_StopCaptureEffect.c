/* Sound_StopCaptureEffect: minimal pass-through thunk to NNS_SndCaptureStopEffect. */

#include "../game/sound_capture.h"
#include "../game/sound_playback.h"

void Sound_StopCaptureEffect(void) {
    NNS_SndCaptureStopEffect();
}
