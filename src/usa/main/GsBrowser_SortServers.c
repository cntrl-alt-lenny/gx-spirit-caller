#include "../game/server_browser.h"

void GsBrowser_SortServers(GsBrowser *browser, int ascending, char *sortKey, int mode) {
    GsServerList_SortServers(&browser->list, ascending, sortKey, mode);
}
