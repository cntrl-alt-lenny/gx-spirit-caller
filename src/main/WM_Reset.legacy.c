#include <nitro/wm.h>

typedef struct Callback Callback;
extern void WMi_SetCallbackTable(int index, int callback);
extern int WMi_SendCommand(int command, int count);

int WM_Reset(void (*callback)(Callback *)) {
    int r = WMi_CheckIdle();

    if (r != 0) {
        return r;
    }
    WMi_SetCallbackTable(1, (int)callback);
    r = WMi_SendCommand(1, 0);
    return r == 0 ? 2 : r;
}
