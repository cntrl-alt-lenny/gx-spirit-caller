#include "ov004_wifi.h"
#include <nnsys/fnd_heap.h>

void *func_ov004_021ff740(u32 size, int align) {
    void *ptr;
    unsigned int old;

    old = OS_DisableIrqMask(1);
    ptr = NNS_FndAllocFromExpHeapEx(data_ov004_02293a28, size, align);
    if (ptr == 0) {
        func_02093b08();
    }
    OS_EnableIrqMask(old);
    return ptr;
}
