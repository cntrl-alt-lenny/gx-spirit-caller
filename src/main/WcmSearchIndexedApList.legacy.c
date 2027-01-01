/* The access point with this index, or NULL. */
#include "game/wireless_scan.h"
#include <nitro/wcm.h>

#include "game/library_objects.h"

WcmApEntry *WcmSearchIndexedApList(int key) {
    WcmWork *work = WCMi_GetSystemWork();
    WcmApEntry *entry = 0;

    if (work->apList != 0 && work->apListSize > sizeof(WcmApList)) {
        for (entry = work->apList->head; entry != 0; entry = entry->next) {
            if (entry->index == key) {
                break;
            }
        }
    }
    return entry;
}
