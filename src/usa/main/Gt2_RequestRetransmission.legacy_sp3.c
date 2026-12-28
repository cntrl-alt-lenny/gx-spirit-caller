#include "runtime/intrinsics.h"

#include "../game/datagrams.h"

extern void Gt2_WriteBigEndian16(char *p, int idx, int hw);
extern int gGt2MessageMagic;

/* Asks for the messages `first` to `last` again; a single number is sent once. */
int Gt2_RequestRetransmission(Gt2Connection *connection, int first, int last) {
    char packet[7];
    int size = 0;

    __memcpy(packet, &gGt2MessageMagic, 2);
    packet[2] = GT2_MESSAGE_RESEND;
    Gt2_WriteBigEndian16(packet, 3, first);
    size += 5;
    if (first != last) {
        Gt2_WriteBigEndian16(packet, size, last);
        size += 2;
    }
    if (Gt2_SendToPeer(connection, packet, size) == 0) {
        return 0;
    }
    return 1;
}
