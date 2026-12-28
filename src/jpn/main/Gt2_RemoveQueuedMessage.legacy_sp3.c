#include "../game/datagrams.h"

/* Removes an early message from the list and its bytes from the receive buffer; the messages behind
 * it in the buffer move up. */
void Gt2_RemoveQueuedMessage(Gt2Connection *connection, Gt2EarlyMessage *message, int index) {
    int end = 0;
    int offset = message->offset;
    int size = message->size;
    int count;
    int i;

    DArray_DeleteItem(connection->earlyMessages, index);
    count = DArray_GetCount(connection->earlyMessages);
    for (i = 0; i < count; i++) {
        Gt2EarlyMessage *other = DArray_GetItem(connection->earlyMessages, i);

        if (other->offset > offset) {
            int otherEnd;

            other->offset = other->offset - size;
            /* The original works out the last end too, and does not use it. */
            otherEnd = other->offset + other->size;
            if (end <= otherEnd) {
                end = otherEnd;
            }
        }
    }
    Gt2_RemoveBufferRange(&connection->receiveBuffer, offset, size);
}
