#include "ov004_wifi.h"
#include <nnsys/fnd_heap.h>

void Ov004_FreeMemory(int block) {
    u32 mask = OS_DisableIrqMask(IRQ_VBLANK);

    if (block == 0) {
        return;
    }
    NNS_FndFreeToExpHeap(gOv004_Heap, (void *)block);
    OS_EnableIrqMask(mask);
}
