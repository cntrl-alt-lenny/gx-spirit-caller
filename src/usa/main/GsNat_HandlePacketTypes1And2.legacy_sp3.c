#include "../game/datagrams.h"

/* Fields through byte 12 of a 21-byte datagram. Case 2 echoes bytes 13 through 20 unchanged. */
typedef struct {
    unsigned char marker[6];
    unsigned char version;
    unsigned char type;
    unsigned int cookie;
    unsigned char index;
} RegistrationHeader;

void GsNat_HandlePacketTypes1And2(GsNatNegotiation *negotiation, RegistrationHeader *packet,
    SocketAddress *from) {
    switch (packet->type) {
    case 1:
        if (packet->index > 2) {
            return;
        }
        negotiation->isRegistered[packet->index] = 1;
        if (negotiation->state != NAT_STATE_REGISTERING) {
            return;
        }
        if (negotiation->isRegistered[1] == 0) {
            return;
        }
        if (negotiation->isRegistered[2] == 0) {
            return;
        }
        if (negotiation->gameSocket != -1) {
            if (negotiation->isRegistered[0] == 0) {
                return;
            }
        }
        negotiation->state = NAT_STATE_WAIT_PEER;
        negotiation->deadline = Gs_GetMilliseconds() + 10000;
        negotiation->progress(negotiation->state, negotiation->user);
        break;
    case 2:
        packet->type = 3;
        GsNat_SendDatagram(negotiation->socket, from->address,
            (unsigned short)(((from->port >> 8) & 0xff) | ((from->port << 8) & 0xff00)), packet, 21);
        break;
    }
}
