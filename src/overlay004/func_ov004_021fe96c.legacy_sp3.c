#include "ov004_wifi.h"

void func_ov004_021fe96c(UiPool *queue, void *item) {
    unsigned int old;
    int next;

    old = func_020905dc(1);
    next = func_0208bd88(queue->tail + 1, queue->size);
    if (next == queue->head) {
        func_02093bfc();
    }
    queue->items[queue->tail] = item;
    queue->tail = next;
    func_02090624(old);
}
