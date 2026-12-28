#include <runtime/string.h>

#include "../game/datagrams.h"

extern int gGt2MessageMagic;

/* Sends the game's data as it is; data that starts like a message gets the magic bytes once more
 * before it. If there is no room for that, it is dropped. */
int Gt2_SendUnreliableData(Gt2Connection *connection, void *data, int size) {
    int total;
    char *start;

    if (size < 2 || memcmp(data, &gGt2MessageMagic, 2) != 0) {
        if (Gt2_SendToPeer(connection, data, size) == 0) {
            return 0;
        }
        return 1;
    }
    total = size + 2;
    if (Gt2_GetBufferSpace(&connection->sendBuffer) < total) {
        return 1;
    }
    start = connection->sendBuffer.data + connection->sendBuffer.len;
    Gt2_AppendBytes(&connection->sendBuffer, &gGt2MessageMagic, 2);
    Gt2_AppendBytes(&connection->sendBuffer, data, size);
    if (Gt2_SendToPeer(connection, start, total) == 0) {
        return 0;
    }
    Gt2_RemoveBufferRange(&connection->sendBuffer, -1, total);
    return 1;
}
