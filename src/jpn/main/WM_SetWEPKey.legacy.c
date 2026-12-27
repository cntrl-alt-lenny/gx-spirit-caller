#include <nitro/os_cache.h>
#include <nitro/wm.h>

typedef struct Callback Callback;

extern void WMi_SetCallbackTable(int index, int callback);
extern int WMi_SendCommand(int command, int count, int a2, void *a3);

int WM_SetWEPKey(void (*callback)(Callback *), int a1, void *a2) {
    int r;

    r = WMi_CheckIdle();
    if (r != 0) {
        return r;
    }
    if ((unsigned int)a1 > 3) {
        return 6;
    }
    if (a1 != 0) {
        if (a2 == 0) {
            return 6;
        }
        DC_StoreRange(a2, 0x50);
    }
    WMi_SetCallbackTable(0x14, (int)callback);
    r = WMi_SendCommand(0x14, 2, a1, a2);
    if (r == 0) {
        r = 2;
    }
    return r;
}
