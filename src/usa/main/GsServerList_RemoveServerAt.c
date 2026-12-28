#include "../game/server_browser.h"

/* Tells the callback, then takes the server out and queues it to be freed. */
void GsServerList_RemoveServerAt(GsServerList *list, int index) {
    GsServer *server = *(GsServer **)DArray_GetItem(list->servers, index);

    list->callback(list, GS_LIST_EVENT_REMOVED, server, list->arg);
    DArray_DeleteItem(list->servers, index);
    GsServerList_QueueRemovedServer(list, server);
}
