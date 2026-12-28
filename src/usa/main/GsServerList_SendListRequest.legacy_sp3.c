#include "runtime/intrinsics.h"

#include "../game/server_browser.h"

#define MAX_TEXT_LENGTH 256

extern char gGsServerListStateAssertText[];    /* "slist->state == sl_disconnected" */

/* Connects to the list server and asks for the servers that pass `filter`, with the values of the
 * keys in `keys`. With GS_OPTION_NO_SERVERS it is for the connection only. */
int GsServerList_SendListRequest(GsServerList *list, char *keys, char *filter,
                                 unsigned int options, int maxServers) {
    unsigned char packet[0x300];
    int size;
    unsigned char *cursor;
    unsigned short sizeField;
    int result;

    if (list->state != GS_LIST_DISCONNECTED) {
        Assert_Fail(gGsServerListStateAssertText, gGsServerListFileName, 0, 0x20a);
    }
    if (keys == 0) {
        keys = gGsServerEmptyString;
    }
    if (filter == 0) {
        filter = gGsServerEmptyString;
    }
    if ((unsigned int)Runtime_GetStringLength(keys) > MAX_TEXT_LENGTH) {
        return GS_LIST_TOO_LONG;
    }
    if ((unsigned int)Runtime_GetStringLength(filter) > MAX_TEXT_LENGTH) {
        return GS_LIST_TOO_LONG;
    }
    result = GsServerList_ConnectToListServer(list);
    if (result != GS_LIST_OK) {
        return result;
    }
    list->options = options;
    GsServerList_GenerateRequestKey(list);
    size = 2; /* the first two bytes get the size */
    cursor = packet + 2;
    GsServerList_AppendByte(&cursor, 0, &size);
    GsServerList_AppendByte(&cursor, 1, &size);
    GsServerList_AppendByte(&cursor, 3, &size);
    GsServerList_AppendWord(&cursor, list->version, &size);
    GsServerList_AppendString((char **)&cursor, list->gameName, &size);
    GsServerList_AppendString((char **)&cursor, list->fromName, &size);
    GsServerList_AppendBytes(&cursor, list->challenge, sizeof(list->challenge), &size);
    GsServerList_AppendString((char **)&cursor, filter, &size);
    GsServerList_AppendString((char **)&cursor, keys, &size);
    GsServerList_AppendWord(&cursor,
                            ((options >> 24) & 0xff) | ((options >> 8) & 0xff00)
                                | ((options << 8) & 0xff0000) | ((options << 24) & 0xff000000),
                            &size);
    if (list->options & GS_OPTION_UNK8) {
        GsServerList_AppendWord(&cursor, list->unk4a4, &size);
    }
    if (list->options & GS_OPTION_LIMIT) {
        GsServerList_AppendWord(&cursor, maxServers, &size);
    }
    sizeField = (((unsigned short)size >> 8) & 0xff) | (((unsigned short)size << 8) & 0xff00);
    __memcpy(packet, &sizeField, 2);
    if (Gs_SendBuffer(list->socket, packet, size, 0) <= 0) {
        GsServerList_Disconnect(list);
        return GS_LIST_CONNECTION_ERROR;
    }
    list->state = GS_LIST_RECEIVING;
    list->listStep = GS_STEP_CRYPT_HEADER;
    if (list->inBuffer == 0) {
        list->inBuffer = GsMem_Alloc(GS_IN_BUFFER_SIZE);
        if (list->inBuffer == 0) {
            return GS_LIST_MEMORY_ERROR;
        }
        list->inBufferLength = 0;
    }
    return GS_LIST_OK;
}
