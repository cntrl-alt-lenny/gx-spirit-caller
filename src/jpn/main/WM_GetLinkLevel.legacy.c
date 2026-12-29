/* WM_GetLinkLevel: how good the connection is; 0 without one. */
#include "../game/wm_operations.h"
#include "../game/wireless_library.h"
#include <nitro/os_cache.h>
#include <nitro/wm.h>

int WM_GetLinkLevel(void) {
    WmWork *work = WMi_GetSystemWork();

    if (WMi_CheckInitialized() != 0) {
        return 0;
    }
    DC_InvalidateRange(&work->status->state, sizeof(work->status->state));
    switch (work->status->state) {
    case WM_STATE_PARENT_MP:
        DC_InvalidateRange(&work->status->childAids, sizeof(work->status->childAids));
        if (work->status->childAids == 0) {
            return 0;
        }
        /* fall through */
    case WM_STATE_CHILD_MP:
    case WM_STATE_CHILD_DCF:
        DC_InvalidateRange(&work->status->linkLevel, sizeof(work->status->linkLevel));
        return work->status->linkLevel;
    default:
        return 0;
    }
}
