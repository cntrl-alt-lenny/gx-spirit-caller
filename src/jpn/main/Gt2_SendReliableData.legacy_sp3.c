#include "../game/peer_socket.h"
#include "../game/datagrams.h"

int Gt2_SendReliableData(Gt2Connection *connection, void *data, int len) {
    int local;

    if (Gt2_BeginReliableMessage(connection, 0, len + 7, &local) == 0) {
        return 0;
    }
    if (local != 0) {
        return 1;
    }
    Gt2_AppendBytes(&connection->sendBuffer, data, len);
    return Gt2_SendLastQueuedMessage(connection) != 0;
}
