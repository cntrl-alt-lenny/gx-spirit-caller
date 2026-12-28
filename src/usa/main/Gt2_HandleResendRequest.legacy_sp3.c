#include "../game/datagrams.h"

/* The other side misses one message, or all from one number to another: sends them again. */
int Gt2_HandleResendRequest(Gt2Connection *connection, unsigned char *data, int size) {
    Gt2SentMessage *message;
    unsigned int first;
    unsigned int last;
    int count;
    int i;

    first = Gt2_ReadBigEndian16(data, 0);
    if (size == 2) {
        last = first;
    } else if (size == 4) {
        last = Gt2_ReadBigEndian16(data, 2);
    } else {
        return Gt2_CloseOnProtocolError(connection) != 0;
    }
    count = DArray_GetCount(connection->sentMessages);
    for (i = 0; i < count; i++) {
        message = DArray_GetItem(connection->sentMessages, i);
        if (Gt2_CompareSequences(message->sequence, first) >= 0
            && Gt2_CompareSequences(message->sequence, last) <= 0) {
            if (Gt2_ResendMessage(connection, message) == 0) {
                return 0;
            }
        }
    }
    return 1;
}
