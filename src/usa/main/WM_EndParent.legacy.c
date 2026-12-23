/* WM_EndParent: StyleA dd30-family -> db88(1,7) guard; de5c(9,a0); dd30(9,0). */
#include <nitro/wm.h>

typedef struct Callback Callback;
extern void WMi_SetCallbackTable(int code, int x);
extern int WMi_SendCommand(int code, int z);
int WM_EndParent(void (*callback)(Callback *)) {
    int r = WMi_CheckStateEx(1, 7);
    if (r != 0) return r;
    WMi_SetCallbackTable(9, (int)callback);
    r = WMi_SendCommand(9, 0);
    return r == 0 ? 2 : r;
}
