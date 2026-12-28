/* GsBrowser_UpdateBrowser: one step of the queries, then one of the server list.
 *
 *     stmdb sp!, {r4, lr}
 *     mov   r4, r0
 *     bl    GsQuery_UpdateQueries
 *     add   r0, r4, #0x4c
 *     bl    GsServerList_UpdateList
 *     ldmia sp!, {r4, pc}
 */
#include "../game/server_browser.h"

extern void GsQuery_UpdateQueries(void *engine);

int GsBrowser_UpdateBrowser(GsBrowser *browser) {
    GsQuery_UpdateQueries(&browser->engine);
    return GsServerList_UpdateList(&browser->list);
}
