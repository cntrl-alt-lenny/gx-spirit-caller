#include "../game/sound_capture.h"
#include <nnsys/snd.h>
#include "../game/library_objects.h"

void NNS_SndCaptureStopEffect(void) {
    if (gNNSi_SndCaptureState.active == 0) {
        return;
    }
    if (gNNSi_SndCaptureState.type != SND_CAPTURE_EFFECT) {
        return;
    }
    NNSi_SndCaptureStop();
}
