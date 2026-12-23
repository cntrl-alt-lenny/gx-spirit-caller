#include "ov004_wifi.h"

void func_ov004_021fffc4(void *place, void *object) {
    UiNode *next = place;
    UiNode *node = object;
    unsigned int old = func_020904f4(1);
    next->prev->next = node;
    node->prev = next->prev;
    node->next = next;
    next->prev = node;
    func_0209053c(old);
}
