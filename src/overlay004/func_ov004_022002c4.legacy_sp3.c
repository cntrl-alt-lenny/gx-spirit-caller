#include "ov004_wifi.h"

UiList *func_ov004_022002c4(void) {
    UiList *node = func_ov004_021ff9a0(0x10, 4);

    node->first.prev = 0;
    node->first.next = &node->last;
    node->last.prev = &node->first;
    node->last.next = 0;
    return node;
}
