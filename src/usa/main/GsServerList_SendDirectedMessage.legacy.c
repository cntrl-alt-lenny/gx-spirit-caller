#include "runtime/intrinsics.h"

#include "../game/server_browser.h"

/* Has the list server pass `data` on to the server at this address and port. */
int GsServerList_SendDirectedMessage(GsServerList *list, unsigned int address,
                                     unsigned short port, void *data, int len) {
    unsigned short size;
    unsigned char header[16];
    int result;

    if (list->state == GS_LIST_DISCONNECTED) {
        GsServerList_SendListRequest(list, 0, 0, GS_OPTION_NO_SERVERS, 0);
    }
    if (list->state == GS_LIST_DISCONNECTED) {
        return GS_LIST_CONNECTION_ERROR;
    }
    /* 9 bytes of header: the size of header and data, type 2, address, port */
    size = (((unsigned short)(len + 9) >> 8) & 0xff)
           | (((unsigned short)(len + 9) << 8) & 0xff00);
    __memcpy(header, &size, 2);
    header[2] = 2;
    __memcpy(header + 3, &address, 4);
    __memcpy(header + 7, &port, 2);
    result = GsServerList_SendWithReconnect(list, header, 9);
    if (result != 0) {
        return result;
    }
    if (Gs_SendBuffer(list->socket, data, len, 0) < 0) {
        return GS_LIST_CONNECTION_ERROR;
    }
    return GS_LIST_OK;
}
