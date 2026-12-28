#include "../game/datagrams.h"

int Gt2_SendInitialChallenge(Gt2Connection *connection, void *name) {
    int local;

    if (Gt2_BeginReliableMessage(connection, 1, 0x27, &local) == 0) {
        return 0;
    }
    if (local != 0) {
        return 1;
    }
    Gt2_AppendBytes(&connection->sendBuffer, name, 0x20);
    return Gt2_SendLastQueuedMessage(connection) != 0;
}
