#include "../game/server_browser.h"

/* A count byte precedes the pairs of key type and zero-terminated name. */
int GsServerList_ReplaceKeyTable(GsServerList *list, unsigned char *data, int len) {
    GsListKey key;
    int i;
    int count;
    int nameSize;

    len--;
    count = *data++;
    if (list->keys != 0) {
        GsServerList_FreeKeyTable(list);
    }
    list->keys = DArray_CreateArray(sizeof(GsListKey), count, 0);
    if (list->keys == 0) {
        return GS_LIST_MEMORY_ERROR;
    }
    for (i = 0; i < count; i++) {
        if (len < 2) {
            return GS_LIST_DATA_ERROR;
        }
        nameSize = GsServerList_CStringSize((signed char *)(data + 1), len - 1);
        if (nameSize == -1) {
            return GS_LIST_DATA_ERROR;
        }
        key.type = *data;
        key.name = GsServerList_InternString(list, (char *)(data + 1));
        DArray_AppendItem(list->keys, &key);
        data += nameSize + 1;
        len -= nameSize + 1;
    }
    return GS_LIST_OK;
}
