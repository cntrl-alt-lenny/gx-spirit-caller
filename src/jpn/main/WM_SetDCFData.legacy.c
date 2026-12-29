/* WM_SetDCFData: sends data to a MAC address, over an access point. */
#include "../game/wireless_library.h"
#include <nitro/os_cache.h>
#include <nitro/wm.h>

extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);

int WM_SetDCFData(WmCallback callback, const void *mac, void *data, unsigned int size) {
    WmWork *work = WMi_GetSystemWork();
    int result;
    int macWords[2];

    result = WMi_CheckStateEx(1, WM_STATE_CHILD_DCF);
    if (result != 0) {
        return result;
    }
    DC_InvalidateRange(&work->status->dcfStarted, sizeof(work->status->dcfStarted));
    if (work->status->dcfStarted == 0) {
        return WM_ERRCODE_ILLEGAL_STATE;
    }
    if (size > WM_DCF_DATA_MAX) {
        return WM_ERRCODE_INVALID_PARAM;
    }
    DC_StoreRange(data, size);
    WMi_SetCallbackTable(WM_COMMAND_SET_DCF_DATA, (int)callback);
    MI_CpuCopyBytes(mac, macWords, 6);
    result = WMi_SendCommand(WM_COMMAND_SET_DCF_DATA, 4, macWords[0], macWords[1], data, size);
    return result == 0 ? WM_ERRCODE_OPERATING : result;
}
