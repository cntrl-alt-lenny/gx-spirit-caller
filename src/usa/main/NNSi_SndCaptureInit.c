#include "../game/sound_resources.h"
#include "../game/library_objects.h"

void NNSi_SndCaptureInit(void) {
    gSndCaptureThreadCreated = 0;
    gNNSi_SndCaptureState.active = 0;
}
