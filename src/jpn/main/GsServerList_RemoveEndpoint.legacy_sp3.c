#include "runtime/intrinsics.h"

#include "../game/server_browser.h"

/* A message of the list server: the server at this address and port is gone. */
int GsServerList_RemoveEndpoint(GsServerList *list, unsigned char *data, int len) {
    unsigned int address;
    unsigned short port;
    int index;

    if (len < 6) {
        return GS_LIST_DATA_ERROR;
    }
    __memcpy(&address, data, 4);
    __memcpy(&port, data + 4, 2);
    index = GsServerList_FindEndpoint(list, address, port);
    if (index == -1) {
        return GS_LIST_OK;
    }
    GsServerList_RemoveServerAt(list, index);
    return GS_LIST_OK;
}
