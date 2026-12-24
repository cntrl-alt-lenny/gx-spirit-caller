#include "ov004_wifi.h"

/* Puts an object into a list, before another one. */
void Ov004_InsertNode(void *before, void *item) {
    UiNode *next = before;
    UiNode *node = item;
    u32 mask = OS_DisableIrqMask(IRQ_VBLANK);

    next->prev->next = node;
    node->prev = next->prev;
    node->next = next;
    next->prev = node;
    OS_EnableIrqMask(mask);
}
