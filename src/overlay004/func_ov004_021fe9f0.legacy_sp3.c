#include "ov004_wifi.h"

UiPool *func_ov004_021fe9f0(int count, void *base, int stride) {
    UiPool *list = func_ov004_021fea30(count);
    int i;

    for (i = 0; i < count; i++) {
        list->items[i] = base;
        base += stride;
    }
    list->tail = count;
    return list;
}
