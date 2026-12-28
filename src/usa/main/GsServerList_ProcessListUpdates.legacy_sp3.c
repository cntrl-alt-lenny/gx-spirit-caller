#include "runtime/intrinsics.h"
#include <runtime/string.h>
#include "../game/server_browser.h"

extern char gGsServerListBufferLengthAssert[];

/* Handles the messages that have arrived completely: each starts with its size, high byte first, and
 * its type. After a data error the list is disconnected; if an answer cannot be sent back, the
 * function returns at once without that. */
int GsServerList_ProcessListUpdates(GsServerList *list) {
    int result = GS_LIST_OK;
    unsigned short size;
    unsigned char *message;

    while (list->inBufferLength >= 3) {
        __memcpy(&size, list->inBuffer, 2);
        size = ((size >> 8) & 0xff) | ((size << 8) & 0xff00);
        if (size > GS_IN_BUFFER_SIZE) {
            result = GS_LIST_DATA_ERROR;
            break;
        }
        if (list->inBufferLength < size) {
            return GS_LIST_OK;
        }
        message = list->inBuffer;
        switch ((signed char)message[2]) {
        case 1:
            result = GsServerList_ReplaceKeyTable(list, message + 3, size - 3);
            break;
        case 2:
            result = GsServerList_UpdateServer(list, message + 3, size - 3);
            break;
        case 3:
            /* Sent back as it is. */
            if (Gs_SendBuffer(list->socket, message, size, 0) <= 0) {
                return GS_LIST_CONNECTION_ERROR;
            }
            break;
        case 4:
            result = GsServerList_RemoveEndpoint(list, message + 3, size - 3);
            break;
        case 5:
            result = GsServerList_HandleEndpointMessage(list, message + 3, size - 3);
            break;
        case 6:
            result = GsServerList_ReadNamedEndpoints(list, message + 3, size - 3);
            break;
        }
        list->inBufferLength -= size;
        if (list->inBufferLength < 0) {
            Assert_Fail(gGsServerListBufferLengthAssert, gGsServerListFileName, 0, 0x5b4);
        }
        if (list->inBufferLength != 0 && list->inBuffer != 0) {
            memmove((signed char *)list->inBuffer, (signed char *)list->inBuffer + size,
                    list->inBufferLength);
        }
        if (result != GS_LIST_OK) {
            break;
        }
    }
    if (result != GS_LIST_OK) {
        GsServerList_NotifyAndDisconnect(list);
    }
    return result;
}
