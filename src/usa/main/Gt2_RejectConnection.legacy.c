#include "../game/datagrams.h"

/* Turns down a connection that waits for the game's decision. The message may be null; a size of
 * -1 stands for a text and includes its final zero. */
void Gt2_RejectConnection(Gt2Connection *connection, char *message, int size) {
    connection->isDecisionPending = 0;
    if (connection->state != GT2_STATE_WAIT_DECISION) {
        return;
    }

    Gt2_NormalisePayload(&message, &size);
    Gt2_SendRejection(connection, message, size);
    connection->state = GT2_STATE_CLOSING;
}
