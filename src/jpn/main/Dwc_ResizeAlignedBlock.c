#include "../game/dwc_memory.h"
#include "../game/dwc_status.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);

void *Dwc_ResizeAlignedBlock(int allocationKind, void *p, int oldSize, int newSize, int align) {
    void *r;
    r = gDwcAllocFunc(allocationKind, newSize, align);
    if (r == 0) {
        return 0;
    }
    if (p != 0) {
        MI_CpuCopyBytes(p, r, newSize);
        gDwcFreeFunc(allocationKind, p, oldSize);
    }
    return r;
}
