#pragma thumb on
#include "ov004_warp.h"
/* calloc. */
void *func_ov004_021df400(int count, int size) {
    void *p;
    count *= size;
    p = data_ov004_02292594(count);
    if (p != 0) func_020a73d4(p, 0, count);
    return p;
}
