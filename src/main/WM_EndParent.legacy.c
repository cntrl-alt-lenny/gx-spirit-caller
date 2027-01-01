#include "game/wireless_library.h"

#include <nitro/wm.h>

int WM_EndParent(WmCallback callback) {
    int result = WMi_CheckStateEx(1, WM_STATE_PARENT);

    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    WMi_SetCallbackTable(WM_COMMAND_END_PARENT, (int)callback);
    result = WMi_SendCommand(WM_COMMAND_END_PARENT, 0);
    return result == WM_ERRCODE_SUCCESS ? WM_ERRCODE_OPERATING : result;
}
