#include "../game/wireless_library.h"
#include <nitro/wm.h>

/* What `option` does is not known; both callers pass 1. */
int WMi_StartParentEx(void *callback, int option) {
    WmWork *work;
    int result = WMi_CheckStateEx(1, WM_STATE_IDLE);

    if (result != 0) {
        return result;
    }

    work = WMi_GetSystemWork();
    work->aid = 0;
    work->connectedAids = 0;

    WMi_SetCallbackTable(WM_COMMAND_START_PARENT, (int)callback);
    result = WMi_SendCommand(WM_COMMAND_START_PARENT, 1, option);

    return (result == 0) ? WM_ERRCODE_OPERATING : result;
}
