#include "ov004_wifi.h"

extern void NNS_SndPlayerSetVolume(SndHandle *pp, int volume);

void Ov004_SetSoundVolume(int volume) {
    NNS_SndPlayerSetVolume(&gOv004_Sound->handle, volume);
}
