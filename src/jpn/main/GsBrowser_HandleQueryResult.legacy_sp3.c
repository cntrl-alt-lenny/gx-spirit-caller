#include "../game/server_list.h"
#include "../game/server_browser.h"

/* The browser's callback of its query engine: tells the game. */
void GsBrowser_HandleQueryResult(GsQueryEngine *engine, int event, GsServer *server, void *arg) {
    GsBrowser *browser = arg;

    switch (event) {
    case GS_QUERY_EVENT_FAILED:
        browser->callback(browser, GS_BROWSER_UPDATE_FAILED, server, browser->arg);
        break;
    case GS_QUERY_EVENT_REPLY:
        browser->callback(browser, GS_BROWSER_SERVER_UPDATED, server, browser->arg);
        break;
    case GS_QUERY_EVENT_IDLE:
        browser->callback(browser, GS_BROWSER_COMPLETE, server, browser->arg);
        break;
    }
    if (server == 0) {
        return;
    }
    if (server->address != browser->awaitedAddress) {
        return;
    }
    if (server->port == browser->awaitedPort) {
        browser->awaitedAddress = 0;
    }
}
