#include <nitro/mi.h>
#include <nitro/os_cache.h>
#include <nitro/wm.h>

extern void WMi_SetCallbackTable(int index, int callback);
extern int WMi_SendCommand(int command, unsigned short count, int, int, ...);
extern unsigned char data_021a97c0[];

int WM_SetGameInfo(int callback, void *data, unsigned int size, int d, unsigned short e,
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
    MIi_CpuCopy16(data, data_021a97c0, size);
    DC_StoreRange(data_021a97c0, size);
    WMi_SetCallbackTable(0x18, callback);
    r = WMi_SendCommand(0x18, 5, (int)data_021a97c0, size, d, e, f);
    return r == 0 ? 2 : r;
}
