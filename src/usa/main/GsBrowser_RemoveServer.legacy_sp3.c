/* GsBrowser_RemoveServer: take a server out of the browser's list, if it is in it. */
#include "../game/server_browser.h"

extern int GsServerList_FindServerIndex(GsServerList *list, GsServer *server);

void GsBrowser_RemoveServer(GsBrowser *browser, GsServer *server) {
    int index = GsServerList_FindServerIndex(&browser->list, server);

    if (index == -1) return;
    GsServerList_RemoveServerAt(&browser->list, index);
}
