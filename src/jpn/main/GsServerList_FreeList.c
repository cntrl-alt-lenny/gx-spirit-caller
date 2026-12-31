#include "../game/server_list.h"
#include "../game/server_browser.h"

void GsServerList_FreeList(GsServerList *list) {
    GsServerList_Disconnect(list);
    GsServerList_ClearServers(list);
    GsServer_FreeUnusedStringTable((int)list);
    if (list->servers != 0) {
        DArray_FreeArray(list->servers);
    }
    list->servers = 0;
}
