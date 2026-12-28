#include "../game/datagrams.h"

/* Sends a message of the game over an open connection; does nothing in any other state. The first
 * send filter, if there is one, gets it instead. A size of -1 stands for a text and includes its
 * final zero. */
void Gt2_SendMessage(Gt2Connection *connection, char *message, int size, int isReliable) {
    if (connection->state != GT2_STATE_CONNECTED) {
        return;
    }
    Gt2_NormalisePayload(&message, &size);
    if (DArray_GetCount(connection->sendFilters) != 0) {
        Gt2_RunSendFilter(connection, 0, message, size, isReliable);
    } else {
        Gt2_SendPayload(connection, message, size, isReliable);
    }
}
