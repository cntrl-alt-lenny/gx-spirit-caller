/* Advance both operations and return the server list result. */
#include "../game/server_browser.h"

int GsBrowser_UpdateBrowser(GsBrowser *browser) {
    GsQuery_UpdateQueries(&browser->engine);
    return GsServerList_UpdateList(&browser->list);
}
