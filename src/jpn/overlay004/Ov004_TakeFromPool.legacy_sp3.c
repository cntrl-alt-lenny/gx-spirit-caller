#include "ov004_wifi.h"

/* Returns 0 if the pool is empty. */
void *Ov004_TakeFromPool(UiPool *pool) {
    void *item = 0;
    u32 irq = OS_DisableIrqMask(IRQ_VBLANK);

    if (pool->head != pool->tail) {
        pool->tail = FX_ModS32(pool->tail + pool->size - 1, pool->size);
        item = pool->items[pool->tail];
    }
    OS_EnableIrqMask(irq);
    return item;
}
