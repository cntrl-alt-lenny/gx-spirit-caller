#include "runtime/intrinsics.h"

#include "../game/datagrams.h"

extern int gGt2MessageMagic;

/* Tells an address that there is no connection to it here. */
int Gt2_SendDisconnectNotice(Gt2Socket *socket, int address, unsigned short port) {
    char packet[3];

    __memcpy(packet, &gGt2MessageMagic, 2);
    packet[2] = GT2_MESSAGE_CLOSED;
    return Gt2_SendDatagram(socket, address, port, packet, 3) != 0;
}
