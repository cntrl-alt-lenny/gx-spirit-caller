/* Returns the oldest entry of the access point list: WcmAppendApList adds at the
 * tail, and this reads the head. 0 if there is no list. */

#include "game/wireless_scan.h"
#include <nitro/wcm.h>

#include "game/library_objects.h"

void *Wcm_GetAccessPointListHead(void) {
    WcmWork *work = WCMi_GetSystemWork();
    WcmApList *list = work->apList;
    if (list != 0 && work->apListSize > sizeof(WcmApList)) {
        return list->head;
    }
    return 0;
}
