#include "ov004_wifi.h"

extern int NNS_SndArcPlayerStartSeqArc(void *a0, void *a1, int sound);

void func_ov004_021f8be8(int sound) {
    NNS_SndArcPlayerStartSeqArc(&data_ov004_02293c34->handle, 0, sound);
}
