#include "ov004_wifi.h"

UiPool *func_ov004_021fea30(int count) {
    UiPool *pool = func_ov004_021ff9a0(((count + 1) << 2) + 8, 4);
    pool->size = count + 1;
    pool->head = 0;
    pool->tail = 0;
    return pool;
}
