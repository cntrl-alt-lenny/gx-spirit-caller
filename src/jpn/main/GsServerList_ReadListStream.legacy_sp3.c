#include "../game/server_browser.h"

/* Reads what has arrived from the list server and handles it. */
int GsServerList_ReadListStream(GsServerList *list) {
    int result;
    int size;
    int oldLength;

    if (Gs_IsSocketReadable(list->socket) == 0) {
        return GS_LIST_OK;
    }
    oldLength = list->inBufferLength;
    size = Gs_ReceiveBuffer(list->socket, list->inBuffer + oldLength,
                            GS_IN_BUFFER_SIZE - oldLength, 0);
    if ((unsigned int)(size + 1) <= 1) {        /* -1 or 0 */
        GsServerList_NotifyAndDisconnect(list);
        return GS_LIST_CONNECTION_ERROR;
    }
    result = GS_LIST_OK;
    list->inBufferLength += size;
    if (list->state == GS_LIST_CONNECTED || list->listStep > GS_STEP_CRYPT_HEADER) {
        GsServerList_DecryptBuffer(&list->cipher, list->inBuffer + oldLength,
                                   list->inBufferLength - oldLength);
    }
    if (list->state == GS_LIST_RECEIVING) {
        result = GsServerList_ParseInitialList(list);
    }
    if (result != GS_LIST_OK) {
        return result;
    }
    if (list->state == GS_LIST_CONNECTED && list->inBufferLength > 0) {
        return GsServerList_ProcessListUpdates(list);
    }
    return GS_LIST_OK;
}
