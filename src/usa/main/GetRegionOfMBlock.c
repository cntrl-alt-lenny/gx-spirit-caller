/* GetRegionOfMBlock: describe the heap block at p: out->start = p - pad (the pad
 * is a 7-bit field of the halfword at +2), out->end = p + 0x10 + size. */
#include "../game/library_objects.h"

typedef struct HeapRegion {
    unsigned int start, end;
} HeapRegion;

void GetRegionOfMBlock(HeapRegion *out, FndMBlock *p) {
    unsigned short pad = (p->attribute >> 8) & 0x7f;
    out->start = (unsigned int)p - pad;
    out->end = p->size + (unsigned int)(p + 1);
}
