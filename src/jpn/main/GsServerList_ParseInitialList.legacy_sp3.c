#include <runtime/string.h>

#include "runtime/intrinsics.h"

#include "../game/server_browser.h"

extern char gGsServerListInputLengthAssertText[];    /* "inlen >= 0" */

/* Reads as much as there is of the reply to a list request, step by step, and drops from the
 * buffer what was read. A callback may disconnect, which frees the buffer. */
int GsServerList_ParseInitialList(GsServerList *list) {
    unsigned char *data = list->inBuffer;
    int len = list->inBufferLength;
    int n;
    int total;
    int keyLength;
    GsListKey key;

    switch (list->listStep) {
    case GS_STEP_CRYPT_HEADER:
        if (len < 1) {
            break;
        }
        n = (data[0] ^ 0xec) + 2;
        if (len < n) {
            break;
        }
        keyLength = data[n - 1] ^ 0xea;
        total = n + keyLength;
        if (len < total) {
            break;
        }
        GsServerList_InitCipher(list, (signed char *)(data + n), keyLength);
        data += total;
        len -= total;
        list->listStep = GS_STEP_ADDRESS;
        GsServerList_DecryptBuffer(&list->cipher, data, len);
    case GS_STEP_ADDRESS:
        if (len < 6) {
            break;
        }
        __memcpy(&list->publicAddress, data, 4);
        list->callback(list, GS_LIST_EVENT_PUBLIC_ADDRESS, gGsNoServer, list->arg);
        __memcpy(&list->defaultPort, data + 4, 2);
        if (list->defaultPort == 0xffff) {
            if (GsServerList_CStringSize((signed char *)(data + 6), len - 6) == -1) {
                break;
            }
            GsServerList_SetLastError(list, (char *)(data + 6));
            list->callback(list, GS_LIST_EVENT_ERROR, gGsNoServer, list->arg);
            if (list->inBuffer == 0) {
                break;
            }
        }
        data += 6;
        len -= 6;
        if ((list->options & GS_OPTION_NO_SERVERS) || list->defaultPort == 0xffff) {
            list->listStep = GS_STEP_DONE;
            list->state = GS_LIST_CONNECTED;
            break;
        }
        list->listStep = GS_STEP_KEYS;
        list->expectedCount = -1;
    case GS_STEP_KEYS:
        if (list->expectedCount == -1) {
            if (len < 1) {
                break;
            }
            list->expectedCount = *data;
            list->keys = DArray_CreateArray(sizeof(GsListKey), list->expectedCount, 0);
            if (list->keys == 0) {
                return GS_LIST_MEMORY_ERROR;
            }
            data++;
            len--;
        }
        while (list->expectedCount > DArray_GetCount(list->keys)) {
            if (len < 2) {
                break;
            }
            n = GsServerList_CStringSize((signed char *)(data + 1), len - 1);
            if (n == -1) {
                break;
            }
            key.type = *data;
            key.name = GsServerList_InternString(list, (char *)(data + 1));
            DArray_AppendItem(list->keys, &key);
            data += n + 1;
            len -= n + 1;
        }
        if (list->expectedCount > DArray_GetCount(list->keys)) {
            break;
        }
        list->listStep = GS_STEP_POPULAR_VALUES;
        list->expectedCount = -1;
    case GS_STEP_POPULAR_VALUES:
        if (list->expectedCount == -1) {
            if (len < 1) {
                break;
            }
            list->expectedCount = *data;
            data++;
            list->numPopularValues = 0;
            len--;
        }
        while (list->expectedCount > list->numPopularValues) {
            n = GsServerList_CStringSize((signed char *)data, len);
            if (n == -1) {
                break;
            }
            list->popularValues[list->numPopularValues++] =
                GsServerList_InternString(list, (char *)data);
            data += n;
            len -= n;
        }
        if (list->expectedCount > list->numPopularValues) {
            break;
        }
        list->listStep = GS_STEP_SERVERS;
    case GS_STEP_SERVERS:
        if (len < 5) {
            break;
        }
        do {
            n = GsServerList_ReadAndAddServer(list, data, len);
            if (n == -2) {
                return GS_LIST_MEMORY_ERROR;
            }
            if (n == -1) {
                /* the end of the list: 5 bytes */
                list->listStep = GS_STEP_DONE;
                list->state = GS_LIST_CONNECTED;
                len -= 5;
                data += 5;
                list->callback(list, GS_LIST_EVENT_COMPLETE, gGsNoServer, list->arg);
                break;
            }
            data += n;
            len -= n;
            if (list->inBuffer == 0) {
                n = 0;
            }
        } while (n != 0);
    }
    if (len < 0) {
        Assert_Fail(gGsServerListInputLengthAssertText, gGsServerListFileName, 0, 0x4af);
    }
    if (list->inBuffer == 0) {
        return GS_LIST_OK;
    }
    if (len != 0) {
        memmove(list->inBuffer, data, len);
    }
    list->inBufferLength = len;
    return GS_LIST_OK;
}
