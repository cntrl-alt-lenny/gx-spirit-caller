#include <nitro/mi.h>

typedef unsigned int u32;
#include "game/mb_image_region.h"
extern void MI_CpuCopyBytes(const void *source, void *dest, u32 size);
void Mb_UpdateImageRange(ImageRegion *p, u32 start, u32 end, int clear) {
    u32 base = p->start;
    u32 size = p->size;
    if (start < 0x4000) {
        start = 0x4000;
    }
    if (end > 0x8000) {
        end = 0x8000;
    }
    if (start < base) {
        start = base;
    }
    if (end > base + size) {
        end = base + size;
    }
    if (start >= end) {
        return;
    }
    if (clear) {
        MI_CpuFill8(p->dest + start, 0, end - start);
    } else {
        MI_CpuCopyBytes(p->source + start, p->dest + start, end - start);
    }
}
