#include <nitro/wm.h>

extern int *gWmSystemWork;

int WMi_GetStatusAddress(void) {
    int r = WMi_CheckInitialized();
    return r != 0 ? 0 : gWmSystemWork[1];
}
