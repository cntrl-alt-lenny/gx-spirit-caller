#include "../game/server_browser.h"

/* Frees the list's keys and gives their names back. */
void GsServerList_FreeKeyTable(GsServerList *list) {
    int i;

    if (list->keys == 0) {
        return;
    }
    for (i = 0; i < DArray_GetCount(list->keys); i++) {
        GsListKey *key = DArray_GetItem(list->keys, i);

        GsServerList_ReleaseString(list, key->name);
    }
    DArray_FreeArray(list->keys);
    list->keys = 0;
}
