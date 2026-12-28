#include "../game/datagrams.h"

/* Notes a message of `size` bytes that is about to be written at the end of the send buffer.
 * Returns 0 if the list could not grow. */
int Gt2_QueueSendRecord(Gt2Connection *connection, unsigned short sequence, int size) {
    Gt2SentMessage message = {0};
    int offset = connection->sendBuffer.len;
    int before;
    int after;

    message.offset = offset;
    message.size = size;
    message.sequence = sequence;
    message.sentTime = Gs_GetMilliseconds();

    before = DArray_GetCount(connection->sentMessages);
    DArray_AppendItem(connection->sentMessages, &message);
    after = DArray_GetCount(connection->sentMessages);
    return (before + 1) == after;
}
