#include "../game/server_browser.h"

/* Stops the queries, then takes all servers out of the list. */
void GsBrowser_ClearServers(GsBrowser *browser) {
    GsBrowser_StopQueries(browser);
    GsServerList_ClearServers(&browser->list);
}
