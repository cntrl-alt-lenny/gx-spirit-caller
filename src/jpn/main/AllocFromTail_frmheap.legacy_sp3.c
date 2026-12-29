/* Allocate downwards, clearing the alignment gap too when the clear flag is set. Return null if
 * the block would cross the head. */
#include "../game/heap_ops.h"
#include "../game/library_objects.h"
#include <nitro/mi.h>

void *AllocFromTail_frmheap(FndFrmHeapBody *a, unsigned int size, unsigned int align) {
    unsigned int top = (unsigned int)a->tailAlloc;
    unsigned int p = ~(align - 1) & (top - size);

    unsigned int n;

    if (p < (unsigned int)a->headAlloc) {
        return 0;
    }
    n = top - p;
    if ((unsigned short)(((unsigned int *)a)[-1] & 0xff) & 1) {
        Fill32(0, (void *)p, n);
    }
    a->tailAlloc = (void *)p;
    return (void *)p;
}
