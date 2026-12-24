#pragma thumb on
#include "ov004_aoss.h"

/* malloc. */
void *Ov004_AossMalloc(int size) {
    return gOv004_AossMallocFunc(size);
}
