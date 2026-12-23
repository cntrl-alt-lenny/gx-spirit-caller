#include "ov004_wifi.h"

void func_ov004_02200000(void *object) {
    UiNode *node = object;
    unsigned int old = func_020904f4(1);
    node->prev->next = node->next;
    node->next->prev = node->prev;
    node->next = 0;
    node->prev = node->next;
    func_0209053c(old);
}
