#include "ov004_wifi.h"

void func_ov004_02200224(void *place, void *object) {
    UiNode *next = place;
    UiNode *node = object;
    unsigned int old = func_020905dc(1);
    next->prev->next = node;
    node->prev = next->prev;
    node->next = next;
    next->prev = node;
    func_02090624(old);
}
