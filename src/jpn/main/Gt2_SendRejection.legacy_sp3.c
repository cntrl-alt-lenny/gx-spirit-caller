#include "../game/datagrams.h"

int Gt2_SendRejection(Gt2Connection *connection, void *data, int len) {
    int local;

    if (Gt2_BeginReliableMessage(connection, 5, len + 7, &local) == 0) {
        return 0;
    }
    if (local != 0) {
        return 1;
    }
    Gt2_AppendBytes(&connection->sendBuffer, data, len);
    return Gt2_SendLastQueuedMessage(connection) != 0;
}
