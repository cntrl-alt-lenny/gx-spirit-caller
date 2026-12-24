#include "ov004_wifi.h"

/* A pool of `count` objects that follow each other. */
UiPool *Ov004_CreateFilledPool(int count, void *objects, int size) {
    UiPool *pool = Ov004_CreateEmptyPool(count);
    int i;

    for (i = 0; i < count; i++) {
        pool->items[i] = objects;
        objects += size;
    }
    pool->tail = count;
    return pool;
}
