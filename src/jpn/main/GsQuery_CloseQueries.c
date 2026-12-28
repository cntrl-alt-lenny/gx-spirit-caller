#include "../game/server_browser.h"

/* Closes the engine's socket and forgets all queries. */
void GsQuery_CloseQueries(GsQueryEngine *engine) {
    Gs_CloseSocket(engine->socket);
    engine->socket = -1;
    GsQuery_InitQueue(&engine->pending);
    GsQuery_InitQueue(&engine->active);
}
