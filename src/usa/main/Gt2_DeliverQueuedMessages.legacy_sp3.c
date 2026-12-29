#include "../game/datagrams.h"

/* Handles the messages that arrived early and are next in order now. */
int Gt2_DeliverQueuedMessages(Gt2Connection *connection) {
    int i;
    Gt2EarlyMessage *message;

restartAfterRemoval:
    for (i = DArray_GetCount(connection->earlyMessages) - 1; i >= 0; i--) {
        message = DArray_GetItem(connection->earlyMessages, i);
        if (message->sequence == connection->receiveSequence) {
            if (Gt2_DispatchOrderedMessage(connection, message->type,
                                           connection->receiveBuffer.data + message->offset,
                                           message->size)
                == 0) {
                return 0;
            }
            Gt2_RemoveQueuedMessage(connection, message, i);
            goto restartAfterRemoval;
        }
    }
    return 1;
}
