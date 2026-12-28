#include <nitro/wm.h>
#include "../game/wireless_library.h"

int WM_Reset(WmCallback callback) {
    int r = WMi_CheckIdle();

    if (r != 0) {
        return r;
    }
    WMi_SetCallbackTable(WM_COMMAND_RESET, (int)callback);
    r = WMi_SendCommand(WM_COMMAND_RESET, 0);
    return r == 0 ? WM_ERRCODE_OPERATING : r;
}
