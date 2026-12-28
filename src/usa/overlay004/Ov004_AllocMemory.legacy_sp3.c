#include "ov004_wifi.h"
#include <nnsys/fnd_heap.h>

/* The program stops if there is no room. A negative alignment takes the block from the end of the
 * heap. */
void *Ov004_AllocMemory(u32 size, int align) {
    void *block;
    u32 mask;

    mask = OS_DisableIrqMask(IRQ_VBLANK);
    block = NNS_FndAllocFromExpHeapEx(gOv004_Heap, size, align);
    if (!block) {
        OS_HaltForever();
    }
    OS_EnableIrqMask(mask);
    return block;
}
