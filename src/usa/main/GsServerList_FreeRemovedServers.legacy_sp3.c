#include "../game/server_browser.h"

/* Frees every server that was removed from the list. */
void GsServerList_FreeRemovedServers(GsServerList *list) {
    GsServer *server;
    GsServer *next;

    if (list->removedServers == 0) {
        return;
    }
    server = list->removedServers;
    while (server != 0) {
        next = GsServer_GetNext(server);
        GsServer_FreeRecord(&server);
        server = next;
    }
    list->removedServers = 0;
}
