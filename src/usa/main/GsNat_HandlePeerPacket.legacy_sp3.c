#include "../game/datagrams.h"

extern int Gs_GetMilliseconds(void);

void GsNat_HandlePeerPacket(GsNatNegotiation *negotiation, GsNatPacket *packet,
    SocketAddress *from) {
    if (negotiation->state < NAT_STATE_PINGING) {
        return;
    }
    negotiation->peerAddress = from->address;
    negotiation->peerPort = ((from->port >> 8) & 0xff) | ((from->port << 8) & 0xff00);
    negotiation->hasPeerPing = 1;
    if (packet->hasPeerPing == 0) {
        GsNat_SendCommand7AndSetDeadline(negotiation);
        return;
    }
    if (negotiation->state == NAT_STATE_PINGING) {
        if (negotiation->hasAnsweredPing == 0) {
            GsNat_SendCommand7AndSetDeadline(negotiation);
        }
        negotiation->state = NAT_STATE_CONNECTED;
        negotiation->deadline = Gs_GetMilliseconds() + 5000;
        if (negotiation->gameSocket != -1) {
            negotiation->completed(0, negotiation->gameSocket, from, negotiation->user);
        }
        return;
    }
    if (packet->status == 0) {
        GsNat_SendCommand7AndSetDeadline(negotiation);
    }
}
