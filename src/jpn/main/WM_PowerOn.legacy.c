#include <nitro/wm.h>

extern void WMi_SetCallbackTable(int index, int callback);
extern int WMi_SendCommand(int command, unsigned short count, ...);

int WM_PowerOn(int callback) {
    int r = WMi_CheckStateEx(1, 1);

    if (r != 0) {
        return r;
    }
    WMi_SetCallbackTable(5, callback);
    r = WMi_SendCommand(5, 0);
    return r == 0 ? 2 : r;
}
