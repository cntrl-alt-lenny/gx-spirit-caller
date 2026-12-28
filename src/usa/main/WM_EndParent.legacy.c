#include <nitro/wm.h>

typedef struct Callback Callback;
extern void WMi_SetCallbackTable(int index, int callback);
extern int WMi_SendCommand(int command, unsigned short count, ...);

int WM_EndParent(void (*callback)(Callback *)) {
    int r = WMi_CheckStateEx(1, 7);

    if (r != 0) {
        return r;
    }
    WMi_SetCallbackTable(9, (int)callback);
    r = WMi_SendCommand(9, 0);
    return r == 0 ? 2 : r;
}
