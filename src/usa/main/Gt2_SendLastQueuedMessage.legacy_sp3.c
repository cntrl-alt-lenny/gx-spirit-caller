#include "../game/gt2_data.h"
#include "../game/datagrams.h"

/* Sends the newest message of the send buffer. Its header acknowledges what was received, so no
 * separate acknowledgement is due any more. */
int Gt2_SendLastQueuedMessage(Gt2Connection *connection) {
    int count = DArray_GetCount(connection->sentMessages);
    Gt2SentMessage *message;

    if (count <= 0) {
        Assert_Fail(gGt2MessageLengthAssertText, gGt2MessageFileName, 0, 0x475);
    }

    message = DArray_GetItem(connection->sentMessages, count - 1);
    if (Gt2_SendToPeer(connection, connection->sendBuffer.data + message->offset, message->size)
        == 0) {
        return 0;
    }
    connection->isAckPending = 0;
    return 1;
}
