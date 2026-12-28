#include "../game/server_browser.h"

typedef int (*Compare)(const void *, const void *);

extern void DArray_SortItems(DArray *self, Compare compare);

/* Sorts the servers by the values of `sortKey`; `mode` is GS_SORT_... */
void GsServerList_SortServers(GsServerList *list, int ascending, char *sortKey, int mode) {
    Compare compare;

    switch (mode) {
    case GS_SORT_INT:
        compare = (Compare)GsServerList_CompareIntFields;
        break;
    case GS_SORT_NUMBER:
        compare = (Compare)GsServerList_CompareNumericFields;
        break;
    case GS_SORT_TEXT:
        compare = (Compare)GsServerList_CompareTextFields;
        break;
    case GS_SORT_TEXT_IGNORE_CASE:
        compare = (Compare)GsServerList_CompareTextKeys;
        break;
    default:
        compare = (Compare)GsServerList_CompareTextKeys;
        break;
    }
    list->sortKey = sortKey;
    list->ascending = ascending;
    gGsServerListBeingSorted = list;
    DArray_SortItems(list->servers, compare);
}
