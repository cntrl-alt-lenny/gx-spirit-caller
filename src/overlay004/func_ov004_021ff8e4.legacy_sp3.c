#include "ov004_wifi.h"

extern void NNS_FndFreeToExpHeap(char *o, int p);

void func_ov004_021ff8e4(int p) {
    unsigned int old = OS_DisableIrqMask(1);
    if (p == 0) {
        return;
    }
    NNS_FndFreeToExpHeap(data_ov004_02293c88, p);
    OS_EnableIrqMask(old);
}
