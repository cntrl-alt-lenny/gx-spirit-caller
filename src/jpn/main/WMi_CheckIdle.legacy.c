#include <nitro/wm.h>

extern int DC_InvalidateRange(int p, int k);
extern int *data_021a8c4c;

int WMi_CheckIdle(void) {
    int r = WMi_CheckInitialized();
    if (r != 0) {
        return r;
    }
    DC_InvalidateRange(data_021a8c4c[1], 2);
    unsigned short v = *(unsigned short *)data_021a8c4c[1];
    return (v <= 1) ? 3 : 0;
}
