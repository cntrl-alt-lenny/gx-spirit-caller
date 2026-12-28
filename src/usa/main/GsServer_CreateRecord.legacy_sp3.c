#include "../game/server_browser.h"

/* A new server without keys, or null when there is no memory. The list is not used. */
GsServer *GsServer_CreateRecord(GsServerList *list, int address, unsigned short port) {
    GsServer *server = GsMem_Alloc(sizeof(GsServer));

    if (server == 0) {
        return 0;
    }
    server->keys = GsHash_CreateTable(sizeof(GsServerKey), 8, 4, GsServer_HashKey,
                                      GsServer_CompareKeys, GsServer_ReleaseStringPair);
    if (server->keys == 0) {
        GsMem_Free(server);
        return 0;
    }
    server->state = 0;
    server->listFlags = 0;
    server->next = 0;
    server->ping = 0;
    server->unk10 = 0;
    server->address = address;
    server->port = port;
    server->privateAddress = 0;
    server->privatePort = 0;
    return server;
}
