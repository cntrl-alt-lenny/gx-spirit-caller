#include "../game/datagrams.h"

/* Sends again each message that was not acknowledged for more than a second. */
int Gt2_RetryTimedOutMessages(Gt2Connection *connection, unsigned int now) {
    Gt2SentMessage *message;
    int i;
    int count;

    count = DArray_GetCount(connection->sentMessages);
    for (i = 0; i < count; i++) {
        message = DArray_GetItem(connection->sentMessages, i);
        if (now - message->sentTime > 1000) {
            if (Gt2_ResendMessage(connection, message) == 0) {
                return 0;
            }
        }
    }
    return 1;
}
