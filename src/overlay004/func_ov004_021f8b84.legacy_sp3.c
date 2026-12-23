#include "ov004_wifi.h"

extern void NNS_SndPlayerStopSeq(void **handle, int frames);

void func_ov004_021f8b84(void)
{
    NNS_SndPlayerStopSeq(&data_ov004_02293c34->handle, 0);
}
