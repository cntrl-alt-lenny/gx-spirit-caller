#include "ov004_wifi.h"

extern void NNS_FndFreeToExpHeap(char *o, int p);

void func_ov004_021ff92c(void *pointer) {
    int *p = pointer;
    unsigned int old = OS_DisableIrqMask(1);
    int v = *p;

    if (v == 0) {
        return;
    }
    NNS_FndFreeToExpHeap(data_ov004_02293c88, v);
    OS_EnableIrqMask(old);
    *p = 0;
}
