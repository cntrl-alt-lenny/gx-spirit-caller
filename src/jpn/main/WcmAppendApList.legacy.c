#include "../game/wireless_scan.h"
#include <nitro/wcm.h>
#include "../game/library_objects.h"

/* Puts an entry at the end of the access point list, first taking it out if it is in there. Only a
 * new entry gets a number and is counted. */
void WcmAppendApList(WcmApEntry *entry) {
    WcmWork *work = WCMi_GetSystemWork();
    WcmApList *list = work->apList;
    WcmApEntry *found;

    if (!entry || !list || work->apListSize <= sizeof(WcmApList)) {
        return;
    }
    for (found = list->head; found; found = found->next) {
        if (found == entry) {
            if (found->prev) {
                found->prev->next = found->next;
            } else {
                list->head = found->next;
            }
            if (found->next) {
                found->next->prev = found->prev;
            } else {
                list->tail = found->prev;
            }
            break;
        }
    }
    entry->next = 0;
    entry->prev = list->tail;
    list->tail = entry;
    if (entry->prev) {
        entry->prev->next = entry;
    } else {
        list->head = entry;
    }
    if (!found) {
        entry->index = list->count;
        list->count++;
    }
}
