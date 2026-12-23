#include "ov004_wifi.h"

void func_ov004_021fe70c(UiPool *queue, void *item) {
    unsigned int old;
    int next;

    old = OS_DisableIrqMask(1);
    next = FX_ModS32(queue->tail + 1, queue->size);
    if (next == queue->head) {
        func_02093b08();
    }
    queue->items[queue->tail] = item;
    queue->tail = next;
    OS_EnableIrqMask(old);
}
