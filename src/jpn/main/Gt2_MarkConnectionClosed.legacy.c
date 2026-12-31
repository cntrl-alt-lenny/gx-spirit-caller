/* Gt2_MarkConnectionClosed: one-shot state-transition guard. A connection that is not yet closed
 * leaves the socket's table and joins its list of closed ones; both calls take the address of the
 * (stack-homed) parameter. */
#include "../game/datagrams.h"

void Gt2_MarkConnectionClosed(Gt2Connection *connection) {
    if (connection->state == GT2_STATE_CLOSED) {
        return;
    }

    connection->state = GT2_STATE_CLOSED;
    GsHash_DeleteItem(connection->socket->connections, &connection);
    DArray_AppendItem(connection->socket->closedConnections, &connection);
}
