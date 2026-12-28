#include <nitro/wm.h>

typedef struct Callback Callback;
extern void WMi_SetCallbackTable(int index, int callback);
extern int WMi_SendCommand(int command, unsigned short count, ...);

int WM_End(void (*callback)(Callback *)) {
    int r = WMi_CheckStateEx(1, 2);

    if (r != 0) {
        return r;
    }
    WMi_SetCallbackTable(2, (int)callback);
    r = WMi_SendCommand(2, 0);
    return r == 0 ? 2 : r;
}
