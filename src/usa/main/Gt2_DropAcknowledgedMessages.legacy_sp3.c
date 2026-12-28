#include "../game/datagrams.h"

/* Remove the acknowledged prefix and shift the remaining offsets back by its byte count. */
int Gt2_DropAcknowledgedMessages(Gt2Connection *connection, int nextExpected) {
    int count;
    int i;
    int removedBytes;
    Gt2SentMessage *entry;

    count = DArray_GetCount(connection->sentMessages);
    if (count == 0) {
        return 1;
    }
    for (i = 0; i < count; i++) {
        entry = DArray_GetItem(connection->sentMessages, i);
        if (Gt2_CompareSequences(entry->sequence, nextExpected) >= 0) {
            break;
        }
    }
    if (i == 0) {
        return 1;
    }
    while (i-- != 0) {
        DArray_DeleteItem(connection->sentMessages, i);
    }
    count = DArray_GetCount(connection->sentMessages);
    if (count == 0) {
        connection->sendBuffer.len = 0;
        return 1;
    }
    removedBytes = ((Gt2SentMessage *)DArray_GetItem(connection->sentMessages, 0))->offset;
    for (i = 0; i < count; i++) {
        entry = DArray_GetItem(connection->sentMessages, i);
        entry->offset -= removedBytes;
    }
    Gt2_RemoveBufferRange(&connection->sendBuffer, 0, removedBytes);
    return 1;
}
