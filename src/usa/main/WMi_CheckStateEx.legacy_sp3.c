#include <nitro/os_cache.h>
#include <nitro/wm.h>

typedef struct {
    int f0;
    unsigned short *id;
} Table;

extern Table *gWmSystemWork;

int WMi_CheckStateEx(int count, ...) {
    char *ap;
    int result;
    unsigned short id;
    int rc = WMi_CheckInitialized();
    if (rc != 0) {
        return rc;
    }
    DC_InvalidateRange(gWmSystemWork->id, 2);
    id = *gWmSystemWork->id;
    ap = (char *)((((int)&count) & ~3) + 4);
    result = 3;
    if (count == 0) {
        return 3;
    }
    do {
        ap += 4;
        if (*(int *)(ap - 4) == id) {
            result = 0;
        }
    } while (--count != 0);
    return result;
}
