#include "../game/server_browser.h"

/* The index of the server with this address and port, or -1. */
int GsServerList_FindEndpoint(GsServerList *list, int address, int port) {
    int count = DArray_GetCount(list->servers);
    GsServer *server;
    int i;

    for (i = 0; i < count; i++) {
        GsServer **item = DArray_GetItem(list->servers, i);

        server = *item;
        if (GsServer_GetAddress(server) == address) {
            if (GsServer_GetNetworkPort(server) == port) {
                return i;
            }
        }
    }
    return -1;
}
