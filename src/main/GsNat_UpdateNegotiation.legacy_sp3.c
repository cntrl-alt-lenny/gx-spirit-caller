#include "game/nat_data.h"
#include "game/nat_session.h"
#include "game/datagrams.h"

extern int Gs_ReceiveDatagram(int sock, void *buffer, int size, int flags, SocketAddress *from,
                              int *fromLen);
extern int Gs_IsSocketReadable(int a0);

/* One step of a negotiation: reads what has come, and when the time of its state is over sends again,
 * gives up, or hands the connected socket to the callback. */
void GsNat_UpdateNegotiation(GsNatNegotiation *negotiation) {
    SocketAddress source;
    int size = 8;
    SocketAddress address;
    int len;
    SocketAddress *recv;
    int *sizep;
    if (negotiation->state == NAT_STATE_FINISHED) {
        GsNat_RemoveNegotiation(negotiation);
        return;
    }
    while (negotiation->socket != -1) {
        recv = &source;
        sizep = &size;
        if (Gs_IsSocketReadable(negotiation->socket) == 0) {
            break;
        }
        len = Gs_ReceiveDatagram(negotiation->socket, gGsNatReceiveBuffer, 0x200, 0, recv, sizep);
        if (len == -1) {
            break;
        }
        GsNat_DispatchPacket(gGsNatReceiveBuffer, len, (int)recv);
        if (negotiation->state == NAT_STATE_FINISHED) {
            break;
        }
    }
    if (negotiation->state == NAT_STATE_REGISTERING || negotiation->state == NAT_STATE_PINGING) {
        if ((unsigned int)Gs_GetMilliseconds() > negotiation->deadline) {
            if (negotiation->retries > negotiation->retryLimit) {
                negotiation->completed(NAT_RESULT_NO_ANSWER, -1, 0, negotiation->user);
                GsNat_CancelNegotiation(negotiation->cookie);
            } else {
                negotiation->retries++;
                if (negotiation->state == NAT_STATE_REGISTERING) {
                    GsNat_SendInitialPackets(negotiation);
                } else {
                    GsNat_SendCommand7AndSetDeadline(negotiation);
                }
            }
        }
    }
    if (negotiation->state == NAT_STATE_CONNECTED) {
        if ((unsigned int)Gs_GetMilliseconds() > negotiation->deadline) {
            if (negotiation->gameSocket == -1) {
                address.family = ADDRESS_FAMILY_IPV4;
                address.port = ((negotiation->peerPort >> 8) & 0xff)
                    | ((negotiation->peerPort << 8) & 0xff00);
                address.address = negotiation->peerAddress;
                negotiation->completed(NAT_RESULT_CONNECTED, negotiation->socket, &address,
                    negotiation->user);
                negotiation->socket = -1;
            }
            GsNat_CancelNegotiation(negotiation->cookie);
        }
    }
    if (negotiation->state == NAT_STATE_WAIT_PEER) {
        if ((unsigned int)Gs_GetMilliseconds() > negotiation->deadline) {
            negotiation->completed(NAT_RESULT_NO_PEER, -1, 0, negotiation->user);
            GsNat_CancelNegotiation(negotiation->cookie);
        }
    }
}
