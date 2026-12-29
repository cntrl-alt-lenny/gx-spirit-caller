#include "../game/server_list.h"
#include "../game/server_browser.h"

/* The index of the server in the list, or -1. */
int GsServerList_FindServerIndex(GsServerList *list, GsServer *server) {
    int n = DArray_GetCount(list->servers);
    int i;

    for (i = 0; i < n; i++) {
        if (server == *(GsServer **)DArray_GetItem(list->servers, i)) {
            return i;
        }
    }
    return -1;
}
