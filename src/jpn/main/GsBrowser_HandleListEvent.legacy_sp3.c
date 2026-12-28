#include "../game/server_browser.h"

/* The browser's callback of its server list: queries new servers and tells the game. */
void GsBrowser_HandleListEvent(GsServerList *list, int event, GsServer *server, void *arg) {
    GsBrowser *browser = arg;
    int mode;

    switch (event) {
    case GS_LIST_EVENT_ADDED:
        browser->callback(browser, GS_BROWSER_SERVER_ADDED, server, browser->arg);
        if ((server->state & (GS_SERVER_HAS_BASIC | GS_SERVER_HAS_FULL))
            && (server->state & GS_SERVER_REPLIED)) {
            break;
        }
        if (server->state
            & (GS_SERVER_BASIC_PENDING | GS_SERVER_FULL_PENDING | GS_SERVER_UNK20)) {
            break;
        }
        if (browser->noQueries) {
            break;
        }
        if (server->listFlags & GS_ENTRY_QUERYABLE) {
            if (!browser->list.state || !browser->engine.numRequestedKeys) {
                mode = GS_QUERY_FULL;
            } else {
                mode = GS_QUERY_BASIC;
            }
        } else {
            mode = GS_QUERY_NONE;
        }
        GsQuery_ScheduleQuery(&browser->engine, server, 0, mode);
        break;
    case GS_LIST_EVENT_UPDATED:
        if (!(server->state
              & (GS_SERVER_HAS_BASIC | GS_SERVER_HAS_FULL | GS_SERVER_REPLIED))) {
            browser->callback(browser, GS_BROWSER_UPDATE_FAILED, server, browser->arg);
        } else {
            browser->callback(browser, GS_BROWSER_SERVER_UPDATED, server, browser->arg);
        }
        break;
    case GS_LIST_EVENT_REMOVED:
        if (server->state
            & (GS_SERVER_BASIC_PENDING | GS_SERVER_FULL_PENDING | GS_SERVER_UNK20)) {
            GsQuery_CancelServerQuery(&browser->engine, server);
        }
        browser->callback(browser, GS_BROWSER_SERVER_REMOVED, server, browser->arg);
        break;
    case GS_LIST_EVENT_COMPLETE:
        if (browser->disconnectOnComplete) {
            GsServerList_Disconnect(list);
        }
        if (!DArray_GetCount(list->servers) || !browser->engine.active.count) {
            browser->callback(browser, GS_BROWSER_COMPLETE, 0, browser->arg);
        }
        break;
    case GS_LIST_EVENT_ERROR:
        browser->callback(browser, GS_BROWSER_ERROR, 0, browser->arg);
        break;
    case GS_LIST_EVENT_PUBLIC_ADDRESS:
        GsQuery_SetPublicAddress(&browser->engine, browser->list.publicAddress);
        break;
    }
    if (server && server->address == browser->awaitedAddress
        && server->port == browser->awaitedPort) {
        browser->awaitedAddress = 0;
    }
}
