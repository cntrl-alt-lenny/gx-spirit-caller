/* Takes a segment with ACK and without SYN or RST: moves the connection's state on and buffers
 * the data. `size` is the length of the data. */
#include "../game/network_packets.h"
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

#include "../game/cps.h"

void dt_ack(CpsIpHeader *header, CpsTcpHeader *packet, unsigned int size) {
    CpsSocket *socket = find_socket(header, packet);
    int flags;
    unsigned int sequence;
    int fits;
    int irq;

    if (!socket) {
        tcp_send_rst(header, packet, size, 0);
        return;
    }
    flags = packet->flags;
    socket->peerAck = Net_Read32(packet->ack);
    sequence = Net_Read32(packet->sequence);
    if (socket->state == CPS_STATE_ESTABLISHED && socket->receiveSequence != sequence) {
        tck_send_ack(socket, 0);
        return;
    }
    socket->peerWindow = Net_Swap16(packet->window);
    switch (socket->state) {
    case CPS_STATE_CLOSED:
    case CPS_STATE_SYN_SENT:
        tcp_send_rst(header, packet, size, 0);
        break;
    case CPS_STATE_SYN_RECEIVED:
        socket->state = CPS_STATE_ESTABLISHED;
        if (socket->wait == CPS_WAIT_OPEN) {
            socket->wait = CPS_WAIT_NONE;
            OS_WakeupThreadDirect(socket->thread);
        }
        if (size == 0) {
            break;
        }
    case CPS_STATE_ESTABLISHED:
        ++socket->segmentCount;
        if (size > socket->receiveCapacity - socket->receiveLength) {
            fits = 0;
            size = socket->receiveCapacity - socket->receiveLength;
        } else {
            fits = 1;
        }
        if (size != 0) {
            irq = OS_DisableIrq();
            MI_CpuCopyBytes((u8 *)packet + (packet->dataOffset & 0xf0) / 4,
                socket->receiveBuffer + socket->receiveLength, size);
            socket->receiveLength += size;
            socket->receiveSequence += size;
            OS_RestoreIrq(irq);
            if (socket->wait == CPS_WAIT_STREAM) {
                socket->wait = CPS_WAIT_NONE;
                OS_WakeupThreadDirect(socket->thread);
            }
        }
        if (fits && (flags & TCP_FIN)) {
            socket->state = CPS_STATE_LAST_ACK;
            ++socket->receiveSequence;
            tck_send_finack(socket, 0);
            if (size == 0 && socket->wait == CPS_WAIT_STREAM) {
                socket->wait = CPS_WAIT_NONE;
                OS_WakeupThreadDirect(socket->thread);
            }
        } else if (size != 0) {
            tck_send_ack(socket, 0);
        }
        break;
    case CPS_STATE_FIN_WAIT_1:
    case CPS_STATE_FIN_WAIT_2:
        if (flags & TCP_FIN) {
            socket->receiveSequence += size + 1;
            tck_send_ack(socket, 0);
            socket->state = CPS_STATE_CLOSED;
            if (socket->wait == CPS_WAIT_STREAM) {
                socket->wait = CPS_WAIT_NONE;
                OS_WakeupThreadDirect(socket->thread);
            }
        } else {
            if (size != 0) {
                socket->receiveSequence += size;
                tck_send_ack(socket, 0);
            }
            socket->state = CPS_STATE_FIN_WAIT_2;
        }
        break;
    case CPS_STATE_LAST_ACK:
    case CPS_STATE_CLOSING:
        socket->state = CPS_STATE_CLOSED;
        if (socket->wait == CPS_WAIT_STREAM) {
            socket->wait = CPS_WAIT_NONE;
            OS_WakeupThreadDirect(socket->thread);
        }
        break;
    default:
        if (flags & TCP_FIN) {
            ++socket->receiveSequence;
        }
        tck_send_ack(socket, 0);
        break;
    }
    OS_YieldThread();
}
