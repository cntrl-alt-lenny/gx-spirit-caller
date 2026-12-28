#include "../game/datagrams.h"

typedef struct { unsigned char bytes[20]; } SmallPacket;
typedef struct { unsigned char bytes[21]; } Packet;
typedef struct Object Object;
typedef struct Header Header;
extern int GsNat_HasPacketMarker(const unsigned char *arg);
extern void GsNat_HandlePacketTypes1And2(Object *negotiation, Packet *packet, Header *from);
extern void GsNat_HandlePeerPacket(GsNatNegotiation *negotiation, GsNatPacket *packet,
    SocketAddress *from);
extern void GsNat_HandleNegotiationResult(GsNatNegotiation *negotiation, GsNatPacket *packet,
    SocketAddress *from);
void GsNat_DispatchPacket(unsigned char *p, int len, int arg) {
    SmallPacket small;
    Packet packet;
    unsigned char type;
    unsigned int key;
    GsNatNegotiation *o;
    if (GsNat_HasPacketMarker(p) == 0) return;
    type = p[7];
    if (type == NAT_PACKET_PEER_ADDRESS || type == NAT_PACKET_PING) {
        if (len < 20) return;
        small = *(SmallPacket *)p;
        key = *(unsigned int *)&small.bytes[8];
        o = GsNat_FindNegotiation(((key >> 24) & 0xff) | ((key >> 8) & 0xff00) | ((key << 8) & 0xff0000) | ((key << 24) & 0xff000000));
        if (o == 0) return;
        if (type == NAT_PACKET_PEER_ADDRESS) {
            GsNat_HandleNegotiationResult(o, (GsNatPacket *)&small, (SocketAddress *)arg);
        } else {
            GsNat_HandlePeerPacket(o, (GsNatPacket *)&small, (SocketAddress *)arg);
        }
    } else {
        if (len < 21) return;
        packet = *(Packet *)p;
        key = *(unsigned int *)&packet.bytes[8];
        o = GsNat_FindNegotiation(((key >> 24) & 0xff) | ((key >> 8) & 0xff00) | ((key << 8) & 0xff0000) | ((key << 24) & 0xff000000));
        if (o == 0) return;
        GsNat_HandlePacketTypes1And2((Object *)o, &packet, (Header *)arg);
    }
}
