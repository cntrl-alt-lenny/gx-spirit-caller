#pragma thumb on
#include "ov004_aoss.h"

/* malloc, for the sockets. The name stays, as the baseline mentions it. */
void *Ov004_AllocAossSocketMemory(int name, int size) {
    if (size > 0) {
        return gOv004_AossMallocFunc(size);
    }
    return 0;
}
