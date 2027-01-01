#include "game/wireless_library.h"
#include "game/wm_operations.h"
#include <nitro/os_cache.h>
#include <nitro/wm.h>

/* Starts the exchange of data with an access point; what it sends goes to `buffer`. */
int WM_StartDCF(int callback, void *buffer, unsigned int size) {
    WmWork *work = WMi_GetSystemWork();
    int result = WMi_CheckStateEx(1, WM_STATE_CHILD);
    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    DC_InvalidateRange(&work->status->dcfStarted, 4);
    if (work->status->dcfStarted == 1) {
        return WM_ERRCODE_ILLEGAL_STATE;
    }
    if (size < 0x10) {
        return WM_ERRCODE_INVALID_PARAM;
    }
    if (buffer == 0) {
        return WM_ERRCODE_INVALID_PARAM;
    }
    DC_StoreRange(buffer, size);
    WMi_SetCallbackTable(WM_COMMAND_START_DCF, callback);
    result = WMi_SendCommand(WM_COMMAND_START_DCF, 2, buffer, size);
    if (result == WM_ERRCODE_SUCCESS) {
        result = WM_ERRCODE_OPERATING;
    }
    return result;
}
