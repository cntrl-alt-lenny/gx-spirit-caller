#include "../game/heap_ops.h"

struct FndHeapHead;

void NNS_FndFreeToFrmHeap(void *p, int flags) {
    if (flags & 1) {
        FreeHead(p);
    }
    if (flags & 2) {
        FreeTail(p);
    }
}
