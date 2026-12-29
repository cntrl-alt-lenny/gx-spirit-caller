#include "../game/datagrams.h"

/* Forgets a server that is being asked or waits for it. */
void GsQuery_CancelServerQuery(GsQuery *query, GsServer *server) {
    if (GsQuery_RemoveServer(&query->active, server) != 0) {
        return;
    }
    GsQuery_RemoveServer(&query->pending, server);
}
