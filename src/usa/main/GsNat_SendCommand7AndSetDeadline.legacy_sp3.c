#include <runtime/intrinsics.h>

#include "../game/datagrams.h"

extern unsigned char gGsNatPacketMarker[6];  /* the marker that starts a NAT negotiation packet */

/* Sends a ping to the other side and sets the deadline: of the next try or, when already connected,
 * of the end of the negotiation. It goes out from the game's socket, if there is one. */
void GsNat_SendCommand7AndSetDeadline(GsNatNegotiation *negotiation) {
    GsNatPacket packet;
    int socket;

    __memcpy(packet.marker, gGsNatPacketMarker, 6);
    packet.version = NAT_PACKET_VERSION;
    packet.type = NAT_PACKET_PING;
    packet.cookie = SWAP_BYTES_32(negotiation->cookie);
    packet.address = negotiation->peerAddress;
    packet.port = SWAP_BYTES_16(negotiation->peerPort);
    packet.hasPeerPing = negotiation->hasPeerPing;
    packet.status = negotiation->state == NAT_STATE_PINGING ? 0 : 1;
    socket = negotiation->gameSocket;
    if (socket == -1) {
        socket = negotiation->socket;
    }
    GsNat_SendDatagram(socket, negotiation->peerAddress, negotiation->peerPort, &packet,
                       sizeof(packet));
    negotiation->deadline = Gs_GetMilliseconds() + NAT_PING_INTERVAL_MSEC;
    negotiation->retryLimit = NAT_PING_RETRY_LIMIT;
    if (negotiation->hasPeerPing != 0) {
        negotiation->hasAnsweredPing = 1;
    }
}
