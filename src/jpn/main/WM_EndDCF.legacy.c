#include "../game/wm_operations.h"
#include "../game/wireless_library.h"
#include <nitro/os_cache.h>
#include <nitro/wm.h>

int WM_EndDCF(WmCallback callback) {
    WmWork *work = WMi_GetSystemWork();
    int result = WMi_CheckStateEx(1, WM_STATE_CHILD_DCF);

    if (result != 0) {
        return result;
    }

    DC_InvalidateRange(&work->status->dcfStarted, sizeof(work->status->dcfStarted));
    if (work->status->dcfStarted == 0) {
        return WM_ERRCODE_ILLEGAL_STATE;
    }

    WMi_SetCallbackTable(WM_COMMAND_END_DCF, (int)callback);
    result = WMi_SendCommand(WM_COMMAND_END_DCF, 0);

    return (result == 0) ? WM_ERRCODE_OPERATING : result;
}
