#include "game/wm_operations.h"
#include <nitro/wm.h>

int WM_PowerOn(WmCallback callback) {
    int result = WMi_CheckStateEx(1, WM_STATE_ENABLED);

    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    WMi_SetCallbackTable(WM_COMMAND_POWER_ON, (int)callback);
    result = WMi_SendCommand(WM_COMMAND_POWER_ON, 0);
    return result == WM_ERRCODE_SUCCESS ? WM_ERRCODE_OPERATING : result;
}
