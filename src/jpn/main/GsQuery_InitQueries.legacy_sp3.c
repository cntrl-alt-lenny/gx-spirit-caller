#include "../game/server_browser.h"

extern void Gs_DoNothing();

/* Does nothing when the online services are not available, unless told to ignore that. */
void GsQuery_InitQueries(GsQueryEngine *engine, int maxQueries, int protocol,
                         int ignoreAvailability, GsQueryCallback callback, void *arg) {
    if (ignoreAvailability == 0 && gGsServiceStatus != 1) {
        return;
    }
    Gs_DoNothing();
    engine->protocol = protocol;
    engine->maxQueries = maxQueries;
    engine->numRequestedKeys = 0;
    engine->callback = callback;
    engine->arg = arg;
    engine->publicAddress = 0;
    engine->socket = Gs_OpenSocket(2, 2, 0);
    GsQuery_InitQueue(&engine->pending);
    GsQuery_InitQueue(&engine->active);
}
