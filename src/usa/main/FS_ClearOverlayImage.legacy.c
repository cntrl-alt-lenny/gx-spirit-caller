#include <nitro/mi.h>
#include <nitro/os_cache.h>

typedef struct {
    int pad0;
    char *base;
    int start;
    int len;
} Region;

extern void IC_InvalidateRange(void *ptr, int size);

void FS_ClearOverlayImage(Region *r) {
    char *base = r->base;
    int start = r->start;
    int end = start + r->len;
    IC_InvalidateRange(base, end);
    DC_InvalidateRange(base, end);
    MI_CpuFill8(base + start, 0, end - start);
}
