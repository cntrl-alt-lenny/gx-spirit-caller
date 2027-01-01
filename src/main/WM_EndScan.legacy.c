#include "game/wm_operations.h"
#include "game/wireless_library.h"

#include <nitro/wm.h>

int WM_EndScan(WmCallback callback) {
    int result = WMi_CheckStateEx(1, WM_STATE_SCAN);

    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    WMi_SetCallbackTable(WM_COMMAND_END_SCAN, (int)callback);
    result = WMi_SendCommand(WM_COMMAND_END_SCAN, 0);
    return result == WM_ERRCODE_SUCCESS ? WM_ERRCODE_OPERATING : result;
}
