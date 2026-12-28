#include "../game/wireless_library.h"

#include <nitro/mi.h>
#include <nitro/os_cache.h>
#include <nitro/wm.h>

extern void WMi_SetCallbackTable(int index, int callback);
extern int WMi_SendCommand(int command, unsigned short count, ...);
extern unsigned char gWmGameInfoBuffer[];

int WM_SetGameInfo(WmCallback callback, void *data, unsigned int size, int d, unsigned short e,
    unsigned char f) {
    int r = WMi_CheckStateEx(2, 7, 9);

    if (r != 0) {
        return r;
    }
    if (data == 0) {
        return 6;
    }
    if (size > 0x70) {
        return 6;
    }
    MIi_CpuCopy16(data, gWmGameInfoBuffer, size);
    DC_StoreRange(gWmGameInfoBuffer, size);
    WMi_SetCallbackTable(0x18, (int)callback);
    r = WMi_SendCommand(0x18, 5, (int)gWmGameInfoBuffer, size, d, e, f);
    return r == 0 ? 2 : r;
}
