#include "../game/server_browser.h"

/* Returns the table's copy of `text` and counts one more user of it. */
char *GsServerList_InternString(GsServerList *list, char *text) {
    GsSharedString key;

    key.text = text;
    HashTable *table = GsServer_GetStringTable(list);
    GsSharedString *found = GsHash_FindItem(table, &key);

    if (found != 0) {
        found->refCount = found->refCount + 1;
        return found->text;
    }
    key.text = Gs_DuplicateString(text);
    key.refCount = 1;
    HashTable *tableForAdd = GsServer_GetStringTable(list);

    GsHash_SetItem(tableForAdd, &key);
    return key.text;
}
