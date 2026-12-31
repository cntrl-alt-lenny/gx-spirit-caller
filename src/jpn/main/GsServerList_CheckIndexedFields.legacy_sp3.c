#include "../game/gs_service_data.h"
#include "../game/server_browser.h"

/* 1: the values of the list's keys are all there. */
int GsServerList_CheckIndexedFields(GsServerList *list, unsigned char *data, int len) {
    int count = DArray_GetCount(list->keys);
    int i;
    for (i = 0; i < count; i++) {
        GsListKey *key = DArray_GetItem(list->keys, i);
        switch (key->type) {
        case GS_KEY_BYTE:
            data += 1;
            len -= 1;
            break;
        case GS_KEY_SHORT:
            data += 2;
            len -= 2;
            break;
        case GS_KEY_STRING: {
            int c;
            if (len < 1) {
                return 0;
            }
            c = *data++;
            len--;
            if (c == 0xff) {
                int length = GsServerList_CStringSize((signed char *)data, len);
                if (length == -1) {
                    return 0;
                }
                data += length;
                len -= length;
            }
            break;
        }
        default:
            Assert_Fail(gGsServerListZeroAssertText, gGsServerListFileName, 0, 0x317);
            return 0;
        }
        if (len < 0) {
            return 0;
        }
    }
    return 1;
}
