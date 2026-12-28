/* WM_GetMPSendBufferSize: one packet, rounded up to whole cache lines. 0 in a wrong state. */
#include "../game/wireless_library.h"
#include <nitro/os_cache.h>
#include <nitro/wm.h>

int WM_GetMPSendBufferSize(void) {
    WmWork *work = WMi_GetSystemWork();

    if (WMi_CheckStateEx(2, WM_STATE_PARENT, WM_STATE_CHILD) != 0) {
        return 0;
    }
    DC_InvalidateRange(&work->status->mpStarted, sizeof(work->status->mpStarted));
    if (work->status->mpStarted == 1) {
        return 0;
    }
    DC_InvalidateRange(&work->status->mpSendSize, 4);
    return (work->status->mpSendSize + 0x1f) & ~0x1f;
}
