#include "runtime/intrinsics.h"

#include "../game/server_browser.h"

/* Puts an entry of the list into its server and returns the size of the entry. With `indexed`, the
 * text value of a list key is a number into the popular values, or 0xff and then the text. The
 * pairs of GS_ENTRY_PAIRS are always plain texts.
 * GsServer_SetListFlags, GsServer_SetReplyAddress and GsServer_SetDataFlags set the server's listFlags, unk10 and state. */
int GsServerList_DecodeServerFields(GsServerList *list, GsServer *server, unsigned char *data, int len,
                  int indexed) {
    int originalLen = len;
    unsigned char flags = *data;
    int address;
    unsigned short number;
    unsigned short port;
    int count;
    int i;

    GsServer_SetListFlags(server, flags);
    data += 5;
    len -= 5;
    if (flags & GS_ENTRY_PORT) {
        data += 2;
        len -= 2;
    }
    if (flags & GS_ENTRY_PRIVATE_ADDRESS) {
        __memcpy(&address, data, 4);
        data += 4;
        len -= 4;
    } else {
        address = 0;
    }
    if (flags & GS_ENTRY_PRIVATE_PORT) {
        __memcpy(&port, data, 2);
        data += 2;
        len -= 2;
    } else {
        port = list->defaultPort;
    }
    GsServer_SetPrivateEndpoint(server, address, port);
    if (flags & GS_ENTRY_UNK10) {
        __memcpy(&address, data, 4);
        data += 4;
        len -= 4;
        GsServer_SetReplyAddress(server, address);
    }
    if (flags & GS_ENTRY_KEYS) {
        count = DArray_GetCount(list->keys);
        for (i = 0; i < count; i++) {
            GsListKey *key = DArray_GetItem(list->keys, i);

            switch (key->type) {
            case GS_KEY_BYTE:
                GsServer_SetIntField(server, key->name, *data);
                data++;
                len--;
                break;
            case GS_KEY_SHORT:
                __memcpy(&number, data, 2);
                GsServer_SetIntField(
                    server, key->name,
                    (unsigned short)(((number >> 8) & 0xff) | ((number << 8) & 0xff00)));
                data += 2;
                len -= 2;
                break;
            case GS_KEY_STRING: {
                int value;

                if (indexed) {
                    value = *data++;
                    len--;
                } else {
                    value = 0xff;
                }
                if (value == 0xff) {
                    int size;

                    GsServer_SetStringField(server, key->name, (char *)data);
                    size = Runtime_GetStringLength((char *)data) + 1;
                    data += size;
                    len -= size;
                } else {
                    GsServer_SetStringField(server, key->name, list->popularValues[value]);
                }
                break;
            }
            }
        }
        GsServer_SetDataFlags(server, GsServer_GetDataFlags(server) | GS_SERVER_HAS_BASIC);
    }
    if (flags & GS_ENTRY_PAIRS) {
        while (*(signed char *)data != 0 && len > 0) {
            unsigned char *name = data;
            int size = Runtime_GetStringLength((char *)data) + 1;

            data += size;
            len -= size;
            GsServer_SetStringField(server, (char *)name, (char *)data);
            size = Runtime_GetStringLength((char *)data) + 1;
            data += size;
            len -= size;
        }
        len--;
        GsServer_SetDataFlags(server, GsServer_GetDataFlags(server) | GS_SERVER_HAS_FULL);
    }
    return originalLen - len;
}
