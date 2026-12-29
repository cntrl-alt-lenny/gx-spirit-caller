#include "../game/datagrams.h"

/* Asks the servers that wait, as long as fewer than maxQueries are being asked. */
void GsQuery_StartQueuedQueries(GsQuery *query) {
    GsServerQueue *waiting = &query->pending;

    while (query->active.count < query->maxQueries && query->pending.count > 0) {
        GsServer *server = GsQuery_PopServer(waiting);

        GsQuery_QueueAndMaybeSendQuery(query, server);
    }
}
