#include "../game/wireless_library.h"
#include <nitro/wm.h>

/* Pass the same three work areas as WM_Initialize. */
int WM_Enable(int callback) {
    WmWork *work;
    int result = WMi_CheckStateEx(1, WM_STATE_INITIALIZED);

    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }

    WMi_SetCallbackTable(WM_COMMAND_ENABLE, callback);
    work = WMi_GetSystemWork();
    result = WMi_SendCommand(WM_COMMAND_ENABLE, 3, work->unk000, work->status, work->eventBuffer);

    return (result == WM_ERRCODE_SUCCESS) ? WM_ERRCODE_OPERATING : result;
}
