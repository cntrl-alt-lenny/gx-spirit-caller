#include "../game/datagrams.h"

/* Ends the negotiation with this cookie, if there is one. */
void GsNat_CancelNegotiation(int cookie) {
    GsNatNegotiation *negotiation = GsNat_FindNegotiation(cookie);

    if (negotiation == 0) {
        return;
    }

    if (negotiation->socket != -1) {
        Gs_CloseSocket(negotiation->socket);
    }
    negotiation->socket = -1;
    negotiation->state = NAT_STATE_FINISHED;
}
