/* The same code as in Europe; only the record of the match is 8 bytes shorter here. */
#include "../game/gs_sockets.h"
#include "../game/peer_socket.h"
#include "../game/dwc_match.h"

extern unsigned int Dwc_GetRandomValue(unsigned int limit);
/* Not from server_browser.h: it declares Gs_SendDatagram in another way than datagrams.h. */
struct GsServer;
extern unsigned short GsServer_GetPrivatePort(struct GsServer *server); /* private port */
extern int GsServer_GetPrivateAddress(struct GsServer *server);         /* private address */
extern int GsServer_HasPrivateAddress(struct GsServer *server);         /* has it one? */
extern unsigned short GsServer_GetPort(struct GsServer *server);
extern int GsServer_GetAddress(struct GsServer *server);
extern int GsBrowser_GetAddressForComparison(struct GsBrowser *browser); /* our public address */

/* Connects to the next peer. With `clientIndex` 0 this console chooses between a direct connection
 * and NAT negotiation with a new cookie. A server with a private address is reached directly if it
 * has the public address of this console, any other server if this console's own address passes the
 * test below. With `clientIndex` 1 it joins the negotiation of `cookie`. */
int DwcMatch_StartPeerConnection(int clientIndex, unsigned int cookie, void *server) {
    int index = DWC_MATCH->memberCount;
    int useNat;
    int result = 0;

    if (clientIndex == 0) {
        DwcMatchWork *work = DWC_MATCH;

        cookie = (work->ownProfileId & 0xffff) | (DWC_MATCH->cookieHigh << 16);
        if (GsServer_HasPrivateAddress(server) != 0) {
            int address = GsServer_GetAddress(server);

            if (address != GsBrowser_GetAddressForComparison(DWC_MATCH->browser)) {
                useNat = 1;
            } else {
                DWC_MATCH->connectAddresses[index] = GsServer_GetPrivateAddress(server);
                DWC_MATCH->connectPorts[index] = GsServer_GetPrivatePort(server);
                useNat = 0;
            }
        } else {
            unsigned int local = (unsigned short)SOC_GetHostID();

            /* 192.168, 172.16 to 172.31, and 16. (first byte in the low bits) need NAT negotiation;
             * the private 10. does not count here. */
            if ((local & 0xffff) == 0xa8c0 ||
                ((local & 0xff) == 0xac && (local & 0xff00) >= 0x1000 &&
                 (local & 0xff00) <= 0x1f00) ||
                (local & 0xff) == 0x10) {
                useNat = 1;
            } else {
                DWC_MATCH->connectAddresses[index] = GsServer_GetAddress(server);
                DWC_MATCH->connectPorts[index] = GsServer_GetPort(server);
                useNat = 0;
            }
        }
        if (useNat != 0) {
            DWC_MATCH->cookieHigh = Dwc_GetRandomValue(0x10000);
            DWC_MATCH->nat.cookie = cookie;
        } else {
            int local[2];
            int sent;

            local[0] = SOC_GetHostID();
            local[1] = Gt2_GetLocalPort(*DWC_MATCH->socket);
            sent = DwcMatch_SendMatchCommand(DWC_CMD_CONNECT_DIRECT, DWC_MATCH->profileIds[index],
                                             GsServer_GetAddress(server),
                                             GsServer_GetPort(server), local, 2);
            DWC_MATCH->resend.retries = 0;
            if (sent != 0) {
                return 2;
            }
            DWC_MATCH->nat.cookie = 0;
        }
        DWC_MATCH->nat.clientIndex = 0;
        DWC_MATCH->nat.retries = 0;
        DWC_MATCH->nat.port = GsServer_GetPort(server);
        DWC_MATCH->nat.address = GsServer_GetAddress(server);
    } else {
        DWC_MATCH->nat.clientIndex = 1;
        DWC_MATCH->nat.retries = 0;
        DWC_MATCH->nat.port = 0;
        DWC_MATCH->nat.address = 0;
        DWC_MATCH->nat.cookie = cookie;
        useNat = 1;
    }
    if (useNat != 0) {
        result = DwcMatch_StartNatNegotiation(&DWC_MATCH->nat);
    } else {
        int socketHandle = Gt2_GetSocketHandle(*DWC_MATCH->socket);

        DwcMatch_HandleNatResult(0, socketHandle, 0, &DWC_MATCH->nat);
        {
            DwcMatchWork *work = DWC_MATCH;
            work->connectWaitTick = 0;
        }
    }
    return result;
}
