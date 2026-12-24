#include "ov004_wifi.h"
#include <nnsys/fnd_heap.h>

/* Frees the block that `pointer` points at, and clears the pointer. */
void Ov004_FreeAndClear(void *pointer) {
    void **owner = pointer;
    u32 mask = OS_DisableIrqMask(IRQ_VBLANK);
    void *block = *owner;

    if (block == 0) {
        return;
    }
    NNS_FndFreeToExpHeap(gOv004_Heap, block);
    OS_EnableIrqMask(mask);
    *owner = 0;
}
