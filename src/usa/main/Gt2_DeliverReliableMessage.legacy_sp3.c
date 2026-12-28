#include "../game/datagrams.h"

/* Gives a message to the first receive filter, or to the game if there is no filter. It is an error
 * of the other side to send one before the connection is open. */
int Gt2_DeliverReliableMessage(Gt2Connection *connection, void *message, int size) {
    int state = connection->state;

    if (state != GT2_STATE_CONNECTED && state != GT2_STATE_CLOSING) {
        if (Gt2_CloseOnProtocolError(connection) == 0) {
            return 0;
        }
    } else {
        if (DArray_GetCount(connection->receiveFilters) != 0) {
            return Gt2_RunReceiveFilter(connection, 0, message, size, 1) != 0;
        }
        if (Gt2_NotifyMessage(connection, message, size, 1) == 0) {
            return 0;
        }
    }
    return 1;
}
