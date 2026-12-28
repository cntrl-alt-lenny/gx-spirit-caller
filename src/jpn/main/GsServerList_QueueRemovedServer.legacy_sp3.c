#include "../game/server_browser.h"

/* Puts the server first in the list of those that GsServerList_FreeRemovedServers frees. */
void GsServerList_QueueRemovedServer(GsServerList *list, GsServer *server) {
    GsServer *first = list->removedServers;

    if (first == 0) {
        GsServer_SetNext(server, 0);
    } else {
        GsServer_SetNext(server, first);
    }
    list->removedServers = server;
}
