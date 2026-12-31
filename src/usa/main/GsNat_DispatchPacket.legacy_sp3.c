#include "../game/nat_session.h"
#include "../game/datagrams.h"

#include "game/gs_registration.h"

/* A direct GsNatPacket copy folds three instructions from the unaligned byte copy. */
typedef struct { unsigned char bytes[sizeof(GsNatPacket)]; } SmallPacket;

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
    if (GsNat_HasPacketMarker(p) == 0) {
        return;
    }
    type = p[7];
    if (type == NAT_PACKET_PEER_ADDRESS || type == NAT_PACKET_PING) {
        if (len < 20) {
            return;
        }
        small.bytes = *(SmallPacket *)p;
        key = small.header.cookie;
        o = GsNat_FindNegotiation(((key >> 24) & 0xff) | ((key >> 8) & 0xff00) | ((key << 8) & 0xff0000) | ((key << 24) & 0xff000000));
        if (o == 0) {
            return;
        }
        if (type == NAT_PACKET_PEER_ADDRESS) {
            GsNat_HandleNegotiationResult(o, &small.header, (SocketAddress *)arg);
        } else {
            GsNat_HandlePeerPacket(o, &small.header, (SocketAddress *)arg);
        }
    } else {
        if (len < 21) {
            return;
        }
        packet.registration = *(RegistrationHeader *)p;
        key = packet.header.cookie;
        o = GsNat_FindNegotiation(((key >> 24) & 0xff) | ((key >> 8) & 0xff00) | ((key << 8) & 0xff0000) | ((key << 24) & 0xff000000));
        if (o == 0) {
            return;
        }
        GsNat_HandlePacketTypes1And2(o, &packet.registration, (SocketAddress *)arg);
    }
}
