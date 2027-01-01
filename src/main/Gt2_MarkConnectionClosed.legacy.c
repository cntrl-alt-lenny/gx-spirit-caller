/* Takes a connection out of the socket's table and puts it in the list of closed ones, if it is not
 * closed yet. */
#include "game/datagrams.h"

void Gt2_MarkConnectionClosed(Gt2Connection *connection) {
    if (connection->state == GT2_STATE_CLOSED) {
        return;
    }

    connection->state = GT2_STATE_CLOSED;
    GsHash_DeleteItem(connection->socket->connections, &connection);
    DArray_AppendItem(connection->socket->closedConnections, &connection);
}
