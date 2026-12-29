/* WM_ReadMPData: the WmReceivedEntry of one child in this exchange, or 0. The entry's length can
 * still say that there is nothing to read. */
#include "../game/wm_operations.h"
#include "../game/wireless_library.h"
#include <nitro/os_cache.h>
#include <nitro/wm.h>

void *WM_ReadMPData(volatile WmReceivedData *received, int aid) {
    WmWork *work = WMi_GetSystemWork();
    WmReceivedEntry *entries[WM_AID_COUNT];
    int i;

    if (WMi_CheckInitialized() != 0) {
        return 0;
    }
    if ((unsigned int)aid < 1 || (unsigned int)aid > WM_AID_COUNT - 1) {
        return 0;
    }
    DC_InvalidateRange(&work->status->childAids, sizeof(work->status->childAids));
    if ((work->status->childAids & (1 << aid)) == 0) {
        return 0;
    }
    if (received->count == 0) {
        return 0;
    }
    entries[0] = (WmReceivedEntry *)received->entries;
    i = 0;
    do {
        if (aid == entries[i]->aid) {
            return entries[i];
        }
        i++;
        entries[i] = (WmReceivedEntry *)((unsigned int)entries[i - 1] + received->entrySize);
    } while (i < received->count);
    return 0;
}
