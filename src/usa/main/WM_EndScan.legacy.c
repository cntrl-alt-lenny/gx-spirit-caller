/* WM_EndScan: StyleA WMi_SendCommand-family -> WMi_CheckStateEx(1,5) guard; WMi_SetCallbackTable(11,a0); WMi_SendCommand(11,0). */
#include <nitro/wm.h>

extern void WMi_SetCallbackTable(int code, int x);
extern int WMi_SendCommand(int code, int z);
int WM_EndScan(int a0) {
    int r = WMi_CheckStateEx(1, 5);
    if (r != 0) return r;
    WMi_SetCallbackTable(11, a0);
    r = WMi_SendCommand(11, 0);
    return r == 0 ? 2 : r;
}
