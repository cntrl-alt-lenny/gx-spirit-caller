#include "ov004_wifi.h"

void Ov004_ReturnToPool(UiPool *pool, void *item) {
    u32 irq;
    int next;

    irq = OS_DisableIrqMask(IRQ_VBLANK);
    next = FX_ModS32(pool->tail + 1, pool->size);
    if (next == pool->head) {
        OS_HaltForever();
    }
    pool->items[pool->tail] = item;
    pool->tail = next;
    OS_EnableIrqMask(irq);
}
