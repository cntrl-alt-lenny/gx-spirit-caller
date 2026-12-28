#include <nitro/wm.h>

extern void WMi_SetCallbackTable(int index, int callback);
extern int WMi_SendCommand(int command, unsigned short count, ...);

int WM_PowerOff(int callback) {
    int r = WMi_CheckStateEx(1, 2);

    if (r != 0) {
        return r;
    }
    WMi_SetCallbackTable(6, callback);
    r = WMi_SendCommand(6, 0);
    return r == 0 ? 2 : r;
}
