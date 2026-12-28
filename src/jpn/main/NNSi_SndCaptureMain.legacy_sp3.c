#include <nnsys/snd.h>
#include "../game/library_objects.h"

extern SndCapture gNNSi_SndCaptureState;
extern void NNSi_SndFaderUpdate(SndFader *fader);
extern int NNSi_SndFaderIsFinished(SndFader *fader);
extern void SND_SetChannelVolume(int channels, int volume, int shift);

/* Once a frame, for reverb: moves the volume and stops the capture when the fade out ends. */
void NNSi_SndCaptureMain(void) {
    SndCapture *capture = &gNNSi_SndCaptureState;
    SndFader *fader;
    int volume;

    if (capture->active == 0) {
        return;
    }
    if (capture->type != SND_CAPTURE_REVERB) {
        return;
    }
    fader = &capture->fader;
    NNSi_SndFaderUpdate(fader);
    if (capture->fadingOut != 0) {
        if (NNSi_SndFaderIsFinished(fader) != 0) {
            NNSi_SndCaptureStop();
            return;
        }
    }
    volume = NNSi_SndFaderGet(fader) >> 8;
    if (volume == capture->volume) {
        return;
    }
    SND_SetChannelVolume(capture->timerChannels, volume, 0);
    capture->volume = volume;
}
