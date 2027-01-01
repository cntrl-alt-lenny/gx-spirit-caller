#include "game/wm_operations.h"
#include <nitro/wm.h>

int WM_PowerOff(WmCallback callback) {
    int result = WMi_CheckStateEx(1, WM_STATE_IDLE);

    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    WMi_SetCallbackTable(WM_COMMAND_POWER_OFF, (int)callback);
    result = WMi_SendCommand(WM_COMMAND_POWER_OFF, 0);
    return result == WM_ERRCODE_SUCCESS ? WM_ERRCODE_OPERATING : result;
}
