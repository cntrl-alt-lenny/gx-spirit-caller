#include "../game/wireless_library.h"
#include <nitro/wm.h>

int WM_SetLifeTime(int callback, int b, int c, int d, unsigned short e) {
    int r = WMi_CheckIdle();

    if (r != 0) {
        return r;
    }
    WMi_SetCallbackTable(0x1d, callback);
    r = WMi_SendCommand(0x1d, 4, b, c, d, e);
    return r == 0 ? 2 : r;
}
