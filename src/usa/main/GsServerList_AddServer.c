#include "../game/server_browser.h"

/* Puts the server into the list and tells the callback. */
void GsServerList_AddServer(GsServerList *list, GsServer *server) {
    DArray_AppendItem(list->servers, &server);
    list->callback(list, GS_LIST_EVENT_ADDED, server, list->arg);
}
