#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

#include "../game/sockets.h"

extern unsigned int gSoclUdpDropCounts[2];

/* Queue a copy if there is room. Restore the configured peer and wake readers even on a drop. */
int SOCLi_UdpRecvCallback(void *data, unsigned int size, void *socket) {
    Socket *owner = socket;
    RecvPipe *pipe = owner->recvPipe;
    ReceivedDatagram *packet;
    int irq = OS_DisableIrq();

    if (pipe->datagramBytesLimit >= pipe->datagramBytes + size) {
        packet = gSoclConfig->alloc(size + sizeof(*packet));
        if (packet != 0) {
            pipe->datagramBytes += size;
            packet->next = 0;
            packet->size = size;
            packet->remotePort = owner->cps.remotePort;
            /* The current peer can still be the configured broadcast address. */
            packet->remoteAddress = owner->cps.remoteAddress;
            MI_CpuCopyBytes(data, packet + 1, size);
            if (pipe->lastDatagram != 0) {
                pipe->lastDatagram->next = packet;
            }
            pipe->lastDatagram = packet;
            if (pipe->firstDatagram == 0) {
                pipe->firstDatagram = packet;
            }
        } else {
            gSoclUdpDropCounts[0]++;
        }
    } else {
        gSoclUdpDropCounts[1]++;
    }
    if (owner->localPort == 0) {
        owner->localPort = owner->cps.localPort;
    }
    owner->cps.remotePort = owner->cps.initialRemotePort;
    owner->cps.remoteAddress = owner->cps.initialRemoteAddress;
    OS_WakeupThread(&pipe->readers);
    OS_RestoreIrq(irq);
    return 1;
}
