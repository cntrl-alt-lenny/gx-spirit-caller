/* AllocFromHead_frmheap: carve size bytes off the bottom of the arena (lo moves up,
 * result aligned up to align); clear them first when the arena's flag bit
 * (word at -4) asks for it; 0 when it would cross hi. */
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
