/* WM_ReadStatus: copies the first WM_STATUS_COPY_SIZE bytes of the library's status. */
#include "../game/wireless_library.h"
#include <nitro/mi.h>
#include <nitro/os_cache.h>
#include <nitro/wm.h>

int WM_ReadStatus(void *status) {
    WmWork *work = WMi_GetSystemWork();
    int result = WMi_CheckInitialized();

    if (result != 0) {
        return result;
    }
    if (status == 0) {
        return WM_ERRCODE_INVALID_PARAM;
    }
    DC_InvalidateRange(work->status, WM_STATUS_COPY_SIZE);
    MIi_CpuCopyFast(work->status, status, WM_STATUS_COPY_SIZE);
    return WM_ERRCODE_SUCCESS;
}
