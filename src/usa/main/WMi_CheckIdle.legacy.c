#include <nitro/wm.h>

extern int DC_InvalidateRange(int p, int k);
extern int *gWmSystemWork;

int WMi_CheckIdle(void) {
    int r = WMi_CheckInitialized();
    if (r != 0) {
        return r;
    }
    DC_InvalidateRange(gWmSystemWork[1], 2);
    unsigned short v = *(unsigned short *)gWmSystemWork[1];
    return (v <= 1) ? 3 : 0;
}
