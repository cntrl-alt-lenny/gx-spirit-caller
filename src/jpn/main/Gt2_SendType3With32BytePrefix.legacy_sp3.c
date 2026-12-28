#include "../game/datagrams.h"

/* Sends the response to the other side's challenge, followed by the game's first message. */
int Gt2_SendType3With32BytePrefix(Gt2Connection *connection, void *response, void *message, int size) {
    int isClosed;

    if (Gt2_BeginReliableMessage(connection, GT2_MESSAGE_RESPONSE,
                                 size + (GT2_HEADER_SIZE + GT2_CHALLENGE_SIZE), &isClosed)
        == 0) {
        return 0;
    }
    if (isClosed != 0) {
        return 1;
    }
    Gt2_AppendBytes(&connection->sendBuffer, response, GT2_CHALLENGE_SIZE);
    Gt2_AppendBytes(&connection->sendBuffer, message, size);
    return Gt2_SendLastQueuedMessage(connection) != 0;
}
