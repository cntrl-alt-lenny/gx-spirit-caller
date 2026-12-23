#pragma thumb on
#include "ov004_warp.h"
/* calloc. */
void *func_ov004_021df1ec(int count, int size) {
    void *p;
    count *= size;
    p = data_ov004_02292334(count);
    if (p != 0) func_020a72e0(p, 0, count);
    return p;
}
