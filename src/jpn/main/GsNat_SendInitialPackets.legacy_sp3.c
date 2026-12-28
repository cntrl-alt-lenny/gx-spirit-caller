#include "../game/network_text.h"

#include "runtime/intrinsics.h"
#include <runtime/string.h>
#include "../game/datagrams.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { u8 header[6]; u8 type, command; u32 id; u8 kind, value, flag; u8 addr[4]; u8 port[2]; char name[64]; } Packet;
extern char gGsGameName[];
extern u32 gGsNatServer1Address, gGsNatServer2Address;
extern int Gs_GetMilliseconds(void);
extern u32 GsNat_ChooseLocalAddress(void);
extern int Runtime_GetStringLength(const char *s);
void GsNat_SendInitialPackets(GsNatNegotiation *negotiation) {
    u8 buffer[88];
    int len, sock;
    u32 addr, a, c, d, e;
    u16 port;
    Packet *b = (Packet *)buffer;
    __memcpy(b->header, gGsNatPacketMarker, 6);
    b->type = 2;
    b->command = 0;
    b->value = negotiation->clientIndex;
    b->id = ((negotiation->cookie >> 24) & 0xff) | ((negotiation->cookie >> 8) & 0xff00) | ((negotiation->cookie << 8) & 0xff0000) | ((negotiation->cookie << 24) & 0xff000000);
    b->flag = negotiation->gameSocket != -1;
    a = GsNat_ChooseLocalAddress();
    c = GsNat_ChooseLocalAddress();
    d = GsNat_ChooseLocalAddress();
    e = GsNat_ChooseLocalAddress();
    addr = ((d >> 24) & 0xff) | ((e >> 8) & 0xff00) | ((c << 8) & 0xff0000) | ((a << 24) & 0xff000000);
    buffer[15] = addr >> 24;
    buffer[16] = addr >> 16;
    buffer[17] = addr >> 8;
    buffer[18] = addr;
    buffer[19] = 0;
    buffer[20] = 0;
    strcpy((char *)&buffer[21], gGsGameName);
    len = Runtime_GetStringLength(gGsGameName) + 22;
    if (b->flag && negotiation->isRegistered[0] == 0) {
        b->kind = 0;
        GsNat_SendDatagram(negotiation->gameSocket, gGsNatServer1Address, 0x6cfd, b, len);
    }
    if (negotiation->isRegistered[1] == 0) {
        b->kind = 1;
        GsNat_SendDatagram(negotiation->socket, gGsNatServer1Address, 0x6cfd, b, len);
    }
    sock = b->flag ? negotiation->gameSocket : negotiation->socket;
    port = ((GsNat_GetLocalNetworkPort(b->flag ? negotiation->gameSocket : negotiation->socket) >> 8) & 0xff) | ((GsNat_GetLocalNetworkPort(sock) << 8) & 0xff00);
    buffer[19] = port >> 8;
    buffer[20] = port;
    if (negotiation->isRegistered[2] == 0) {
        b->kind = 2;
        GsNat_SendDatagram(negotiation->socket, gGsNatServer2Address, 0x6cfd, b, len);
    }
    negotiation->deadline = Gs_GetMilliseconds() + 0x1f4;
    negotiation->retryLimit = 0x1e;
}
