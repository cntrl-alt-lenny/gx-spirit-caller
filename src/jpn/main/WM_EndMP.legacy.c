#include "../game/wireless_library.h"
#include <nitro/os_cache.h>
#include <nitro/wm.h>

int WM_EndMP(WmCallback callback) {
    WmWork *work = WMi_GetSystemWork();
    int result = WMi_CheckStateEx(2, WM_STATE_PARENT_MP, WM_STATE_CHILD_MP);

    if (result != 0) {
        return result;
    }

    DC_InvalidateRange(&work->status->mpStarted, sizeof(work->status->mpStarted));
    if (work->status->mpStarted == 0) {
        return WM_ERRCODE_ILLEGAL_STATE;
    }

    WMi_SetCallbackTable(WM_COMMAND_END_MP, (int)callback);
    result = WMi_SendCommand(WM_COMMAND_END_MP, 0);

    return (result == 0) ? WM_ERRCODE_OPERATING : result;
}
