#include "../game/server_browser.h"

/* Asks the server now, or queues it while `maxQueries` servers are being asked. 0xc3 clears the two
 * pending bits and also 0x10 and GS_SERVER_UNK20. With GS_QUERY_NONE that is all: nothing is asked
 * or queued. */
void GsQuery_ScheduleQuery(GsQueryEngine *engine, GsServer *server, int front, int mode) {
    server->state &= 0xc3;
    if (mode == GS_QUERY_BASIC) {
        server->state |= GS_SERVER_BASIC_PENDING;
    } else if (mode == GS_QUERY_FULL) {
        server->state |= GS_SERVER_FULL_PENDING;
    } else if (mode == GS_QUERY_NONE) {
        return;
    }
    if (engine->active.count < engine->maxQueries) {
        GsQuery_QueueAndMaybeSendQuery(engine, server);
        return;
    }
    if (front != 0) {
        GsQuery_PrependServer(&engine->pending, server);
    } else {
        GsQuery_AppendServer(&engine->pending, server);
    }
}
