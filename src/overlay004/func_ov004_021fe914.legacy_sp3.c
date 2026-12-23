#include "ov004_wifi.h"

void *func_ov004_021fe914(UiPool *list) {
    char *item = 0;
    unsigned int irq = OS_DisableIrqMask(1);

    if (list->head != list->tail) {
        list->tail = FX_ModS32(list->tail + list->size - 1, list->size);
        item = list->items[list->tail];
    }
    OS_EnableIrqMask(irq);
    return item;
}
