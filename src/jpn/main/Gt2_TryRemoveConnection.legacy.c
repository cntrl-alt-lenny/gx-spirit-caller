#include "../game/datagrams.h"

/* Takes a connection that nobody needs out of its socket. A closed one is in the list of closed
 * connections, which also frees it; any other is in the table, which does not. */
void Gt2_TryRemoveConnection(Gt2Connection *connection) {
    int count, i;

    if (connection->isDecisionPending != 0) {
        return;
    }
    if (connection->useCount != 0) {
        return;
    }
    if (connection->state == GT2_STATE_CLOSED) {
        count = DArray_GetCount(connection->socket->closedConnections);
        for (i = 0; i < count; i++) {
            if (connection
                == *(Gt2Connection **)DArray_GetItem(connection->socket->closedConnections, i)) {
                DArray_DeleteItem(connection->socket->closedConnections, i);
                return;
            }
        }
        return;
    }

    GsHash_DeleteItem(connection->socket->connections, &connection);
}
