#include "../game/datagrams.h"

/* Sends a datagram to the other side and notes the time of the attempt: Gt2_SendDatagram also
 * returns 1 when the socket cannot take data. */
int Gt2_SendToPeer(Gt2Connection *connection, void *data, int size) {
    if (Gt2_SendDatagram(connection->socket, connection->address, connection->port, data, size)
        == 0) {
        return 0;
    }
    connection->lastSendTime = Gs_GetMilliseconds();
    return 1;
}
