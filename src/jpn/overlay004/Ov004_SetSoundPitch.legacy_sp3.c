#include "ov004_wifi.h"

extern void NNS_SndPlayerSetTrackPitch(SndHandle *handle, u32 trackMask, int pitch);

void Ov004_SetSoundPitch(int tracks, int pitch) {
    NNS_SndPlayerSetTrackPitch(&gOv004_Sound->handle, tracks, pitch);
}
