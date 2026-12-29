#include "../game/wm_operations.h"
#include <nitro/wm.h>

int WM_PowerOff(WmCallback callback) {
    int r = WMi_CheckStateEx(1, 2);

    if (r != 0) {
        return r;
    }
    WMi_SetCallbackTable(6, (int)callback);
    r = WMi_SendCommand(6, 0);
    return r == 0 ? 2 : r;
}
