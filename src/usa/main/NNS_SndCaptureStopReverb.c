#include <nnsys/snd.h>
#include "../game/library_objects.h"

extern SndCapture gNNSi_SndCaptureState;

/* Stops reverb, at once when frames is 0, else after a fade out. */
void NNS_SndCaptureStopReverb(int frames) {
    SndCapture *capture = &gNNSi_SndCaptureState;

    if (capture->active == 0) {
        goto ret1; /* the two gotos are needed for the match */
    }
    if (capture->type != SND_CAPTURE_REVERB) {
        goto ret2;
    }
    if (frames == 0) {
        NNSi_SndCaptureStop();
        return;
    }
    NNSi_SndFaderSet(&capture->fader, 0, frames);
    capture->fadingOut = 1;
    return;
ret1:
    return;
ret2:
    return;
}
