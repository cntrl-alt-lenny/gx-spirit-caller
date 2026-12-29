/* Takes a segment with FIN and without ACK. `size` is the length of the data. */
#include "../game/network_packets.h"
#include <nitro/os_sync.h>

#include "../game/cps.h"

void dt_fin(CpsIpHeader *header, CpsTcpHeader *packet, int size) {
    CpsSocket *socket = find_socket(header, packet);

    if (socket == NULL) {
        return;
    }

    switch (socket->state) {
    case CPS_STATE_FIN_WAIT_1:
        socket->receiveSequence += 1;
        tck_send_ack(socket, 0);
        socket->state = CPS_STATE_CLOSING;
        break;
    case CPS_STATE_FIN_WAIT_2:
        socket->receiveSequence += 1;
        tck_send_ack(socket, 0);
        socket->state = CPS_STATE_CLOSED;
        if (socket->wait == CPS_WAIT_STREAM) {
            socket->wait = CPS_WAIT_NONE;
            OS_WakeupThreadDirect(socket->thread);
        }
        break;
    case CPS_STATE_ESTABLISHED:
        socket->receiveSequence += 1;
        tck_send_finack(socket, 0);
        socket->state = CPS_STATE_LAST_ACK;
        break;
    default:
        tcp_send_rst(header, packet, size, 0);
        break;
    }
}
