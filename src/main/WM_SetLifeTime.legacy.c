#include "game/wireless_library.h"
#include <nitro/wm.h>

/* Passes four times on to the other processor; which is which does not show here. */
int WM_SetLifeTime(int callback, int b, int c, int d, unsigned short e) {
    int result = WMi_CheckIdle();

    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    WMi_SetCallbackTable(WM_COMMAND_SET_LIFE_TIME, callback);
    result = WMi_SendCommand(WM_COMMAND_SET_LIFE_TIME, 4, b, c, d, e);
    return result == WM_ERRCODE_SUCCESS ? WM_ERRCODE_OPERATING : result;
}
