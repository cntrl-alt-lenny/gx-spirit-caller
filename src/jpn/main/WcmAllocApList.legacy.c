/* WcmAllocApList: allocate the first free 0xd0-byte slot of the table at
 * gWcmWork + 0x2270 and append it to the list; NULL when the table is
 * missing or too small, the last slot when none is free. */
#include "../game/wireless_scan.h"
#include <nitro/wcm.h>

#include "../game/library_objects.h"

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
