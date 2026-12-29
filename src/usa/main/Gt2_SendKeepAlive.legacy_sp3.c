#include "../game/datagrams.h"

int Gt2_SendKeepAlive(Gt2Connection *connection) {
    int isClosed;

    if (Gt2_BeginReliableMessage(connection, GT2_MESSAGE_KEEP_ALIVE, GT2_HEADER_SIZE,
            &isClosed) == 0) {
        return 0;
    }
    if (isClosed != 0) {
        return 1;
    }
    return Gt2_SendLastQueuedMessage(connection) != 0;
}
