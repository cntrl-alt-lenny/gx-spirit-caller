#include "ov004_wifi.h"

/* A pool with room for `count` objects. */
UiPool *Ov004_CreateEmptyPool(int count) {
    UiPool *pool = Ov004_AllocMemory((count + 1) * sizeof(void *) + 8, 4);
    pool->size = count + 1;
    pool->head = 0;
    pool->tail = 0;
    return pool;
}
