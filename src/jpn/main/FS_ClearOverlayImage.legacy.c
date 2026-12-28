#include "../game/file_system.h"

#include <nitro/mi.h>
#include <nitro/os_cache.h>


extern void IC_InvalidateRange(void *ptr, int size);

void FS_ClearOverlayImage(FsOverlayInfo *r) {
    unsigned char *base = r->ramStart;
    int start = r->ramSize;
    int end = start + r->bssSize;
    IC_InvalidateRange(base, end);
    DC_InvalidateRange(base, end);
    MI_CpuFill8(base + start, 0, end - start);
}
