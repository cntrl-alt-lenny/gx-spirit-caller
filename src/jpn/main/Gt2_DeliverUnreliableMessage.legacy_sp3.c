#include "../game/datagrams.h"

/* Gives a message to the first receive filter, or to the game if there is no filter. Before the
 * connection is open it is dropped. */
int Gt2_DeliverUnreliableMessage(Gt2Connection *connection, void *message, int size) {
    if (connection->state != GT2_STATE_CONNECTED && connection->state != GT2_STATE_CLOSING) {
        return 1;
    }
    if (DArray_GetCount(connection->receiveFilters) != 0) {
        return Gt2_RunReceiveFilter(connection, 0, message, size, 0) != 0;
    }
    return Gt2_NotifyMessage(connection, message, size, 0) != 0;
}
