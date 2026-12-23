#include "ov004_wifi.h"

extern void NNS_SndPlayerSetTrackPitch(void **handle, unsigned int trackMask, int pitch);

void func_ov004_021f8944(int mask, int value) {
    NNS_SndPlayerSetTrackPitch(&data_ov004_022939d4->handle, mask, value);
}
