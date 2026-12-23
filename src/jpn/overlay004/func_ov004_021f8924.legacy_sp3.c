#include "ov004_wifi.h"

extern void NNS_SndPlayerStopSeq(void **handle, int frames);

void func_ov004_021f8924(void)
{
    NNS_SndPlayerStopSeq(&data_ov004_022939d4->handle, 0);
}
