#include "game/wireless_library.h"
#include <nitro/wm.h>

/* `enabled`: 1 reports each beacon as an event, 0 does not. */
int WM_SetBeaconIndication(int callback, int enabled) {
    int result = WMi_CheckIdle();

    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    if (enabled != 0 && enabled != 1) {
        return WM_ERRCODE_INVALID_PARAM;
    }
    WMi_SetCallbackTable(WM_COMMAND_SET_BEACON_INDICATION, callback);
    result = WMi_SendCommand(WM_COMMAND_SET_BEACON_INDICATION, 1, enabled);
    return result == WM_ERRCODE_SUCCESS ? WM_ERRCODE_OPERATING : result;
}
