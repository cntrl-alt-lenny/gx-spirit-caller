#include "../game/sound_capture.h"
#include <nnsys/snd.h>
#include "../game/library_objects.h"

void Snd_StopCaptureMode2(void) {
    if (gNNSi_SndCaptureState.active == 0) {
        return;
    }
    if (gNNSi_SndCaptureState.type != SND_CAPTURE_TYPE_2) {
        return;
    }
    NNSi_SndCaptureStop();
}
