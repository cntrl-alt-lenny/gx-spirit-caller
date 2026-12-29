#include "../game/wireless_library.h"
#include <nitro/os_cache.h>
#include <nitro/wm.h>

/* Keep data until an accepted asynchronous send completes. Parents need a connected child. */
int WM_SetMPDataToPortEx(WmCallback callback, void *arg, void *data, unsigned int size,
    unsigned short aids, unsigned short port, unsigned short priority) {
    unsigned short peers = 1;   /* a child has its parent */
    int result;
    WmStatus *status;

    status = ((WmWork *)WMi_GetSystemWork())->status;
    result = WMi_CheckStateEx(2, WM_STATE_PARENT_MP, WM_STATE_CHILD_MP);
    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    DC_InvalidateRange(&status->mpSendSize, sizeof(status->mpSendSize));
    DC_InvalidateRange(&status->isChild, sizeof(status->isChild));
    if (status->isChild == 0) {
        DC_InvalidateRange(&status->childAids, sizeof(status->childAids));
        peers = status->childAids;
        DC_InvalidateRange(&status->mpReadyAids, sizeof(status->mpReadyAids));
    }
    if (data == 0) {
        return WM_ERRCODE_INVALID_PARAM;
    }
    if (peers == 0) {
        return WM_ERRCODE_NO_CHILD;
    }
    DC_InvalidateRange(&status->excludedSendAddress, 2);
    if (data == status->excludedSendAddress) {
        return WM_ERRCODE_INVALID_PARAM;
    }
    if (size > WM_MP_DATA_MAX) {
        return WM_ERRCODE_INVALID_PARAM;
    }
    if (size == 0) {
        return WM_ERRCODE_INVALID_PARAM;
    }
    DC_StoreRange(data, size);
    result = WMi_SendCommand(WM_COMMAND_SET_MP_DATA, 7, data, size, aids, port, priority, callback,
        arg);
    return result == WM_ERRCODE_SUCCESS ? WM_ERRCODE_OPERATING : result;
}
