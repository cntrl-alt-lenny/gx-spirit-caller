#include "../game/sound_capture.h"
#include <nnsys/snd.h>
#include "../game/library_objects.h"

/* Stops reverb, at once when frames is 0, else after a fade out. */
void NNS_SndCaptureStopReverb(int frames) {
    SndCapture *capture = &gNNSi_SndCaptureState;

    if (capture->active == 0) {
        return;
    }
    if (capture->type != SND_CAPTURE_REVERB) {
        return;
    }
    if (frames == 0) {
        NNSi_SndCaptureStop();
        return;
    }
    NNSi_SndFaderSet(&capture->fader, 0, frames);
    capture->fadingOut = 1;
}
