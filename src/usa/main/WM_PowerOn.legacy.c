#include "../game/wm_operations.h"
#include <nitro/wm.h>

int WM_PowerOn(WmCallback callback) {
    int r = WMi_CheckStateEx(1, 1);

    if (r != 0) {
        return r;
    }
    WMi_SetCallbackTable(5, (int)callback);
    r = WMi_SendCommand(5, 0);
    return r == 0 ? 2 : r;
}
