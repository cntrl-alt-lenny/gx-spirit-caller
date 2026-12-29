/* Gives the reply to a ping to the socket that sent it. The id is the low half of the address of the
 * socket's thread, the sequence number is in localPort. */
#include "../game/network_packets.h"
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

#include "../game/cps.h"

void process_icmp_reply(CpsIpHeader *header, CpsIcmpHeader *packet, unsigned int size) {
    CpsSocket *socket;
    OSThread *thread;
    int saved = OS_DisableIrq();

    thread = gOsThreadInfo.list;
    while (thread != 0) {
        socket = thread->socket;
        if (socket != 0 && socket->thread != 0 && socket->state == CPS_STATE_PING &&
            (u16)(u32)socket->thread == packet->id && socket->localPort == packet->sequence &&
            socket->receiveLength == 0) {
            u16 high = header->source[0];
            u16 low = header->source[1];
            u16 a = (high >> 8) | (high << 8);
            u16 b = (low >> 8) | (low << 8);

            if (socket->remoteAddress == (((u32)a << 16) | b)) {
                if (size - sizeof(CpsIcmpHeader) > socket->receiveCapacity) {
                    socket->receiveLength = socket->receiveCapacity;
                } else {
                    socket->receiveLength = size - sizeof(CpsIcmpHeader);
                }
                MI_CpuCopyBytes(packet + 1, socket->receiveBuffer, socket->receiveLength);
                if (socket->wait == CPS_WAIT_DATAGRAM) {
                    socket->wait = CPS_WAIT_NONE;
                    OS_WakeupThreadDirect(socket->thread);
                }
                break;
            }
        }
        thread = thread->nextInList;
    }
    OS_RestoreIrq(saved);
}
