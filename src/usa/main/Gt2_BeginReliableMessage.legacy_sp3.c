#include "../game/datagrams.h"

extern int gGt2MessageMagic;   /* its first 2 bytes start the messages with a header */

/* Writes the header of a reliable message to the send buffer. `size` is that of the whole message;
 * the caller appends the rest and calls Gt2_SendLastQueuedMessage. If there is no room for it the
 * connection is closed and *isClosed set to 1. Returns 0, without writing *isClosed, if closing it
 * returned 0. */
int Gt2_BeginReliableMessage(Gt2Connection *connection, int type, int size, int *isClosed) {
    if (Gt2_GetBufferSpace(&connection->sendBuffer) < size) {
        if (Gt2_CloseOutOfMemory(connection) == 0) {
            return 0;
        }
        *isClosed = 1;
        return 1;
    }
    if (Gt2_QueueSendRecord(connection, connection->sendSequence, size) == 0) {
        if (Gt2_CloseOutOfMemory(connection) == 0) {
            return 0;
        }
        *isClosed = 1;
        return 1;
    }
    Gt2_AppendBytes(&connection->sendBuffer, &gGt2MessageMagic, 2);
    Gt2_AppendByte(&connection->sendBuffer, (unsigned char)type);
    Gt2_AppendBigEndian16(&connection->sendBuffer, connection->sendSequence++);
    Gt2_AppendBigEndian16(&connection->sendBuffer, connection->receiveSequence);
    *isClosed = 0;
    return 1;
}
