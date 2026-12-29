#include "../game/wireless_library.h"
#include <nitro/wm.h>

int WM_SetBeaconIndication(int callback, int enabled) {
    int r = WMi_CheckIdle();

    if (r != 0) {
        return r;
    }
    if (enabled != 0 && enabled != 1) {
        return 6;
    }
    WMi_SetCallbackTable(0x19, callback);
    r = WMi_SendCommand(0x19, 1, enabled);
    return r == 0 ? 2 : r;
}
