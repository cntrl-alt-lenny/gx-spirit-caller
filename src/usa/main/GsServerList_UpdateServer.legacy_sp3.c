#include "../game/server_browser.h"

/* Reads one server's entry that came after the list: a server not yet known is added. */
int GsServerList_UpdateServer(GsServerList *list, unsigned char *data, int len) {
    unsigned short port;
    unsigned int address;
    GsServer *server;
    int index;

    if (len < 5) {
        return GS_LIST_DATA_ERROR;
    }
    GsServerList_ReadAddress(list, data, len, &address, &port);
    index = GsServerList_FindEndpoint(list, address, port);
    if (index == -1) {
        server = GsServer_CreateRecord(list, address, port);
        if (GsServer_IsNull(server) != 0) {
            return GS_LIST_MEMORY_ERROR;
        }
    } else {
        server = GsServerList_GetServer(list, index);
    }
    if (GsServerList_DecodeServerFields(list, server, data, len, 0) < 0) {
        return GS_LIST_DATA_ERROR;
    }
    if (index == -1) {
        GsServerList_AddServer(list, server);
    }
    list->callback(list, GS_LIST_EVENT_UPDATED, server, list->arg);
    return GS_LIST_OK;
}
