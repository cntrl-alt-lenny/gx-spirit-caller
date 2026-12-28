#include "../game/server_browser.h"

extern void DArray_ClearItems(DArray *array);

/* Removes all servers, without telling the callback, and frees them. */
void GsServerList_ClearServers(GsServerList *list) {
    int count;
    int i;
    GsServer **item;

    count = DArray_GetCount(list->servers);
    for (i = 0; i < count; i++) {
        item = DArray_GetItem(list->servers, i);
        GsServerList_QueueRemovedServer(list, *item);
    }
    DArray_ClearItems(list->servers);
    GsServerList_FreeRemovedServers(list);
}
