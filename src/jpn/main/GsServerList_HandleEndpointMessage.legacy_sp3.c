#include "runtime/intrinsics.h"
#include "../game/server_browser.h"

/* A message about a server of the list: its address and port, a value and up to 16 texts. */
int GsServerList_HandleEndpointMessage(GsServerList *list, unsigned char *data, int len) {
    unsigned char *texts[16];
    unsigned int value;
    unsigned int address;
    unsigned short port;
    GsServer *server;
    int index, count, i, size;

    if (len < 11) {
        return GS_LIST_DATA_ERROR;
    }
    __memcpy(&address, data, 4);
    __memcpy(&port, data + 4, 2);
    index = GsServerList_FindEndpoint(list, address, port);
    if (index == -1) {
        return GS_LIST_OK;
    }
    server = GsServerList_GetServer(list, index);
    __memcpy(&value, data + 6, 4);
    value = ((value >> 24) & 0xff) | ((value >> 8) & 0xff00) | ((value << 8) & 0xff0000) |
            ((value << 24) & 0xff000000);
    count = data[10];
    data += 11;
    len -= 11;
    for (i = 0; i < count && i < 16; i++) {
        if (len < 1) {
            break;
        }
        size = GsServerList_CStringSize((signed char *)data, len);
        if (size == -1) {
            return GS_LIST_DATA_ERROR;
        }
        texts[i] = data;
        data += size;
        len -= size;
    }
    if (list->message5Callback == 0) {
        return GS_LIST_OK;
    }
    list->message5Callback(list, server, value, i, texts, list->arg);
    return GS_LIST_OK;
}
