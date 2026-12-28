#include "../game/server_browser.h"

extern void GsBrowser_HandleQueryResult(GsQueryEngine *engine, int event, GsServer *server,
                                        void *arg);

/* A new browser for the servers of `gameName`, or null: the online services are not available or
 * there is no memory. `callback` is told what happens. */
GsBrowser *GsBrowser_CreateBrowser(const char *gameName, const char *fromName,
                                   const char *secretKey, int version, int maxQueries,
                                   int protocol, int ignoreAvailability,
                                   GsBrowserCallback callback, void *arg) {
    GsBrowser *browser;

    if (ignoreAvailability == 0) {
        if (gGsServiceStatus != 1) {
            return 0;
        }
    }
    browser = GsMem_Alloc(sizeof(GsBrowser));
    if (browser == 0) {
        return 0;
    }
    browser->callback = callback;
    browser->arg = arg;
    browser->noQueries = 0;

    GsServerList_InitList(&browser->list, gameName, fromName, secretKey, version,
                          ignoreAvailability, GsBrowser_HandleListEvent, browser);
    GsQuery_InitQueries(&browser->engine, maxQueries, protocol, ignoreAvailability,
                        GsBrowser_HandleQueryResult, browser);

    return browser;
}
