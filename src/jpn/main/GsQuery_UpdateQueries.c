#include "../game/datagrams.h"

/* To be called regularly; does nothing while no server is being asked. Takes the answers, gives up
 * on servers that do not answer and asks the next ones. When the last one is done the callback
 * gets QUERY_ALL_DONE. */
void GsQuery_UpdateQueries(GsQuery *query) {
    if (query->active.count == 0) {
        return;
    }

    GsQuery_ReceiveReplies(query, 0);
    GsQuery_ExpireQueries(query);

    if (query->waiting.count > 0) {
        GsQuery_StartQueuedQueries(query);
    }

    if (query->active.count != 0) {
        return;
    }

    query->callback(query, QUERY_ALL_DONE, 0, query->user);
}
