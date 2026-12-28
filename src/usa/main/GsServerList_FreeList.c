/* GsServerList_FreeList (default mwcc 2.0/sp1p5).
 * Teardown: run three sub-teardowns over the list, then guarded-free its array of servers and
 * clear it. VERIFIED byte-exact vs target (push {r4,lr}; pop {r4,pc}). */
#include "../game/server_browser.h"

extern void GsServer_FreeUnusedStringTable(int unused0);

void GsServerList_FreeList(GsServerList *list) {
    GsServerList_Disconnect(list);
    GsServerList_ClearServers(list);
    GsServer_FreeUnusedStringTable((int)list);
    if (list->servers != 0) DArray_FreeArray(list->servers);
    list->servers = 0;
}
