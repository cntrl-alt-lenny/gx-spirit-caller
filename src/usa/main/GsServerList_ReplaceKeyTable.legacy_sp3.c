#include "../game/server_browser.h"

/* A message of the list server with a new table of keys: a count, then a type and a name each. */
int GsServerList_ReplaceKeyTable(GsServerList *list, unsigned char *data, int len) {
    GsListKey key;
    int i;
    int count;
    int size;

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
        size = GsServerList_CStringSize((signed char *)(data + 1), len - 1);
        if (size == -1) {
            return GS_LIST_DATA_ERROR;
        }
        key.type = *data;
        key.name = GsServerList_InternString(list, (char *)(data + 1));
        DArray_AppendItem(list->keys, &key);
        data += size + 1;
        len -= size + 1;
    }
    return GS_LIST_OK;
}
