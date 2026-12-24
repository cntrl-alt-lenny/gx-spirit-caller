#pragma thumb on
#include "ov004_warp.h"

/* calloc. */
void *Ov004_WarpCalloc(int count, int size) {
    void *p;

    count *= size;
    p = gOv004_WarpMallocFunc(count);
    if (p != 0) {
        memset(p, 0, count);
    }
    return p;
}
