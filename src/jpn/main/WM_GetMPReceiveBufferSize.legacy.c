/* WM_GetMPReceiveBufferSize: room for two exchanges, each rounded to whole cache lines. A parent
 * receives a packet from each child, a child one packet. 0 in a wrong state. */
#include "../game/wireless_library.h"
#include <nitro/os_cache.h>
#include <nitro/wm.h>

int WM_GetMPReceiveBufferSize(void) {
    WmWork *work = WMi_GetSystemWork();
    int isParent;
    unsigned short packetSize;

    if (WMi_CheckStateEx(2, WM_STATE_PARENT, WM_STATE_CHILD) != 0) {
        return 0;
    }
    DC_InvalidateRange(&work->status->mpStarted, sizeof(work->status->mpStarted));
    if (work->status->mpStarted == 1) {
        return 0;
    }
    DC_InvalidateRange(&work->status->isChild, sizeof(work->status->isChild));
    isParent = (work->status->isChild == 0);
    DC_InvalidateRange(&work->status->mpReceiveSize, sizeof(work->status->mpReceiveSize));
    packetSize = work->status->mpReceiveSize;
    if (isParent != 1) {
        return ((packetSize + 0x51) & ~0x1f) << 1;
    }
    DC_InvalidateRange(&work->status->maxChildren, sizeof(work->status->maxChildren));
    return (((packetSize + 12) * work->status->maxChildren + 0x29) & ~0x1f) << 1;
}
