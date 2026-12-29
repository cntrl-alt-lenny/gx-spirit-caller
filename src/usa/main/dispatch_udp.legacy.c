/* Gives a UDP datagram to the first socket that waits on its port. `header` is the IP header,
 * `packet` the UDP header and `size` the length of the two UDP parts. The datagram is dropped
 * while the socket still holds an earlier one. */
#include "../game/network_packets.h"
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

#include "../game/cps.h"

#define IP_BROADCAST_ADDRESS 0xffffffff

void dispatch_udp(CpsIpHeader *header, CpsUdpHeader *packet, unsigned int size) {
    CpsSocket *socket;
    OSThread *thread;
    int savedIrqMask;

    /* A checksum of 0 means the sender made none. */
    if (packet->checksum != 0) {
        if (check_tcpudpsum(packet, size, (unsigned char *)header, IP_PROTOCOL_UDP)) {
            return;
        }
    }
    savedIrqMask = OS_DisableIrq();
    for (thread = gOsThreadInfo.list; thread; thread = thread->nextInList) {
        socket = thread->socket;
        if (socket && socket->thread && socket->state == CPS_STATE_DATAGRAM &&
            socket->localPort == Net_Swap16(packet->destinationPort) &&
            (!socket->remotePort || socket->remotePort == Net_Swap16(packet->sourcePort)) &&
            (!socket->remoteAddress || socket->remoteAddress == IP_BROADCAST_ADDRESS ||
             socket->remoteAddress == Net_Read32(header->source))) {
            socket->localAddress = Net_Read32(header->destination);
            /* A socket without a peer takes the sender of its first datagram. */
            if (!socket->remoteAddress) {
                socket->remoteAddress = Net_Read32(header->source);
                socket->remotePort = Net_Swap16(packet->sourcePort);
            }
            if (!socket->receiveLength) {
                if (size - sizeof(CpsUdpHeader) > socket->receiveCapacity) {
                    socket->receiveLength = socket->receiveCapacity;
                } else {
                    socket->receiveLength = size - sizeof(CpsUdpHeader);
                }
                MI_CpuCopyBytes(packet + 1, socket->receiveBuffer, socket->receiveLength);
                if (socket->wait == CPS_WAIT_DATAGRAM) {
                    socket->wait = CPS_WAIT_NONE;
                    OS_WakeupThreadDirect(socket->thread);
                } else if (socket->udpCallback) {
                    /* SOCLi_UdpRecvCallback takes the socket as void * in sockets.h. */
                    typedef int (*UdpReceiver)(void *, unsigned int, void *);
                    UdpReceiver receive = (UdpReceiver)socket->udpCallback;
                    if (receive(socket->receiveBuffer, socket->receiveLength, socket)) {
                        socket->receiveLength = 0;
                    }
                }
            }
            break;
        }
    }
    OS_RestoreIrq(savedIrqMask);
}
