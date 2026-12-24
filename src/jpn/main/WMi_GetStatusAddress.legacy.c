/* WMi_GetStatusAddress: StyleA -> WMi_CheckInitialized() ? 0 : g->f4. */
#include <nitro/wm.h>

extern int *data_021a8c4c;
int WMi_GetStatusAddress(void) {
    int r = WMi_CheckInitialized();
    return r != 0 ? 0 : data_021a8c4c[1];
}
