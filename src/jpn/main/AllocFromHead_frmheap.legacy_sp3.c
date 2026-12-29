/* Allocate upwards, clearing the alignment gap too when the clear flag is set. Return null if
 * the block would cross the tail. */
#include "../game/heap_ops.h"
#include "../game/library_objects.h"

#include <nitro/mi.h>

void *AllocFromHead_frmheap(FndFrmHeapBody *a, unsigned int size, unsigned int align) {
    unsigned int bottom = (unsigned int)a->headAlloc;
    unsigned int p = ~(align - 1) & ((align - 1) + bottom);
    unsigned int end = size + p;
    unsigned int n;

    if (end > (unsigned int)a->tailAlloc) {
        return 0;
    }
    n = end - bottom;
    if ((unsigned short)(((unsigned int *)a)[-1] & 0xff) & 1) {
        Fill32(0, a->headAlloc, n);
    }
    a->headAlloc = (void *)end;
    return (void *)p;
}
