#include "../game/server_browser.h"

/* Disconnects from the list server and forgets all queries. */
void GsBrowser_StopQueries(GsBrowser *browser) {
    GsServerList_Disconnect(&browser->list);
    GsQuery_ResetQueues(&browser->engine);
}
