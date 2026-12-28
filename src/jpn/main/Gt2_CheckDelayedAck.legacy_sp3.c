#include "../game/datagrams.h"

/* Sends the acknowledgement once one has been pending for a while. isAckPending decides: a message
 * that is sent again carries the number too but leaves it set. */
int Gt2_CheckDelayedAck(Gt2Connection *connection, int now) {
    int elapsed;

    if (connection->isAckPending == 0) {
        return 1;
    }
    elapsed = now - connection->ackRequestTime;
    if ((unsigned int)elapsed > GT2_ACK_DELAY_MSEC && Gt2_SendAck(connection) == 0) {
        return 0;
    }
    return 1;
}
