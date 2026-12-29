/* Takes the peer's answer to our SYN: the connection is established. `size` is the length of the
 * data. */
#include "../game/network_packets.h"
#include <nitro/os_sync.h>

#include "../game/cps.h"

void dt_synack(CpsIpHeader *header, CpsTcpHeader *packet, int size) {
    CpsSocket *socket = find_socket(header, packet);

    if (socket == NULL || socket->state != CPS_STATE_SYN_SENT) {
        tcp_send_rst(header, packet, size, 0);
        return;
    }
    OS_YieldThread();
    socket->receiveSequence = Net_Read32(packet->sequence) + 1;
    socket->peerAck = Net_Read32(packet->ack);
    socket->peerWindow = Net_Swap16(packet->window);
    parse_mss(packet, socket);
    tck_send_ack(socket, 0);
    socket->state = CPS_STATE_ESTABLISHED;
    if (socket->wait == CPS_WAIT_OPEN) {
        socket->wait = CPS_WAIT_NONE;
        OS_WakeupThreadDirect(socket->thread);
    }
}
