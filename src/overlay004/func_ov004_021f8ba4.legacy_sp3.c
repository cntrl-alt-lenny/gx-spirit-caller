#include "ov004_wifi.h"

extern void NNS_SndPlayerSetTrackPitch(void **handle, unsigned int trackMask, int pitch);

void func_ov004_021f8ba4(int mask, int value) {
    NNS_SndPlayerSetTrackPitch(&data_ov004_02293c34->handle, mask, value);
}
