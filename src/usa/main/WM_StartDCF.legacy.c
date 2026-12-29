#include "../game/wireless_library.h"
#include "../game/wm_operations.h"
#include <nitro/os_cache.h>
#include <nitro/wm.h>

int WM_StartDCF(int callback, void *buffer, unsigned int size) {
    WmWork *ctx = WMi_GetSystemWork();
    int result = WMi_CheckStateEx(1, 8);
    if (result != 0) {
        return result;
    }
    DC_InvalidateRange(&ctx->status->dcfStarted, 4);
    if (ctx->status->dcfStarted == 1) {
        return 3;
    }
    if (size < 0x10) {
        return 6;
    }
    if (buffer == 0) {
        return 6;
    }
    DC_StoreRange(buffer, size);
    WMi_SetCallbackTable(0x11, callback);
    result = WMi_SendCommand(0x11, 2, buffer, size);
    if (result == 0) {
        result = 2;
    }
    return result;
}
