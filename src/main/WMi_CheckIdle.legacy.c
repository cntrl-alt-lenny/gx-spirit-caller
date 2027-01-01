#include "game/wireless_library.h"
#include <nitro/wm.h>

extern int DC_InvalidateRange(int p, int k);

int WMi_CheckIdle(void) {
    int r = WMi_CheckInitialized();
    if (r != 0) {
        return r;
    }
    DC_InvalidateRange((int)gWmSystemWork->status, 2);
    unsigned short v = gWmSystemWork->status->state;
    return (v <= WM_STATE_ENABLED) ? WM_ERRCODE_ILLEGAL_STATE : WM_ERRCODE_SUCCESS;
}
