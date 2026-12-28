#include "../game/wireless_library.h"

#include <nitro/wm.h>

extern void WMi_SetCallbackTable(int index, int callback);
extern int WMi_SendCommand(int command, unsigned short count, ...);

int WM_EndScan(WmCallback callback) {
    int r = WMi_CheckStateEx(1, 5);

    if (r != 0) {
        return r;
    }
    WMi_SetCallbackTable(11, (int)callback);
    r = WMi_SendCommand(11, 0);
    return r == 0 ? 2 : r;
}
