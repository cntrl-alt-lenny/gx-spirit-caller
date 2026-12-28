#include "../game/datagrams.h"

/* The socket gave error -15 for this address: closes its connection. One started here that waits
 * for the answer to its challenge is kept until its time is over. */
int Gt2_HandleSocketErrorMinus15(Gt2Socket *socket, int address, unsigned short port) {
    Gt2Connection *connection = Gt2_FindConnection(socket, address, port);

    if (socket->receivedDatagram != 0
        && Gt2_NotifyPacket(socket, connection, address, port, 1, 0, 0, 0) == 0) {
        return 0;
    }
    if (connection == 0) {
        return 1;
    }
    if (connection->state == GT2_STATE_SENT_CHALLENGE) {
        if (connection->connectTimeout == 0
            || (unsigned int)Gs_GetMilliseconds() - connection->startTime
                   < (unsigned int)connection->connectTimeout) {
            return 1;
        }
        if (Gt2_CloseAndNotify(connection, GT2_TIMED_OUT, GT2_CLOSED_THERE) == 0) {
            return 0;
        }
    } else if (Gt2_CloseAndNotify(connection, GT2_REJECTED, GT2_CLOSED_THERE) == 0) {
        return 0;
    }
    return 1;
}
