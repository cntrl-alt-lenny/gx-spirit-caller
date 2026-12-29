/* WcmSearchApList: find the list node whose 6-byte address equals addr, in the
 * list headed at gWcmWork + 0x2270 (only once the table is populated). */
#include "../game/wireless_scan.h"
#include <nitro/wcm.h>

#include "../game/library_objects.h"


WcmApEntry *WcmSearchApList(unsigned char *addr) {
    WcmWork *work = WCMi_GetSystemWork();
    WcmApEntry *entry = 0;
    WcmApList *list = work->apList;

    if (addr == 0) {
        return 0;
    }
    if (list != 0 && work->apListSize > sizeof(WcmApList)) {
        for (entry = list->head; entry != 0; entry = entry->next) {
            if (WCM_CompareBssID((unsigned char *)&entry->bssDesc + 4, addr) != 0) {
                break;
            }
        }
    }
    return entry;
}
