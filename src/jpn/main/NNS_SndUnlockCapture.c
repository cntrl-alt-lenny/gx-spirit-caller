#include "../game/sound_capture.h"
#include "../game/sound_resources.h"

void NNS_SndUnlockCapture(unsigned int mask) {
    gSndLockedCaptureMask &= ~mask;
}
