#include "ov004_wifi.h"

void func_ov004_02200224(void *place, void *object) {
    UiNode *next = place;
    UiNode *node = object;
    unsigned int old = OS_DisableIrqMask(1);
    next->prev->next = node;
    node->prev = next->prev;
    node->next = next;
    next->prev = node;
    OS_EnableIrqMask(old);
}
