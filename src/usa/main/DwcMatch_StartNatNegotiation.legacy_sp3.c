#include "../game/dwc_search.h"
#include "../game/nat_session.h"
#include "../game/peer_socket.h"
#include "../game/dwc_match.h"

extern int GsBrowser_SendNatId(struct GsBrowser *browser, char *host, int port, int cookie);
extern void DwcMatch_NatCallbackStub(void);

/* Starts NAT negotiation; the side that waits (client index 0) first passes the cookie on to the
 * peer. Returns 0 on success. */
int DwcMatch_StartNatNegotiation(DwcMatchNat *nat) {
    int i;
    int result = 3;

    if (nat->clientIndex == 0) {
        DwcMatchWork *work = DWC_MATCH;
        char *host = Gt2_FormatEndpoint(nat->address, 0, 0);

        if (DwcMatch_CheckBrowserResult(
                GsBrowser_SendNatId(work->browser, host, nat->port, nat->cookie)) != 0) {
            return 2;
        }
    }

    for (i = 0; i < 5; i++) {
        int socketHandle = Gt2_GetSocketHandle(*DWC_MATCH->socket);

        result = GsNat_StartNegotiation(socketHandle, nat->cookie, nat->clientIndex,
                                        (int)DwcMatch_NatCallbackStub, (int)DwcMatch_HandleNatResult,
                                        (int)nat);
        if (result == 0) {
            return result;
        }
        if (result != 3) {
            return result;
        }
    }
    return result;
}
