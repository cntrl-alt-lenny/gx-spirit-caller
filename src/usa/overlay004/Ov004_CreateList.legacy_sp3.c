#include "ov004_wifi.h"

UiList *Ov004_CreateList(void) {
    UiList *list = Ov004_AllocMemory(sizeof(UiList), 4);

    list->first.prev = 0;
    list->first.next = &list->last;
    list->last.prev = &list->first;
    list->last.next = 0;
    return list;
}
