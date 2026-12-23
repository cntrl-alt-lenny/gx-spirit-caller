#include "ov004_wifi.h"

void *func_ov004_021fe6b4(UiPool *list) {
    char *item = 0;
    unsigned int irq = func_020904f4(1);

    if (list->head != list->tail) {
        list->tail = func_0208bca0(list->tail + list->size - 1, list->size);
        item = list->items[list->tail];
    }
    func_0209053c(irq);
    return item;
}
