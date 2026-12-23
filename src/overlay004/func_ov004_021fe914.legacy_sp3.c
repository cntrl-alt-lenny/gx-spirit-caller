#include "ov004_wifi.h"

void *func_ov004_021fe914(UiPool *list) {
    char *item = 0;
    unsigned int irq = func_020905dc(1);

    if (list->head != list->tail) {
        list->tail = func_0208bd88(list->tail + list->size - 1, list->size);
        item = list->items[list->tail];
    }
    func_02090624(irq);
    return item;
}
