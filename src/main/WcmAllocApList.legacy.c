/* A free place in the list of access points, joined to its end. NULL if there is no list or as many
 * points are counted as fit; the last place, not joined, if none is marked as free. */
#include "game/wireless_scan.h"
#include <nitro/wcm.h>

#include "game/library_objects.h"

WcmApEntry *WcmAllocApList(void) {
    WcmWork *work = WCMi_GetSystemWork();
    WcmApList *list = work->apList;
    unsigned int capacity;
    int i;
    WcmApEntry *entry;

    entry = 0;
    if (list == 0) {
        return 0;
    }
    if (work->apListSize <= sizeof(WcmApList)) {
        return 0;
    }
    capacity = (work->apListSize - sizeof(WcmApList)) / sizeof(WcmApEntry);
    if (capacity == 0) {
        return 0;
    }
    if (capacity <= list->count) {
        return 0;
    }
    for (i = 0; i < capacity; i++) {
        entry = (WcmApEntry *)((char *)list + sizeof(WcmApList) + i * sizeof(WcmApEntry));
        if (entry->used == 0) {
            break;
        }
    }
    if (i >= capacity) {
        return entry;
    }
    entry->used = 1;
    entry->index = list->count;
    entry->next = 0;
    entry->prev = list->tail;
    list->tail = entry;
    if (entry->prev != 0) {
        entry->prev->next = entry;
    } else {
        list->head = entry;
    }
    list->count++;
    return entry;
}
