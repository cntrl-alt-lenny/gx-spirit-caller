#include "../game/sound_capture.h"

void NNS_SndWaveOutFreeChannel(unsigned int *p) {
    NNS_SndUnlockChannel(1u << *p);
}
