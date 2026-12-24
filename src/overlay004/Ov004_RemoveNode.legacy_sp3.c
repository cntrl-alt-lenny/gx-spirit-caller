#include "ov004_wifi.h"

void Ov004_RemoveNode(void *item) {
    UiNode *node = item;
    u32 mask = OS_DisableIrqMask(IRQ_VBLANK);

    node->prev->next = node->next;
    node->next->prev = node->prev;
    node->next = 0;
    node->prev = node->next;
    OS_EnableIrqMask(mask);
}
