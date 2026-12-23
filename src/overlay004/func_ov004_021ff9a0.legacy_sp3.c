#include "ov004_wifi.h"
#include <nnsys/fnd_heap.h>

void *func_ov004_021ff9a0(u32 size, int align) {
    void *ptr;
    unsigned int old;

    old = OS_DisableIrqMask(1);
    ptr = NNS_FndAllocFromExpHeapEx(data_ov004_02293c88, size, align);
    if (ptr == 0) {
        func_02093bfc();
    }
    OS_EnableIrqMask(old);
    return ptr;
}
