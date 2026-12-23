#include "ov004_wifi.h"

void func_ov004_021fe70c(UiPool *queue, void *item) {
    unsigned int old;
    int next;

    old = func_020904f4(1);
    next = func_0208bca0(queue->tail + 1, queue->size);
    if (next == queue->head) {
        func_02093b08();
    }
    queue->items[queue->tail] = item;
    queue->tail = next;
    func_0209053c(old);
}
