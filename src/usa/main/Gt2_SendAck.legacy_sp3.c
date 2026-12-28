#include "runtime/intrinsics.h"

#include "../game/datagrams.h"

extern void Gt2_WriteBigEndian16(char *p, int idx, int hw);
extern int gGt2MessageMagic;

/* Tells the other side the number that is expected next. */
int Gt2_SendAck(Gt2Connection *connection) {
    char packet[5];

    __memcpy(packet, &gGt2MessageMagic, 2);
    packet[2] = GT2_MESSAGE_ACK;
    Gt2_WriteBigEndian16(packet, 3, connection->receiveSequence);
    if (Gt2_SendToPeer(connection, packet, 5) == 0) {
        return 0;
    }
    connection->isAckPending = 0;
    return 1;
}
