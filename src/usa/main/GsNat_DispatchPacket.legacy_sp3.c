#include "../game/datagrams.h"

#include "game/gs_registration.h"

typedef struct { unsigned char bytes[20]; } SmallPacket;

extern int GsNat_HasPacketMarker(const unsigned char *arg);
extern void GsNat_HandlePacketTypes1And2(GsNatNegotiation *negotiation,
        RegistrationHeader *packet, SocketAddress *from);
extern void GsNat_HandlePeerPacket(GsNatNegotiation *negotiation, GsNatPacket *packet,
    SocketAddress *from);
extern void GsNat_HandleNegotiationResult(GsNatNegotiation *negotiation, GsNatPacket *packet,
    SocketAddress *from);
void GsNat_DispatchPacket(unsigned char *p, int len, int arg) {
    union {
        SmallPacket bytes;
        GsNatPacket header;
    } small;
    union {
        RegistrationHeader registration;
        GsNatPacket header;
    } packet;
    unsigned char type;
    unsigned int key;
    GsNatNegotiation *o;
    if (GsNat_HasPacketMarker(p) == 0) return;
    type = p[7];
    if (type == NAT_PACKET_PEER_ADDRESS || type == NAT_PACKET_PING) {
        if (len < 20) return;
        small.bytes = *(SmallPacket *)p;
        key = small.header.cookie;
        o = GsNat_FindNegotiation(((key >> 24) & 0xff) | ((key >> 8) & 0xff00) | ((key << 8) & 0xff0000) | ((key << 24) & 0xff000000));
        if (o == 0) return;
        if (type == NAT_PACKET_PEER_ADDRESS) {
            GsNat_HandleNegotiationResult(o, &small.header, (SocketAddress *)arg);
        } else {
            GsNat_HandlePeerPacket(o, &small.header, (SocketAddress *)arg);
        }
    } else {
        if (len < 21) return;
        packet.registration = *(RegistrationHeader *)p;
        key = packet.header.cookie;
        o = GsNat_FindNegotiation(((key >> 24) & 0xff) | ((key >> 8) & 0xff00) | ((key << 8) & 0xff0000) | ((key << 24) & 0xff000000));
        if (o == 0) return;
        GsNat_HandlePacketTypes1And2(o, &packet.registration, (SocketAddress *)arg);
    }
}
