#include "../game/sound_capture.h"
#include "../game/library_objects.h"

int Snd_IsCaptureActive(void) {
    return gNNSi_SndCaptureState.active;
}
