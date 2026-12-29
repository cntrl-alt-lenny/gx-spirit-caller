#include "../game/nat_session.h"
#include "../game/datagrams.h"

/* The disposer of the list of negotiations: closes the socket of one and marks it finished. */
void GsNat_CloseEntrySocket(void *item) {
    GsNatNegotiation *negotiation = item;

    if (negotiation->socket != -1) {
        Gs_CloseSocket(negotiation->socket);
    }
    negotiation->socket = -1;
    negotiation->state = NAT_STATE_FINISHED;
}
