/* AllocFromTail_frmheap: carve size bytes off the top of the arena (hi moves down,
 * result aligned down to align); clear them first when the arena's flag bit
 * (word at -4) asks for it; 0 when it would cross lo. */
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
