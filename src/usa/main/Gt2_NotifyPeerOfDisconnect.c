#include "../game/datagrams.h"

/* Tells the other side of a connection that it does not exist any more. */
int Gt2_NotifyPeerOfDisconnect(Gt2Connection *connection) {
    return Gt2_SendDisconnectNotice(connection->socket, connection->address, connection->port);
}
