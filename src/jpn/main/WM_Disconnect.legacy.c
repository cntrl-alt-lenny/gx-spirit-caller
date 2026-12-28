#include <nitro/os_cache.h>
#include <nitro/wm.h>

#include "../game/wireless_library.h"

/* A parent names a connected child. A child uses zero to disconnect from its parent. */
int WM_Disconnect(WmCallback callback, unsigned int aid) {
    WmWork *work = WMi_GetSystemWork();
    int result = WMi_CheckStateEx(5, WM_STATE_PARENT, WM_STATE_PARENT_MP, WM_STATE_CHILD,
        WM_STATE_CHILD_MP, WM_STATE_CHILD_DCF);

    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    if (work->status->state == WM_STATE_PARENT || work->status->state == WM_STATE_PARENT_MP) {
        if (aid < 1 || aid > WM_AID_COUNT - 1) {
            return WM_ERRCODE_INVALID_PARAM;
        }
        DC_InvalidateRange(&work->status->childAids, sizeof(work->status->childAids));
        if ((work->status->childAids & (1 << aid)) == 0) {
            return WM_ERRCODE_NO_CHILD;
        }
    } else {
        if (aid != 0) {
            return WM_ERRCODE_INVALID_PARAM;
        }
    }
    WMi_SetCallbackTable(WM_COMMAND_DISCONNECT, (int)callback);
    result = WMi_SendCommand(WM_COMMAND_DISCONNECT, 1, 1 << aid);
    return result == WM_ERRCODE_SUCCESS ? WM_ERRCODE_OPERATING : result;
}
