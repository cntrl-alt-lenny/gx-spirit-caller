#include "ov004_wifi.h"

extern void NNS_SndPlayerStopSeq(SndHandle *handle, int frames);

void Ov004_StopSound(void) {
    NNS_SndPlayerStopSeq(&gOv004_Sound->handle, 0);
}
