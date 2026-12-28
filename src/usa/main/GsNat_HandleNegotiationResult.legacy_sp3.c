#include "../game/datagrams.h"

extern void GsNat_AcknowledgeResult(GsNatNegotiation *negotiation, SocketAddress *from);

void GsNat_HandleNegotiationResult(GsNatNegotiation *negotiation, GsNatPacket *packet,
    SocketAddress *from) {
    int r;

    if (packet->status == 0) {
        GsNat_AcknowledgeResult(negotiation, from);
    }
    if (negotiation->state >= NAT_STATE_PINGING) {
        return;
    }
    if (packet->status != 0) {
        r = 3;
        if (packet->status == 1) {
            r = 1;
        } else if (packet->status == 2) {
            r = 2;
        }
        negotiation->completed(r, -1, 0, negotiation->user);
        GsNat_CancelNegotiation(negotiation->cookie);
        return;
    }
    negotiation->peerAddress = packet->address;
    negotiation->peerPort = ((packet->port >> 8) & 0xff) | ((packet->port << 8) & 0xff00);
    negotiation->retries = 0;
    negotiation->state = NAT_STATE_PINGING;
    negotiation->progress(negotiation->state, negotiation->user);
    GsNat_SendCommand7AndSetDeadline(negotiation);
}
