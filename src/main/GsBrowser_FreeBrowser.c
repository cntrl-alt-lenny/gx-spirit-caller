/* Ends the queries and frees the browser with its list of servers. */
#include "game/server_list.h"
#include "game/server_browser.h"

void GsBrowser_FreeBrowser(GsBrowser *browser) {
    GsServerList_FreeList(&browser->list);
    GsQuery_CloseQueries(&browser->engine);
    GsMem_Free(browser);
}
