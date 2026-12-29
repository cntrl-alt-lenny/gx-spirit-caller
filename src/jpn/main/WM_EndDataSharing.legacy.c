#include "../game/wm_operations.h"
#include "../game/wireless_library.h"

int WM_EndDataSharing(WmDataSharing *sharing) {
    if (sharing == 0) {
        return WM_ERRCODE_INVALID_PARAM;
    }
    if (sharing->aids == 0) {
        return WM_ERRCODE_ILLEGAL_STATE;
    }
    WM_SetPortCallback(sharing->port, 0, 0);
    sharing->aids = 0;
    sharing->status = WM_SHARING_ENDED;
    return WM_ERRCODE_SUCCESS;
}
