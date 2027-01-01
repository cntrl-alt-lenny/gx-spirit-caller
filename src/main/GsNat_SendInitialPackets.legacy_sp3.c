#include "game/gs_service_data.h"
#include "game/nat_data.h"
#include "game/gs_registration.h"
#include "game/nat_session.h"
#include "game/network_text.h"

#include "runtime/intrinsics.h"
#include <runtime/string.h>
#include "game/datagrams.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define NAT_SERVER_PORT 27901
#define RESEND_MS 500
#define MAX_RETRIES 30

/* Sends the first packets of a NAT negotiation to the two servers, those that are not answered yet;
 * GsNat_UpdateNegotiation calls it again every 500 ms, up to 30 times. Behind the record come our
 * own address and port, highest byte first, and the name of the game. */
void GsNat_SendInitialPackets(GsNatNegotiation *negotiation) {
    u8 buffer[88];
    int len, sock;
    u32 addr, a, c, d, e;
    u16 port;
    GsNatRequest *request = (GsNatRequest *)buffer;
    __memcpy(request->marker, gGsNatPacketMarker, 6);
    request->version = 2;
    request->command = 0;
    request->clientIndex = negotiation->clientIndex;
    request->cookie = ((negotiation->cookie >> 24) & 0xff) | ((negotiation->cookie >> 8) & 0xff00) | ((negotiation->cookie << 8) & 0xff0000) | ((negotiation->cookie << 24) & 0xff000000);
    request->usesGameSocket = negotiation->gameSocket != -1;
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
    if (request->usesGameSocket && negotiation->isRegistered[0] == 0) {
        request->index = 0;
        GsNat_SendDatagram(negotiation->gameSocket, gGsNatServer1Address, NAT_SERVER_PORT, request, len);
    }
    if (negotiation->isRegistered[1] == 0) {
        request->index = 1;
        GsNat_SendDatagram(negotiation->socket, gGsNatServer1Address, NAT_SERVER_PORT, request, len);
    }
    sock = request->usesGameSocket ? negotiation->gameSocket : negotiation->socket;
    port = ((GsNat_GetLocalNetworkPort(request->usesGameSocket ? negotiation->gameSocket : negotiation->socket) >> 8) & 0xff) | ((GsNat_GetLocalNetworkPort(sock) << 8) & 0xff00);
    buffer[19] = port >> 8;
    buffer[20] = port;
    if (negotiation->isRegistered[2] == 0) {
        request->index = 2;
        GsNat_SendDatagram(negotiation->socket, gGsNatServer2Address, NAT_SERVER_PORT, request, len);
    }
    negotiation->deadline = Gs_GetMilliseconds() + RESEND_MS;
    negotiation->retryLimit = MAX_RETRIES;
}
