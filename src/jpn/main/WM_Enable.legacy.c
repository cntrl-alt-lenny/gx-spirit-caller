#include "../game/wireless_library.h"
#include <nitro/wm.h>

int WM_Enable(int callback) {
    WmWork *work;
    int result = WMi_CheckStateEx(1, WM_STATE_INITIALIZED);

    if (result != 0) {
        return result;
    }

    WMi_SetCallbackTable(WM_COMMAND_ENABLE, callback);
    work = WMi_GetSystemWork();
    result = WMi_SendCommand(WM_COMMAND_ENABLE, 3, work->unk000, work->status, work->eventBuffer);

    return (result == 0) ? WM_ERRCODE_OPERATING : result;
}
