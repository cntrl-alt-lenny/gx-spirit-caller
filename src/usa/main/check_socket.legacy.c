/* Is the segment for this socket? Its ports and the sender's address must be those of the
 * connection. Stops checking as soon as one test fails. */
#include "../game/network_packets.h"
#include "../game/cps.h"

int check_socket(CpsIpHeader *header, CpsTcpHeader *packet, CpsSocket *socket) {
    int result = 0;
    int stage3 = 0;
    int stage2 = 0;
    int stage1 = 0;

    if (socket->state != CPS_STATE_DATAGRAM && socket->state != CPS_STATE_PING) {
        stage1 = 1;
    }
    if (stage1 != 0) {
        u16 port = packet->destinationPort;
        if (socket->localPort == (u16)((port >> 8) | (port << 8))) {
            stage2 = 1;
        }
    }
    if (stage2 != 0) {
        u16 port = packet->sourcePort;
        if (socket->remotePort == (u16)((port >> 8) | (port << 8))) {
            stage3 = 1;
        }
    }
    if (stage3 != 0) {
        u16 high = header->source[0];
        u16 low = header->source[1];
        if (socket->remoteAddress ==
            (((u32)(u16)((high >> 8) | (high << 8)) << 16) | (u16)((low >> 8) | (low << 8)))) {
            result = 1;
        }
    }
    return result;
}
