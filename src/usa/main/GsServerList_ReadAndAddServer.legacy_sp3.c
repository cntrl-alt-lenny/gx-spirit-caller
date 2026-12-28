#include <runtime/string.h>

#include "../game/server_browser.h"

extern unsigned char gGsServerListEndAddress[];   /* ff ff ff ff: the address that ends the list */

/* Reads one entry of the list and adds its server. Returns the bytes read; 0 if the entry is not
 * all there, -1 at the end of the list, -2 without memory. */
int GsServerList_ReadAndAddServer(GsServerList *list, unsigned char *data, int len) {
    int size;
    int flags;
    int address;
    unsigned short port;
    GsServer *server;
    int result;

    if (len < 1) {
        return 0;
    }
    flags = *data;
    size = GsServerList_GetEndpointSize(flags);
    if (len < size) {
        return 0;
    }
    if (flags & GS_ENTRY_KEYS) {
        if (GsServerList_CheckIndexedFields(list, data + size, len - size) == 0) {
            return 0;
        }
    }
    if (flags & GS_ENTRY_PAIRS) {
        if (GsServerList_CheckStringPairs((signed char *)(data + size), len - size) == 0) {
            return 0;
        }
    }
    if (memcmp(data + 1, gGsServerListEndAddress, 4) == 0) {
        return -1;
    }
    GsServerList_ReadAddress(list, data, len, &address, &port);
    server = GsServer_CreateRecord(list, address, port);
    if (GsServer_IsNull(server) != 0) {
        return -2;
    }
    result = GsServerList_DecodeServerFields(list, server, data, len, 1);
    GsServerList_AddServer(list, server);
    return result;
}
