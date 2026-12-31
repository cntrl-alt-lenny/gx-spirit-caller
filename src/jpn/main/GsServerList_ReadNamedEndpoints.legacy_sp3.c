#include "runtime/intrinsics.h"
#include "../game/server_browser.h"

/* A message with items of a name, an address and port, a value and a text. */
int GsServerList_ReadNamedEndpoints(GsServerList *list, unsigned char *data, int len) {
    unsigned int address;
    unsigned int value;
    unsigned short port;
    int hasEndCall, count, i, size;
    unsigned char *name;

    if (len < 2) {
        return GS_LIST_DATA_ERROR;
    }
    hasEndCall = data[0];
    count = data[1];
    data += 2;
    len -= 2;
    for (i = 0; i < count; i++) {
        name = data;
        size = GsServerList_CStringSize((signed char *)data, len);
        if (size == -1) {
            return GS_LIST_DATA_ERROR;
        }
        data += size;
        len -= size;
        if (len < 11) {
            return GS_LIST_DATA_ERROR;
        }
        __memcpy(&address, data, 4);
        __memcpy(&port, data + 4, 2);
        __memcpy(&value, data + 6, 4);
        value = ((value >> 24) & 0xff) | ((value >> 8) & 0xff00) | ((value << 8) & 0xff0000) |
                ((value << 24) & 0xff000000);
        data += 10;
        len -= 10;
        size = GsServerList_CStringSize((signed char *)data, len);
        if (size == -1) {
            return GS_LIST_DATA_ERROR;
        }
        list->message6Callback(list, name, address, port, value, data, list->arg);
        data += size;
        len -= size;
    }
    if (hasEndCall) {
        list->message6Callback(list, 0, 0, 0, 0, 0, list->arg);
    }
    return GS_LIST_OK;
}
