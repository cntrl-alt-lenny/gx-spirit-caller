#include "../game/datagrams.h"

/* Asks the servers that wait, as long as fewer than maxActive are being asked. */
void GsQuery_StartQueuedQueries(GsQuery *query) {
    GsServerQueue *waiting = &query->waiting;

    while (query->active.count < query->maxActive && query->waiting.count > 0) {
        GsServer *server = GsQuery_PopServer(waiting);

        GsQuery_QueueAndMaybeSendQuery(query, server);
    }
}
