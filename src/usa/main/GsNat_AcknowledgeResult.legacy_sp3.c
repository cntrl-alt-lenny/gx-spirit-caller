#include "../game/nat_session.h"
#include "../game/network_text.h"

#include "runtime/intrinsics.h"
#include "../game/datagrams.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { u8 header[6]; u8 type, command; u32 id; u8 kind, value; } Packet;
void GsNat_AcknowledgeResult(GsNatNegotiation *negotiation, SocketAddress *from) {
    u8 buffer[28];
    __memcpy(((Packet *)buffer)->header, gGsNatPacketMarker, 6);
    ((Packet *)buffer)->type = 2;
    ((Packet *)buffer)->command = 6;
    ((Packet *)buffer)->value = negotiation->clientIndex;
    ((Packet *)buffer)->id = ((negotiation->cookie >> 24) & 0xff) | ((negotiation->cookie >> 8) & 0xff00) | ((negotiation->cookie << 8) & 0xff0000) | ((negotiation->cookie << 24) & 0xff000000);
    GsNat_SendDatagram(negotiation->socket, from->address, (u16)(((from->port >> 8) & 0xff) | ((from->port << 8) & 0xff00)), buffer, 0x15);
}
