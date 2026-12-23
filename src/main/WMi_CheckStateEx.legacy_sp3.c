#include <nitro/os_cache.h>
#include <nitro/wm.h>

typedef struct {
    int f0;
    unsigned short *id;
} Table;

extern Table *data_021a8d2c;

int WMi_CheckStateEx(int count, ...) {
    char *ap;
    int result;
    unsigned short id;
    int rc = WMi_CheckInitialized();
    if (rc != 0) {
        return rc;
    }
    DC_InvalidateRange(data_021a8d2c->id, 2);
    id = *data_021a8d2c->id;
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
